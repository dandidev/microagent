# MicroAgent

MicroAgent is a lightweight Linux process monitoring agent written in C, designed for ARM and x86_64 platforms, including embedded systems and resource-constrained environments such as Raspberry Pi. It collects process metrics directly from `/proc` and provides a modular architecture with pluggable encoders and outputs, currently supporting Prometheus text format over HTTP.

## Quick Start

### Requirements

- Linux (ARM or x86_64)
- GCC
- GNU Make
- A running VictoriaMetrics instance

### Build

```bash
make
```

### Run

Monitor MicroAgent itself using the default configuration:

```bash
./microagent
```

Monitor a specific process with a custom configuration:

```bash
./microagent --pid 1234 --interval 1000 --host 127.0.0.1 --port 8428
```

### Configuration

| Argument | Description | Default |
|---|---|---|
| `--pid <pid>` | Monitor a specific process instance. Exit when the process terminates. | Own PID |
| `--process <name>` | Monitor a process by name, with automatic discovery and rediscovery after termination. | Not set |
| `--interval` | Sampling interval in milliseconds | `1000` |
| `--host` | Destination IPv4 address | `127.0.0.1` |
| `--port` | Destination HTTP port | `8428` |

Metrics are collected directly from the Linux `/proc` filesystem and pushed to VictoriaMetrics in Prometheus text format over HTTP.

To stop MicroAgent gracefully, press `Ctrl+C` or send a `SIGTERM` signal.

## Compile-Time Collectors

MicroAgent uses a modular collector architecture. Each collector can be independently enabled or disabled at compile time, allowing the agent to be tailored to specific monitoring requirements.

### Available Collectors

| Collector | Data source | Metrics | Build option |
|---|---|---:|---|
| Status | `/proc/[pid]/status` | 20 | `WITH_STATUS` |
| Stat | `/proc/[pid]/stat` | 5 | `WITH_STAT` |
| IO | `/proc/[pid]/io` | 7 | `WITH_IO` |
| FD | `/proc/[pid]/fd` | 1 | `WITH_FD` |

All collectors are enabled by default.

### Process Monitoring Modes

MicroAgent supports two process monitoring modes.

#### PID-based monitoring

```bash
./microagent --pid 1234
```

Monitors a specific process instance. The process start time is verified to detect PID reuse. MicroAgent exits when the monitored process terminates.

#### Name-based monitoring

```bash
./microagent --process myapp
```

Monitors an application by its exact process name (`/proc/[pid]/comm`).

- If no matching process exists, MicroAgent waits.
- If exactly one matching process is found, monitoring starts.
- If multiple matching processes are found during discovery, MicroAgent waits until a unique match is available.
- If the monitored process terminates, MicroAgent automatically searches for a new matching process.
- Zombie and dead processes are excluded.

Process discovery is performed only when no valid monitored process is available, minimizing monitoring overhead.

The `--pid` and `--process` arguments are mutually exclusive. If neither is specified, MicroAgent monitors itself.

Note: Linux process names obtained from `/proc/[pid]/comm` are limited to 15 bytes, excluding the terminating null byte.

### Build Configuration

| Command | Enabled collectors |
|---|---|
| `make` | All collectors |
| `make WITH_STATUS=0` | Stat only |
| `make WITH_STAT=0` | Status only |
| `make WITH_IO=0` | Status and Stat |
| `make WITH_FD=0` | Status, Stat and IO |

Disabled collectors are completely excluded from compilation, reducing binary size and memory requirements.

Each collector has its own metric definitions, static value storage and validity bitmask. Metric collection, normalization, encoding and transmission are separated through a common interface.

No dynamic memory allocation is required by the collector architecture.

Building without any collectors is supported for binary size measurements, but the agent refuses to start without at least one enabled collector.

### Binary Size

Measured on x86_64 Linux using GCC with `-O2`:

| Status | Stat | IO | FD | Binary size |
|---|---|---|---|---:|
| Disabled | Disabled | Disabled | Disabled | 23,136 bytes |
| Disabled | Disabled | Disabled | Enabled | 27,640 bytes |
| Disabled | Disabled | Enabled | Disabled | 27,624 bytes |
| Disabled | Disabled | Enabled | Enabled | 28,032 bytes |
| Disabled | Enabled | Disabled | Disabled | 23,496 bytes |
| Disabled | Enabled | Disabled | Enabled | 28,008 bytes |
| Disabled | Enabled | Enabled | Disabled | 27,952 bytes |
| Disabled | Enabled | Enabled | Enabled | 28,368 bytes |
| Enabled | Disabled | Disabled | Disabled | 31,744 bytes |
| Enabled | Disabled | Disabled | Enabled | 32,152 bytes |
| Enabled | Disabled | Enabled | Disabled | 32,016 bytes |
| Enabled | Disabled | Enabled | Enabled | 32,432 bytes |
| Enabled | Enabled | Disabled | Disabled | 32,072 bytes |
| Enabled | Enabled | Disabled | Enabled | 32,488 bytes |
| Enabled | Enabled | Enabled | Disabled | 32,344 bytes |
| Enabled | Enabled | Enabled | Enabled | 36,856 bytes |

Actual binary size may vary depending on the target architecture, compiler and toolchain.

### Collector Documentation

MicroAgent collects process metrics directly from the Linux `/proc` filesystem.

#### `WITH_STATUS`

Collects process memory usage, thread count, file descriptor table capacity and context switch counters.

- Data source: `/proc/[pid]/status`
- Metrics: 20
- Documentation: [proc_pid_status(5)](https://man7.org/linux/man-pages/man5/proc_pid_status.5.html)

#### `WITH_STAT`

Collects CPU time, minor and major page faults, and process start time relative to system boot.

- Data source: `/proc/[pid]/stat`
- Metrics: 5
- Documentation: [proc_pid_stat(5)](https://man7.org/linux/man-pages/man5/proc_pid_stat.5.html)

#### `WITH_IO`

Collects process I/O statistics, including transferred bytes, read and write system calls, storage I/O and cancelled writes.

- Data source: `/proc/[pid]/io`
- Metrics: 7
- Documentation: [proc_pid_io(5)](https://man7.org/linux/man-pages/man5/proc_pid_io.5.html)

#### `WITH_FD`

Collects the number of open file descriptors, including files, sockets and pipes.

- Data source: `/proc/[pid]/fd`
- Metrics: 1
- Documentation: [proc_pid_fd(5)](https://man7.org/linux/man-pages/man5/proc_pid_fd.5.html)

### Linux Kernel Reference

For more information about the underlying data sources, see the official [Linux Kernel `/proc` Filesystem Documentation](https://www.kernel.org/doc/html/latest/filesystems/proc.html).

Metric availability may depend on the Linux kernel version, kernel configuration and process access permissions.

## Development Status

This project is currently under active development and is not yet production-ready. The main goals are simplicity, minimal resource usage, and zero external library dependencies.