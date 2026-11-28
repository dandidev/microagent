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
| `--pid` | Target process ID | MicroAgent PID |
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

All collectors are enabled by default.

### Build Configuration

| Command | Enabled collectors |
|---|---|
| `make` | All collectors |
| `make WITH_STATUS=0` | Stat only |
| `make WITH_STAT=0` | Status only |

Disabled collectors are completely excluded from compilation, reducing binary size and memory requirements.

Each collector has its own metric definitions, static value storage and validity bitmask. Metric collection, normalization, encoding and transmission are separated through a common interface.

No dynamic memory allocation is required by the collector architecture.

Building without any collectors is supported for binary size measurements, but the agent refuses to start without at least one enabled collector.

### Binary Size

Measured on x86_64 Linux using GCC with `-O2`:

| Configuration | Binary size |
|---|---:|
| All collectors | 32,072 bytes |
| Status only | 27,648 bytes |
| Stat only | 23,496 bytes |
| No collectors | 23,136 bytes |

Actual binary size may vary depending on the target architecture, compiler and toolchain.

## Development Status

This project is currently under active development and is not yet production-ready. The main goals are simplicity, minimal resource usage, and zero external library dependencies.