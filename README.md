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

## Development Status

This project is currently under active development and is not yet production-ready. The main goals are simplicity, minimal resource usage, and zero external library dependencies.