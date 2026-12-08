#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")/.."
out=${1:?Pass a results directory}
export LC_ALL=C
mkdir -p "$out"
{
    date -Iseconds
    git rev-parse HEAD
    git status --short
    uname -a
    getconf GNU_LIBC_VERSION
    gcc --version | head -1
    ld --version | head -1
    make --version | head -1
    python3 --version
    strace --version | head -1
    lscpu
    taskset -pc "$$"
    for path in /sys/devices/system/cpu/cpu0/cpufreq/scaling_governor /proc/loadavg; do
        if [[ -r "$path" ]]; then cat "$path"; fi
    done
} > "$out/environment.log"
make > "$out/build.log" 2>&1
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
strip --strip-all -o "$work/microagent.stripped" ./microagent
{
    ./microagent --version
    sha256sum ./microagent "$work/microagent.stripped"
    printf 'Default size bytes: '
    stat --printf='%s\n' ./microagent
    printf 'Stripped size bytes: '
    stat --printf='%s\n' "$work/microagent.stripped"
    size --format=berkeley ./microagent "$work/microagent.stripped"
    readelf -W -S ./microagent
} > "$out/binary.log"
