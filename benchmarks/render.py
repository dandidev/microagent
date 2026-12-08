#!/usr/bin/env python3
"""Regenerate the release report from the saved measurements."""
import json
from pathlib import Path
import re
import statistics
import sys

RELEASE = Path(sys.argv[1])
RESULTS = RELEASE / "results"
summary = json.loads((RESULTS / "summary.json").read_text())
raw = [json.loads(line) for line in (RESULTS / "raw.jsonl").read_text().splitlines()]
binary = (RESULTS / "binary.log").read_text()
environment = (RESULTS / "environment.log").read_text()
build = (RESULTS / "build.log").read_text().strip()
commit = environment.splitlines()[1]
environment_lines = [line for line in environment.splitlines()[3:]
                     if line.startswith(("Linux ", "glibc ", "gcc ", "GNU ld ", "GNU Make ",
                                         "Python ", "strace ", "Architecture:", "Model name:",
                                         "CPU(s):", "Thread(s) per core:", "Core(s) per socket:",
                                         "Socket(s):", "pid "))
                     or line in ("powersave", "performance", "schedutil", "ondemand")]
environment_details = "\n".join(environment_lines)



def show(value, digits):
    return (f"{value['median']:.{digits}f} "
            f"[{value['min']:.{digits}f}–{value['max']:.{digits}f}]")


def decimal_file(label):
    match = re.search(rf"^{label}: (\d+)$", binary, re.M)
    return int(match[1])


def section(name):
    match = re.search(rf"^\s*\[\s*\d+\]\s+\.{name}\s+\w+\s+\w+\s+\w+\s+(\w+)", binary, re.M)
    return int(match[1], 16)


def grouped_size():
    match = re.search(r"^\s*(\d+)\s+(\d+)\s+(\d+)\s+\d+\s+\w+\s+\./microagent$", binary, re.M)
    return [int(value) for value in match.groups()]


default_bytes = decimal_file("Default size bytes")
stripped_bytes = decimal_file("Stripped size bytes")
section_bytes = [section(name) for name in ("text", "data", "bss")]
grouped_bytes = grouped_size()
assert len(summary) == 12
startup = [row for row in raw if row["kind"] == "startup"]
steady = [row for row in raw if row["kind"] == "steady"]
traces = [row for row in raw if row["kind"] == "trace"]
assert len(startup) == 108 and len(steady) == len(traces) == 36
for row in summary:
    counts = [trial["syscalls_per_cycle"] for trial in traces
              if all(trial[key] == row[key] for key in ("output", "target", "interval_ms"))]
    for key, values in (
        ("steady_syscalls_per_cycle", [value for trial in counts for value in trial[1:]]),
        ("first_interval_syscalls", [trial[0] for trial in counts]),
    ):
        row[key] = {"median": statistics.median(values), "min": min(values), "max": max(values),
                    "stdev": statistics.stdev(values)}

reply_times = [value for row in steady for value in row["backend_reply_us"]]
gaps = {interval: [value for row in steady if row["interval_ms"] == interval
                   for value in row["sample_gaps_ms"]] for interval in (100, 1000, 10000)}
report = f"""# MicroAgent {version} release benchmarks

Native Linux x86-64 results for commit `{commit}`. All four collectors, both outputs and DNS were enabled. The release executable used the repository's default GCC flags and INFO logging.

## Environment

```text
{environment_details}
```

## Binary sizes

| Item | Bytes |
| --- | ---: |
| Default executable | {default_bytes:,} |
| Executable copy after `strip --strip-all` | {stripped_bytes:,} |
| ELF `.text` section | {section_bytes[0]:,} |
| ELF `.data` section | {section_bytes[1]:,} |
| ELF `.bss` section | {section_bytes[2]:,} |
| GNU `size` text category | {grouped_bytes[0]:,} |
| GNU `size` data category | {grouped_bytes[1]:,} |
| GNU `size` BSS category | {grouped_bytes[2]:,} |
"""

report += f"""
The exact ELF sections come from `readelf -W -S`. GNU `size` counts additional assigned sections in its text and data categories. Stripping reduced the disk file by {default_bytes - stripped_bytes:,} bytes ({100 * (default_bytes - stripped_bytes) / default_bytes:.1f}%) and left those section sizes unchanged.

## Steady state and startup

Each cell shows median [minimum–maximum]. CPU is the agent's share of one logical CPU. RSS and peak RSS are in KiB.

| Output | Target | Interval (ms) | Avg. CPU (%) | CPU per cycle (µs) | RSS | Peak RSS | Syscalls per cycle | Startup (ms) |
| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
"""
for row in summary:
    measurements = " | ".join(show(row[key], digits) for key, digits in (
        ("cpu_avg_pct_one_core", 4), ("cpu_us_per_cycle", 1), ("rss_kib", 0),
        ("peak_rss_kib", 0), ("steady_syscalls_per_cycle", 1), ("startup_ms", 3)))
    report += f"| {row['output'].upper()} | {row['target']} | {row['interval_ms']:,} | {measurements} |\n"

report += """
### Measurement windows

| Interval (ms) | Sample intervals per steady trial | Median wall time per trial (s) | Observed sample gap median [min–max] (ms) |
| ---: | ---: | ---: | ---: |
"""
for interval in (100, 1000, 10000):
    runs = [row for row in steady if row["interval_ms"] == interval]
    durations = [row["duration_sec"] for row in runs]
    values = gaps[interval]
    report += (f"| {interval:,} | {runs[0]['cycles']} | {statistics.median(durations):.3f} | "
               f"{statistics.median(values):.3f} [{min(values):.3f}–{max(values):.3f}] |\n")
report += f"""
## Method and environment

- The harness ran on logical CPU 3, with up to three steady or trace trials on CPUs 0, 1, and 2. The external target was an idle `sleep infinity`.
- **Steady state:** three independent launches per scenario. The first emitted sample establishes the start of the warm measurement window. CPU time comes from the delta of MicroAgent's `/proc/PID/schedstat` running time, divided by measured wall time for CPU percent or by completed sample intervals for CPU per cycle. The backend, target and harness CPU time are outside this measurement.
- **Memory:** agent RSS comes from `smaps_rollup` at the end of each steady window. Peak RSS is Linux `VmHWM` read at the same time and covers that launch through the measurement. Raw rows also retain `VmRSS`. The two procfs accounting interfaces can differ in granularity.
- **HTTP:** persistent loopback TCP with a responsive local backend returning HTTP 204 immediately after receiving a complete sample. The median time from complete request read to queuing a reply was {statistics.median(reply_times):.1f} µs, with a {min(reply_times):.1f}–{max(reply_times):.1f} µs range. STDOUT drained to a local pipe. Both sinks checked that each sample included all four metric families and the expected PID.
- **Syscalls:** three independent `strace` trials per scenario, two complete steady cycles per trace. Counts include the scheduler wait and procfs operations between consecutive samples. The table uses the second interval in each trace as the steady-state count. The first interval has three extra writes for the one-time transmission-active log, which is excluded from the steady-state count. Connection setup and process startup are outside both interval counts. The CPU measurements ran without tracing.
- **Startup:** nine serial launches per scenario on the harness CPU, timed from immediately before process launch through the first complete STDOUT sample or the first complete HTTP POST and queued acknowledgment. This includes process-launch overhead and uses the warm filesystem cache. The collection interval does not delay the first sample.
## Build and reproduction

```text
{build}
```

```sh
./benchmarks/run.sh {version}
```

The benchmark requires loopback sockets, procfs process accounting and permission to trace a child process.
"""
(RELEASE / "REPORT.md").write_text(report)
