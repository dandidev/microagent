# MicroAgent benchmarks

## Execution efficiency

From the repository root, run:

```sh
./benchmarks/execution_efficiency.sh
```

When no executables are specified, the script measures all seven output combinations in both dynamic and static builds. Missing build variants are built automatically. Existing executables are reused without rebuilding.

Specific executables can also be measured:

```sh
./benchmarks/execution_efficiency.sh ./microagent-stdout-static
./benchmarks/execution_efficiency.sh ./microagent-full ./microagent-full-static
./benchmarks/execution_efficiency.sh ./microagent-full-static --release 0.2.0
```

### Measurement scope

The benchmark records:

- Executable size, ELF sections, Text, Data and BSS.
- Linking mode and direct dynamic dependencies.
- Executable version and SHA-256 hash.
- User-space hardware performance counters.
- Instructions, cycles, cache misses, branches and branch misses per completed collection.
- IPC, branch miss rate and cache MPKI.
- System call counts and system calls per completed collection.

Raw measurement results are included in the report.

### Workload

The script monitors an idle external process using all four collectors, provided they are enabled in the executable.

Each supported output mode is measured independently:

- STDOUT: periodic collection at a one-second interval.
- HTTP Push: periodic collection at a one-second interval, using a local ncat receiver.
- HTTP Pull: sequential curl requests over IPv4 loopback, approximately once per second.

Hardware counters and system calls are measured in separate 61-second trials. Measurements include process startup and shutdown. Hardware counters cover user space only.

### Requirements

The benchmark requires Linux, Bash, GNU binutils, GNU coreutils and util-linux.

Additional requirements depend on the measurement and output mode:

- perf for hardware performance counters.
- strace for system call measurements.
- curl for HTTP Pull.
- ncat for HTTP Push.
- GNU Make and a suitable native compiler for missing dynamic builds.
- Docker for missing static builds.

The host must permit hardware performance counter access and tracing of child processes.

### Reports

Each execution writes a unique Markdown report under:

- `benchmarks/development/`
- `benchmarks/release-<version>/`

Release mode checks the reported version of each executable. Git tags are not required.

Executable hashes identify the measured artifacts, but source and build provenance are not independently verified.

Keep the measurement environment consistent across comparisons. Hardware counter results may vary with host activity, CPU scheduling, compiler configuration and linked libraries.