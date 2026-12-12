#!/usr/bin/env bash
# Run the release harness in a new results directory.
set -euo pipefail

if [[ $# != 1 || ! ${1:-} =~ ^[0-9]+\.[0-9]+\.[0-9]+$ ]]; then
    printf 'Usage: %s <version> (X.Y.Z)\n' "$0" >&2
    exit 2
fi

cd "$(dirname "$0")/.."
exec 9> benchmarks/.run.lock
if ! flock -n 9; then
    printf 'A benchmark is already running.\n' >&2
    exit 1
fi
version=$1
release="benchmarks/release-$version"
mkdir -p "$release"
shopt -s nullglob
reports=("$release"/*.md)
if (( ${#reports[@]} >= 5 )); then
    printf 'Move an existing report out of %s before running again (limit: 5).\n' "$release" >&2
    exit 1
fi
run=$(mktemp -d "${TMPDIR:-/tmp}/microagent-benchmark-XXXXXXXX")
mkdir "$run/results"
out="$run/results"
report_name="run-$(date -u +%Y%m%dT%H%M%SZ)-${run##*-}"

# Keep inherited make overrides out of the release build and the restoration.
unset MAKEFLAGS GNUMAKEFLAGS MFLAGS MAKEOVERRIDES MAKEFILES VERSION CC CFLAGS CPPFLAGS TARGET SOURCES HEADERS
unset WITH_STATUS WITH_STAT WITH_IO WITH_FD WITH_DNS WITH_OUTPUT_HTTP_PUSH WITH_OUTPUT_STDOUT LOG_LEVEL
export LC_ALL=C

restore() {
    local status=$?
    if ! make > "$out/default-restore.log" 2>&1; then
        printf 'Default build restoration failed. See %s/default-restore.log\n' "$out" >&2
        status=1
    fi
    if (( status == 0 )); then
        local report="$release/$report_name.md"
        if (set -o noclobber; cat "$run/REPORT.md" > "$report"); then
            rm -rf -- "$run"
            printf 'Benchmark report: %s\n' "$report"
        else
            status=1
        fi
    fi
    if (( status != 0 )); then
        printf 'Benchmark failed. Diagnostics remain in %s\n' "$run" >&2
    fi
    exit "$status"
}
trap restore EXIT
trap 'exit 130' INT
trap 'exit 143' TERM
printf '%s\n' "$version" > "$out/version.txt"

bash benchmarks/record_build.sh "$out"
if [[ $(head -n 1 "$out/binary.log") != "MicroAgent $version" ]]; then
    printf 'Requested %s but the default Makefile built %s.\n' "$version" "$(head -n 1 "$out/binary.log")" >&2
    exit 1
fi

timeout 360 python3 benchmarks/measure.py --results "$out" 2>&1 | tee "$out/run.log"
python3 benchmarks/render.py "$run"
