
# MicroAgent benchmarks

## Execution efficiency

The execution efficiency benchmark measures executable footprint,
user-space hardware performance counters and system calls.

### Building benchmark binaries

From the repository root, build all 14 benchmark variants:

```sh
make -j benchmark-build VERSION=0.2.0
```

Build only dynamically linked variants:

```sh
make -j benchmark-variants VERSION=0.2.0
```

Build only statically linked and stripped variants:

```sh
make benchmark-variants-static VERSION=0.2.0
```

Seven output combinations are built for each linking mode:

- STDOUT
- HTTP Push
- HTTP Pull
- STDOUT and HTTP Push
- STDOUT and HTTP Pull
- HTTP Push and HTTP Pull
- Full (all output modes)

All benchmark executables include all four collectors.

Benchmark executables are stored in `benchmarks/bin/`.
This directory is excluded from Git.

### Running benchmarks

Run hardware performance counter measurements:

```sh
make benchmark
```

Run hardware performance counter and system call measurements:

```sh
make benchmark-full
```

When no executables are specified, all seven output combinations
are measured in both dynamic and static builds.

Missing build groups are built automatically. Existing executables
are reused without rebuilding.

After modifying the source code or build configuration, explicitly
rebuild the benchmark executables before running new measurements.


### Preventing system suspension

For long benchmark runs, the optional `--no-sleep` argument
prevents automatic system suspension using `systemd-inhibit`.

```sh
make benchmark-full BENCHMARK_ARGS="--no-sleep"
```

For release benchmarks:

```sh
make benchmark-full BENCHMARK_ARGS="--release 0.2.0 --no-sleep"
```

The inhibitor remains active throughout the benchmark, including
automatic builds, and is released when the benchmark terminates.

This option requires systemd-inhibit, a running systemd-logind
service and sufficient permissions to acquire an inhibitor lock.

If the inhibitor cannot be acquired, the benchmark does not start.

No persistent power management settings are modified.


### Measuring selected executables

Specific executables can be selected using `BENCHMARK_ARGS`:

```sh
make benchmark BENCHMARK_ARGS="benchmarks/bin/microagent-stdout-static"
```

Measure both full variants:

```sh
make benchmark-full BENCHMARK_ARGS="benchmarks/bin/microagent-full benchmarks/bin/microagent-full-static"
```

Measure all static variants:

```sh
make benchmark-full BENCHMARK_ARGS="benchmarks/bin/microagent-*-static"
```

The benchmark script can also be executed directly:

```sh
./benchmarks/execution_efficiency.sh
./benchmarks/execution_efficiency.sh --syscalls
./benchmarks/execution_efficiency.sh benchmarks/bin/microagent-full-static --syscalls
```

Executables outside the benchmark directory can also be measured.

### Release benchmarks

For release measurements, start with a clean build:

```sh
make benchmark-clean
make -j benchmark-build VERSION=0.2.0
make benchmark-full BENCHMARK_ARGS="--release 0.2.0 --no-sleep"
```

Release mode checks the reported version of each executable.
Git tags are not required.

Executable hashes identify the measured artifacts, but source
and build provenance are not independently verified.

### Measurement scope

The benchmark records:

- Executable size, ELF sections, Text, Data and BSS.
- Linking mode and direct dynamic dependencies.
- Executable version and SHA-256 hash.
- User-space hardware performance counters.
- Instructions, cycles, cache misses, branches and branch misses
  per completed collection.
- IPC, branch miss rate and cache MPKI.
- System call counts and system calls per completed collection
  when system call measurements are enabled.

Raw measurement results are included in the report.

### Workload

The script monitors an idle external process using all four
collectors, provided they are enabled in the executable.

Each supported output mode is measured independently:

- STDOUT: periodic collection at a one-second interval.
- HTTP Push: periodic collection at a one-second interval,
  using a local ncat receiver.
- HTTP Pull: sequential curl requests over IPv4 loopback,
  approximately once per second.

Hardware counters and system calls are measured in separate
61-second trials.

Measurements include process startup and shutdown. Hardware
counters cover user space only.

Measurement cases are executed sequentially without CPU affinity.

### Repeated measurements

Each executable and output mode combination is measured using:

- Five hardware performance counter trials.
- Three system call trials, when enabled.

Each metric is summarized using its minimum, median and maximum
across valid trials.

Hardware event and system call counts are normalized by the
number of completed collections in each trial.

The comparison overview contains median values for all measured
executable and output mode combinations.

### Measurement validation

Each trial is validated before its results are included in
statistical comparisons.

Validation includes:

- At least 55 completed collections.
- No invalid collections or requests.
- 33 distinct metric names per completed collection.
- Matching monitored process identifier.
- Expected final metric.
- Valid hardware performance counter values.
- 100% reported hardware counter running ratio.
- Consistent system call totals.

Invalid trials are excluded from statistical summaries, but their
raw measurement results remain available in the report.

Collection validation checks the expected metric count, process
identifier and collection boundary. It does not independently
verify the complete metric catalog or individual metric values.

HTTP request accounting and measurement termination may introduce
boundary differences between measured work and completed
collections.

### Measurement duration

The complete benchmark includes 14 executables and 24 executable
and output mode combinations.

| Benchmark | Trials | Approximate duration |
| --- | ---: | ---: |
| All variants, perf only | 120 | 2 h 2 min |
| All variants, perf and strace | 192 | 3 h 15 min |
| Static variants, perf only | 60 | 1 h 1 min |
| Static variants, perf and strace | 96 | 1 h 38 min |
| Full static variant, perf only | 15 | 15 min |
| Full static variant, perf and strace | 24 | 24 min |

These durations exclude compilation and measurement setup.

### Requirements

The benchmark requires:

- Linux.
- Bash.
- GNU binutils.
- GNU coreutils.
- util-linux.
- GNU awk or a compatible awk implementation.
- grep.
- file.
- iproute2 (ss).

Additional requirements depend on the measurement and output mode:

- perf for hardware performance counters.
- strace for system call measurements.
- curl for HTTP Pull.
- ncat for HTTP Push.
- GNU Make and a suitable native compiler for missing dynamic builds.
- GNU libmicrohttpd 1.x development package and pkg-config for
  native builds with HTTP Pull support.
- Docker for missing static builds.
- systemd-inhibit and a running systemd-logind service for
  optional sleep inhibition (--no-sleep).

The host must permit hardware performance counter access and
tracing of child processes.

### Reports

Each execution writes a unique Markdown report under:

- `benchmarks/development/`
- `benchmarks/release-<version>/`

Development reports are excluded from Git.

Release reports can be committed to the repository.

Each report includes:

- Comparison overview.
- Measurement environment.
- Executable footprint and binary details.
- Individual measurement trials.
- Statistical summaries.
- Raw measurement results.

Detailed results are written during execution. The comparison
overview is generated after normal benchmark completion.

Interrupted benchmarks may leave partial reports.

### Comparing results

Keep the measurement environment consistent across comparisons.

- Avoid unrelated CPU-intensive workloads.
- Prevent system suspension during measurements.
- Keep hardware and operating system configurations consistent.
- Use only valid trials for statistical comparisons.
- Prefer instruction counts when comparing execution efficiency.

Hardware counter results may vary with host activity, CPU scheduling,
compiler configuration and linked libraries.

Instruction counts are generally more stable than cycle counts,
but may still vary between trials.

Dynamic and static builds use different build environments,
compilers, C libraries and stripping configurations. Differences
between these builds cannot be attributed to linking mode alone.

### Cleaning benchmark binaries

Remove benchmark executables without removing the normal
MicroAgent executable:

```sh
make benchmark-clean
```

Remove both normal and benchmark executables:

```sh
make clean
```

Neither cleanup target removes benchmark reports.
