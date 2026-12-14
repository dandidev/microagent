#!/usr/bin/env bash
set -euo pipefail
export LC_ALL=C

root=$(cd "$(dirname "$0")/.." && pwd)
benchmark_dir="$root/benchmarks/bin"
release=
syscalls=0
no_sleep=0
binaries=()

while (($#)); do
    case "$1" in
        --syscalls)
            syscalls=1
            shift
            ;;
        --no-sleep)
            no_sleep=1
            shift
            ;;
        --release)
            release=${2:?Release version required}
            [[ $release =~ ^[0-9]+\.[0-9]+\.[0-9]+$ ]] || exit 1
            shift 2
            ;;
        *)
            binaries+=("$(realpath -e -- "$1")")
            shift
            ;;
    esac
done

# Hold an inhibitor for the entire benchmark, including automatic builds.
if ((no_sleep)); then
    if ! command -v systemd-inhibit >/dev/null; then
        echo "--no-sleep requires systemd-inhibit" >&2
        exit 1
    fi

    args=()
    if ((syscalls)); then args+=(--syscalls); fi
    if [[ -n $release ]]; then args+=(--release "$release"); fi
    args+=("${binaries[@]}")

    exec systemd-inhibit --what=sleep:idle --mode=block \
        --who="MicroAgent benchmark" \
        --why="Execution efficiency measurement" \
        -- bash "$0" "${args[@]}"
fi

# Build missing variants when no executables are specified.
if ((${#binaries[@]} == 0)); then
    variants=(stdout http-push http-pull stdout-http-push stdout-http-pull http-push-http-pull full)

    for suffix in "" "-static"; do
        for variant in "${variants[@]}"; do
            if [[ ! -x "$benchmark_dir/microagent-$variant$suffix" ]]; then
                make -C "$root" "benchmark-variants$suffix" ${release:+VERSION=$release}
                break
            fi
        done

        for variant in "${variants[@]}"; do
            binaries+=("$benchmark_dir/microagent-$variant$suffix")
        done
    done
fi

dynamic=()
static=()

# Inspect and classify executables.
for binary in "${binaries[@]}"; do
    [[ -f $binary && -x $binary ]] || {
        echo "Invalid executable: $binary" >&2
        exit 1
    }

    if [[ -n $release ]]; then
        version=$("$binary" --version)
        [[ ${version%%$'\n'*} == "MicroAgent $release" ]] || {
            echo "Release version mismatch: $binary" >&2
            exit 1
        }
    fi

    case "$(file -b -- "$binary")" in
        *static-pie\ linked*|*statically\ linked*)
            static+=("$binary")
            ;;
        *dynamically\ linked*)
            dynamic+=("$binary")
            ;;
        *)
            echo "Unsupported executable: $binary" >&2
            exit 1
            ;;
    esac
done

# Create a unique report.
destination="$root/benchmarks/development"

if [[ -n $release ]]; then
    destination="$root/benchmarks/release-$release"
fi

mkdir -p "$destination"

report=$(mktemp --suffix=.md "$destination/execution_efficiency_$(date -u +%Y%m%dT%H%M%SZ)_XXXXXX")
comparison=$(mktemp)
final_report=
trap 'rm -f -- "$comparison"; if [[ -n $final_report ]]; then rm -f -- "$final_report"; fi' EXIT


# Count complete 33-metric collections for the selected process.
sample_awk='
    /^microagent_/ {
        name = $0
        sub(/[{].*$/, "", name)
        if (name == $0 || index($0, "pid=\"" pid "\"") == 0 || seen[name]++) bad = 1
        count++
        if (name == "microagent_fd_open") {
            if (count == 33 && !bad) complete++
            else invalid++
            count = bad = 0
            delete seen
        }
    }
    END {
        if (count) invalid++
        print complete+0, invalid+0
    }
'

count_samples() {
    awk -v pid="$1" "$sample_awk"
}

port_free() {
    local listeners
    listeners=$(ss -H -ltn "sport = :$1") || return 1
    [[ -z $listeners ]]
}

measure() {
    local counters=$1
    local start=$SECONDS status=0
    shift

    case "$measurement" in
        perf)
            env -i PATH="$PATH" LC_ALL=C \
                perf stat --timeout 61000 \
                --no-big-num -x ';' -o "$counters" \
                -e '{instructions:u,cycles:u},cache-misses:u,branches:u,branch-misses:u' \
                -- "$@" || return 1
            ;;
        strace)
            env -i PATH="$PATH" LC_ALL=C \
                timeout --signal=INT 61 \
                strace -f -qq -c -o "$counters" -- "$@" || status=$?
            [[ $status -eq 124 ]] || return 1
            ;;
    esac

    ((SECONDS - start >= 60))
}

validate_counters() {
    case "$measurement" in
        perf)
            awk -F';' '
                $3 ~ /^(instructions|cycles|cache-misses|branches|branch-misses):u$/ {
                    if ($1 !~ /^[0-9]+([.][0-9]+)?$/ || $4+0 <= 0 || $5+0 != 100 || seen[$3]++) bad=1
                    if ($3 ~ /^(instructions|cycles|branches):u$/ && $1+0 <= 0) bad=1
                    count++
                }
                END {exit (bad || count != 5)}
            ' "$1"
            ;;
        strace)
            awk '
                $1 ~ /^[0-9]+([.][0-9]+)?$/ && $4 ~ /^[0-9]+$/ {
                    if ($NF == "total") {total=$4; found++}
                    else sum+=$4
                }
                END {exit (found != 1 || total <= 0 || sum != total)}
            ' "$1"
            ;;
    esac
}


report_perf() {
    local counters=$1
    local samples=$2

    printf 'Completed collections: %s\n\n' "$samples"

    printf '| Event | Total | Per collection |\n'
    printf '| --- | ---: | ---: |\n'

    awk -F';' -v n="$samples" '
        $1 ~ /^[0-9]+([.][0-9]+)?$/ {
            if (n > 0) {
                printf "| %s | %s | %.3f |\n", $3, $1, $1/n
            } else {
                printf "| %s | %s | Unavailable |\n", $3, $1
            }

            if ($3 == "instructions:u") instructions = $1
            if ($3 == "cycles:u") cycles = $1
            if ($3 == "cache-misses:u") cache_misses = $1
            if ($3 == "branches:u") branches = $1
            if ($3 == "branch-misses:u") branch_misses = $1
        }

        $1 ~ /^</ {
            printf "| %s | %s | Unavailable |\n", $3, $1
        }

        END {
            if (n > 0 && cycles > 0 && instructions > 0) {
                printf "\nIPC: %.3f\n", instructions/cycles
            }
            if (n > 0 && branches > 0 && branch_misses != "") {
                printf "\nBranch miss rate: %.2f%%\n", branch_misses/branches*100
            }
            if (n > 0 && instructions > 0 && cache_misses != "") {
                printf "\nCache MPKI: %.3f\n", cache_misses/instructions*1000
            }
        }
    ' "$counters"

    printf '\nRaw perf counters:\n\n'
    printf '```text\n'
    cat "$counters"
    printf '```\n\n'
}


report_strace() {
    local counters=$1
    local samples=$2

    printf 'Completed collections: %s\n\n' "$samples"

    if awk '$NF == "total" && $4 ~ /^[0-9]+$/ {found=1} END {exit !found}' "$counters"; then
        printf '| System call | Total calls | Calls per collection |\n'
        printf '| --- | ---: | ---: |\n'

        awk -v n="$samples" '
            $1 ~ /^[0-9]+([.][0-9]+)?$/ && $4 ~ /^[0-9]+$/ {
                if (n > 0) {
                    printf "| %s | %s | %.3f |\n", $NF, $4, $4/n
                } else {
                    printf "| %s | %s | Unavailable |\n", $NF, $4
                }
            }
        ' "$counters"
    else
        printf 'Syscall counts unavailable: no complete strace summary.\n'
    fi

    printf '\nRaw strace summary:\n\n'
    printf '```text\n'
    cat "$counters"
    printf '```\n\n'
}


report_measurement() {
    local counters=$1 samples=$2 invalid=$3 status=$4
    printf 'Invalid collections or requests: %s\n\n' "$invalid"

    if ((status != 0 || invalid != 0 || samples < 55)) || ! validate_counters "$counters"; then
        printf 'Measurement status: INVALID\n\n'
        printf 'Completed collections: %s\n\n' "$samples"
        printf 'Raw counters (not eligible for comparison):\n\n'
        printf '```text\n'
        cat "$counters"
        printf '```\n\n'
        return 0
    fi

    printf 'Measurement status: VALID\n\n'
    case "$measurement" in
        perf)
            awk -F';' -v n="$samples" -v t="$trial" '
                $3 ~ /^(instructions|cycles|cache-misses|branches|branch-misses):u$/ {
                    v[$3]=$1
                    printf "%d\t%s\t%.12g\n", t, $3, $1/n
                }
                END {
                    printf "%d\tIPC\t%.12g\n", t, v["instructions:u"]/v["cycles:u"]
                    printf "%d\tBranch miss rate (%%)\t%.12g\n", t, 100*v["branch-misses:u"]/v["branches:u"]
                    printf "%d\tCache MPKI\t%.12g\n", t, 1000*v["cache-misses:u"]/v["instructions:u"]
                }
            ' "$counters" >> "$results"
            ;;
        strace)
            awk -v n="$samples" -v t="$trial" '
                $1 ~ /^[0-9]+([.][0-9]+)?$/ && $4 ~ /^[0-9]+$/ {
                    printf "%d\t%s\t%.12g\n", t, $NF, $4/n
                }
            ' "$counters" >> "$results"
            ;;
    esac
    printf '%s\tcollections\t%s\n' "$trial" "$samples" >> "$results"
    case "$measurement" in
        perf) report_perf "$counters" "$samples" ;;
        strace) report_strace "$counters" "$samples" ;;
    esac
}


# Write a binary size comparison table.
size_table() {
    printf '| Binary | Bytes | Text | Data | BSS |\n'
    printf '| --- | ---: | ---: | ---: | ---: |\n'

    for binary in "$@"; do
        read -r text data bss < <(
            size -B -- "$binary" | awk 'NR == 2 {print $1, $2, $3}'
        )

        printf '| %s | %s | %s | %s | %s |\n' \
            "$(basename "$binary")" \
            "$(stat -c %s -- "$binary")" \
            "$text" "$data" "$bss"
    done
}


measure_stdout() (
    local binary=$1
    local target counters counts samples invalid status=0

    counters=$(mktemp)
    sleep infinity &
    target=$!
    trap 'kill "$target" 2>/dev/null || true; wait "$target" 2>/dev/null || true; rm -f "$counters"' EXIT


    counts=$(measure "$counters" \
        "$binary" --output stdout --pid "$target" --interval 1000 |
        count_samples "$target") || status=$?
    read -r samples invalid <<< "$counts"
    report_measurement "$counters" "${samples:-0}" "${invalid:-0}" "$status"
)


measure_http_pull() (
    local binary=$1
    local target counters runner response code counts good bad
    local samples=0 invalid=0 status=0 port=19469

    if ! command -v curl >/dev/null || ! port_free "$port"; then
        printf 'Measurement status: INVALID (curl unavailable or port not free).\n\n'
        return 0
    fi

    counters=$(mktemp)
    sleep infinity &
    target=$!
    trap 'kill "$target" 2>/dev/null || true; wait "$target" 2>/dev/null || true; rm -f "$counters"' EXIT

    measure "$counters" \
        "$binary" --output http-pull --pid "$target" \
        --listen-address 127.0.0.1 --listen-port "$port" &
    runner=$!

    sleep 0.2
    while kill -0 "$runner" 2>/dev/null; do
        if response=$(curl --silent --fail --max-time 1 --noproxy '*' \
            --write-out '\n%{http_code}' "http://127.0.0.1:$port/metrics"); then
            code=${response##*$'\n'}
            counts=$(count_samples "$target" <<< "${response%$'\n'*}")
            read -r good bad <<< "$counts"
            if [[ $code == 200 ]] && ((good == 1 && bad == 0)); then
                samples=$((samples + 1))
            else
                invalid=$((invalid + 1))
            fi
        elif kill -0 "$runner" 2>/dev/null; then
            invalid=$((invalid + 1))
        fi
        sleep 1
    done

    wait "$runner" || status=$?
    report_measurement "$counters" "$samples" "$invalid" "$status"
)


measure_http_push() (
    local binary=$1
    local target counters received receiver counts samples invalid status=0
    local port=18428

    if ! command -v ncat >/dev/null || ! port_free "$port"; then
        printf 'Measurement status: INVALID (ncat unavailable or port not free).\n\n'
        return 0
    fi

    counters=$(mktemp)
    received=$(mktemp)
    sleep infinity &
    target=$!
    export sample_awk
    export BENCHMARK_TARGET_PID="$target"

    ncat --listen --keep-open --max-conns 1 \
        127.0.0.1 "$port" --sh-exec '
        export LC_ALL=C
        length=

        while IFS= read -r line; do
            line=$(printf "%s" "$line" | tr -d "\r")
            [ -n "$line" ] || break
            case "$line" in
                Content-Length:*|content-length:*)
                    length=$(printf "%s" "${line#*:}" | tr -d " \t")
                    ;;
            esac
        done

        case "$length" in
            ""|*[!0-9]*) length=0 ;;
        esac

        # Preserve trailing newlines to verify the exact byte count.
        body=$(dd bs=1 count="$length" 2>/dev/null; printf .)
        body=${body%.}
        counts=$(printf "%s" "$body" | awk -v pid="$BENCHMARK_TARGET_PID" "$sample_awk")

        if [ "$length" -gt 0 ] && [ "${#body}" -eq "$length" ] && [ "$counts" = "1 0" ]; then
            if printf "HTTP/1.1 204 No Content\r\nConnection: close\r\n\r\n"; then
                printf "1\n" >&2
            else
                printf "0\n" >&2
            fi
        else
            printf "0\n" >&2
            printf "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\nConnection: close\r\n\r\n"
        fi
    ' 2>"$received" &
    receiver=$!

    trap 'kill "$receiver" "$target" 2>/dev/null || true; wait "$receiver" "$target" 2>/dev/null || true; rm -f "$counters" "$received"' EXIT

    sleep 0.2
    if ! kill -0 "$receiver" 2>/dev/null; then
        printf 'Measurement status: INVALID (HTTP receiver failed to start).\n\n'
        return 0
    fi

    measure "$counters" \
        "$binary" --output http-push --pid "$target" \
        --interval 1000 --target-host 127.0.0.1 --target-port "$port" || status=$?

    counts=$(awk '$0 == "1" {good++} $0 == "0" {bad++} END {print good+0, bad+0}' "$received")
    read -r samples invalid <<< "$counts"
    report_measurement "$counters" "$samples" "$invalid" "$status"
)


# Summarize valid trials only. Missing syscall types count as zero in valid trials.
report_statistics() {
    local results=$1 repeats=$2
    awk -F '\t' -v expected="$repeats" \
        -v tool="$measurement" -v binary_name="$(basename "$binary")" \
        -v output_mode="$mode" -v comparison="$comparison" '
        function cell(m) { return (m in med ? med[m] : "Unavailable") }
        function comparison_row(    row) {
            row=sprintf("| %s | %s | %d/%d | %s |", binary_name, output_mode, count, expected, cell("collections"))
            if (tool == "perf") {
                row=row sprintf(" %s | %s | %s | %s | %s | %s | %s | %s |", cell("instructions:u"), cell("cycles:u"), cell("cache-misses:u"), cell("branches:u"), cell("branch-misses:u"), cell("IPC"), cell("Branch miss rate (%)"), cell("Cache MPKI"))
            } else {
                row=row sprintf(" %s |", cell("total"))
            }
            print tool "\t" row >> comparison
        }
        { value[$2,$1]=$3; metric[$2]=1 }
        $2 == "collections" { valid[$1]=1; count++ }
        END {
            printf "Valid trials: %d / %d\n\n", count, expected
            if (!count) { print "No valid measurements.\n"; comparison_row(); exit }
            print "| Metric | Min | Median | Max |"
            print "| --- | ---: | ---: | ---: |"
            nm=0
            for (m in metric) names[++nm]=m
            for (i=2; i<=nm; i++) {
                x=names[i]; j=i-1
                while (j>0 && names[j]>x) {names[j+1]=names[j]; j--}
                names[j+1]=x
            }
            for (idx=1; idx<=nm; idx++) {
                m=names[idx]
                k=0
                for (t in valid) a[++k]=value[m,t]+0
                for (i=2; i<=k; i++) {
                    x=a[i]; j=i-1
                    while (j>0 && a[j]>x) {a[j+1]=a[j]; j--}
                    a[j+1]=x
                }
                median=(k%2 ? a[(k+1)/2] : (a[k/2]+a[k/2+1])/2)
                med[m]=sprintf("%.3f", median)
                printf "| %s | %.3f | %.3f | %.3f |\n", m, a[1], median, a[k]
            }
            comparison_row()
            print ""
        }
    ' "$results"
}

run_trials() (
    local binary=$1 mode=$2 workload=$3 repeats=$4
    local results trial
    results=$(mktemp)
    trap 'rm -f "$results"' EXIT
    printf '#### %s — %s\n\n' "$(basename "$binary")" "$mode"
    for ((trial=1; trial<=repeats; trial++)); do
        printf '##### Trial %d / %d\n\n' "$trial" "$repeats"
        printf '%s: %s / %s — trial %d/%d\n' "$measurement" "$(basename "$binary")" "$mode" "$trial" "$repeats" >&2
        "$workload" "$binary"
    done
    printf '##### Summary\n\n'
    report_statistics "$results" "$repeats"
)

# Display the same medians as the per-case summaries, without parsing Markdown.
report_comparison() {
    local tool
    printf '## Comparison overview\n\n'
    printf 'All values are medians of valid trials. Hardware event and syscall counts are per completed collection. See detailed summaries for minimum and maximum.\n\n'

    for tool in "${measurements[@]}"; do
        case "$tool" in
            perf) printf '### Hardware counters\n\n' ;;
            strace) printf '### System calls\n\n' ;;
        esac

        if ! grep -q "^$tool"$'\t' "$comparison"; then
            printf 'No measurement cases available.\n\n'
            continue
        fi

        case "$tool" in
            perf)
                printf '| Binary | Output | Valid trials | Collections | Instructions | Cycles | Cache misses | Branches | Branch misses | IPC | Branch miss rate (%%) | Cache MPKI |\n'
                printf '| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |\n'
                ;;
            strace)
                printf '| Binary | Output | Valid trials | Collections | Syscalls |\n'
                printf '| --- | --- | ---: | ---: | ---: |\n'
                ;;
        esac
        awk -F '\t' -v tool="$tool" '$1 == tool {print $2}' "$comparison"
        printf '\n'
    done
}

# Generate the report.
{
    printf '# MicroAgent Execution Efficiency\n\n'
    printf 'Date: %s\n\n' "$(date -u +%FT%TZ)"

    printf '## Measurement environment\n\n'
    printf '```text\n'
    uname -a
    lscpu | grep -E '^(Architecture|Model name|CPU\(s\)):'
    printf '```\n\n'

    printf '## 1. Static footprint\n\n'

    printf '### Dynamic binaries\n\n'
    size_table "${dynamic[@]}"

    printf '\n### Static binaries\n\n'
    size_table "${static[@]}"

    printf '\n### Binary details\n\n'

    for binary in "${binaries[@]}"; do
        printf '#### %s\n\n' "$(basename "$binary")"

        printf '```text\n'
        "$binary" --version || echo "Version unavailable"
        printf '\nFile information:\n'
        file -b -- "$binary"

        printf '\nSHA-256:\n'
        sha256sum -- "$binary"

        printf '\nELF sections:\n'
        size -A -- "$binary"

        printf '\nDynamic dependencies:\n'
        readelf -d -- "$binary" | awk '
            /NEEDED/ {print; found = 1}
            END {
                if (!found) print "None"
            }
        '
        printf '```\n\n'
    done

    measurements=(perf)
    if ((syscalls)); then measurements+=(strace); fi

    for measurement in "${measurements[@]}"; do
        case "$measurement" in
            perf) repeats=5; printf '## 2. Execution efficiency\n\n' ;;
            strace) repeats=3; printf '## 3. System calls\n\n' ;;
        esac

        if ! command -v "$measurement" >/dev/null; then
            printf '%s is not available.\n\n' "$measurement"
            continue
        fi

        for binary in "${binaries[@]}"; do
            help=$("$binary" --help 2>&1 | awk '/^[[:space:]]*--output[[:space:]]/ {print}')

            if grep -qw stdout <<< "$help"; then
                run_trials "$binary" "STDOUT" measure_stdout "$repeats"
            fi

            if grep -qw http-push <<< "$help"; then
                run_trials "$binary" "HTTP Push" measure_http_push "$repeats"
            fi

            if grep -qw http-pull <<< "$help"; then
                run_trials "$binary" "HTTP Pull" measure_http_pull "$repeats"
            fi
        done
    done

    printf '### Notes\n\n'
    printf '%s\n' \
        '- Text, Data and BSS are GNU size aggregate values.' \
        '- Dynamic dependencies list direct ELF dependencies.' \
        '- Existing executables are reused without rebuilding.' \
        '- Binary source and build provenance are not independently verified.' \
        '- Different compilers, libraries and linking modes affect binary size.' \
        '- Hardware counters cover user space only.' \
        '- Measurements include process startup and shutdown.' \
        '- Cycle counts and cache behavior depend on the execution environment.' \
        '- HTTP Pull uses sequential curl requests over IPv4 loopback.' \
        '- Each HTTP Pull request uses a new connection.' \
        '- HTTP Push uses an ncat receiver over IPv4 loopback.' \
        '- The HTTP receiver responds with HTTP 204 and closes the connection.' \
        '- Five perf trials per case; three separate strace trials when --syscalls is specified.' \
        '- Statistics use valid trials only; missing syscall types count as zero within valid trials.' \
        '- Per-case summaries report minimum, median and maximum of per-trial values.' \
        '- System calls are measured separately using strace.' \
        '- Syscall counts include process startup and shutdown.' \
        '- Valid trials require at least 55 complete collections, no invalid collections, and valid counters.' \
        '- Collection validation checks 33 distinct metric names, the monitored PID and the final FD metric.' \
        '- HTTP Push validates Content-Length; HTTP Pull requires HTTP 200.' \
        '- Hardware counter running ratios must be reported as 100 percent.'

} > "$report"

# Keep the detailed report readable during measurement, then insert the overview.
# Write a separate file before replacing the completed report.
final_report=$(mktemp "$destination/.execution_efficiency_XXXXXX")
{
    head -n 4 "$report"
    report_comparison
    tail -n +5 "$report"
} > "$final_report"
mv -- "$final_report" "$report"
final_report=

printf 'Report: %s\n' "$report"