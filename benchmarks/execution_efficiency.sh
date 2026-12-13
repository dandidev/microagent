#!/usr/bin/env bash
set -euo pipefail
export LC_ALL=C

root=$(cd "$(dirname "$0")/.." && pwd)
release=
binaries=()

while (($#)); do
    case "$1" in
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

# Build missing variants when no executables are specified.
if ((${#binaries[@]} == 0)); then
    variants=(stdout http-push http-pull stdout-http-push stdout-http-pull http-push-http-pull full)

    for suffix in "" "-static"; do
        for variant in "${variants[@]}"; do
            if [[ ! -x "$root/microagent-$variant$suffix" ]]; then
                make -C "$root" "variants$suffix" ${release:+VERSION=$release}
                break
            fi
        done

        for variant in "${variants[@]}"; do
            binaries+=("$root/microagent-$variant$suffix")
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


measure() {
    local counters=$1
    shift

    case "$measurement" in
        perf)
            env -i PATH="$PATH" LC_ALL=C \
                perf stat --timeout 61000 \
                --no-big-num -x ';' -o "$counters" \
                -e '{instructions:u,cycles:u},cache-misses:u,branches:u,branch-misses:u' \
                -- "$@"
            ;;
        strace)
            env -i PATH="$PATH" LC_ALL=C \
                timeout --signal=INT 61 \
                strace -f -qq -c -o "$counters" -- "$@" ||
                [[ $? -eq 124 ]]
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
    case "$measurement" in
        perf) report_perf "$@" ;;
        strace) report_strace "$@" ;;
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
    local target counters samples

    counters=$(mktemp)

    sleep infinity &
    target=$!

    trap 'kill "$target" 2>/dev/null || true; wait "$target" 2>/dev/null || true; rm -f "$counters"' EXIT

    printf '#### %s — STDOUT\n\n' "$(basename "$binary")"

    if samples=$(
        measure "$counters" \
            "$binary" --output stdout --pid "$target" --interval 1000 |
        awk '/^microagent_fd_open[{]/{n++} END{print n+0}'
    ); then
        report_measurement "$counters" "$samples"
    else
        printf 'Measurement failed.\n\n'
        report_measurement "$counters" 0
    fi
)


measure_http_pull() (
    local binary=$1
    local target counters samples runner response
    local port=19469

    counters=$(mktemp)

    sleep infinity &
    target=$!

    trap 'kill "$target" 2>/dev/null || true; wait "$target" 2>/dev/null || true; rm -f "$counters"' EXIT

    printf '#### %s — HTTP Pull\n\n' "$(basename "$binary")"

    measure "$counters" \
        "$binary" --output http-pull --pid "$target" \
        --listen-address 127.0.0.1 --listen-port "$port" &

    runner=$!
    samples=0

    sleep 0.2

    while kill -0 "$runner" 2>/dev/null; do
        if response=$(curl --silent --fail --max-time 1 \
            --noproxy '*' "http://127.0.0.1:$port/metrics"); then

            if grep -q '^microagent_fd_open{' <<< "$response"; then
                samples=$((samples + 1))
            fi
        fi

        sleep 1
    done

    if wait "$runner"; then
        report_measurement "$counters" "$samples"
    else
        printf 'Measurement failed.\n\n'
        report_measurement "$counters" 0
    fi
)


measure_http_push() (
    local binary=$1
    local target counters received receiver samples
    local port=18428

    counters=$(mktemp)
    received=$(mktemp)

    sleep infinity &
    target=$!

    ncat --listen --keep-open --max-conns 1 \
        127.0.0.1 "$port" --sh-exec '
        export LC_ALL=C
        length=0

        while IFS= read -r line; do
            line=$(printf "%s" "$line" | tr -d "\r")
            [ -n "$line" ] || break

            case "$line" in
                Content-Length:*|content-length:*)
                    length=${line#*:}
                    ;;
            esac
        done

        case "$length" in
            ""|*[!0-9\ ]*) exit 1 ;;
        esac

        body=$(dd bs=1 count="$length" 2>/dev/null)

        if printf "%s\n" "$body" | grep -q "^microagent_fd_open{"; then
            printf "HTTP/1.1 204 No Content\r\nConnection: close\r\n\r\n"
            printf "1\n" >&2
        else
            printf "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\nConnection: close\r\n\r\n"
        fi
    ' 2>"$received" &

    receiver=$!

    trap 'kill "$receiver" "$target" 2>/dev/null || true; wait "$receiver" "$target" 2>/dev/null || true; rm -f "$counters" "$received"' EXIT

    printf '#### %s — HTTP Push\n\n' "$(basename "$binary")"

    sleep 0.2

    if ! kill -0 "$receiver" 2>/dev/null; then
        printf 'HTTP receiver failed to start.\n\n'
        return 0
    fi

    if measure "$counters" \
        "$binary" --output http-push --pid "$target" \
        --interval 1000 --target-host 127.0.0.1 --target-port "$port"; then

        samples=$(awk '$0 == "1" {n++} END{print n+0}' "$received")
        report_measurement "$counters" "$samples"
    else
        printf 'Measurement failed.\n\n'
        report_measurement "$counters" 0
    fi
)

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

    for measurement in perf strace; do
        case "$measurement" in
            perf) printf '## 2. Execution efficiency\n\n' ;;
            strace) printf '## 3. System calls\n\n' ;;
        esac

        if ! command -v "$measurement" >/dev/null; then
            printf '%s is not available.\n\n' "$measurement"
            continue
        fi

        for binary in "${binaries[@]}"; do
            help=$("$binary" --help 2>&1)

            if grep -qw stdout <<< "$help"; then
                measure_stdout "$binary"
            fi

            if grep -qw http-push <<< "$help"; then
                measure_http_push "$binary"
            fi

            if grep -qw http-pull <<< "$help"; then
                measure_http_pull "$binary"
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
        '- System calls are measured separately using strace.' \
        '- Syscall counts include process startup and shutdown.'

} > "$report"

printf 'Report: %s\n' "$report"