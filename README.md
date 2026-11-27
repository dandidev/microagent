# MicroAgent

MicroAgent is a lightweight Linux process monitoring agent written in C, designed for ARM and x86_64 platforms, including embedded systems and resource-constrained environments such as Raspberry Pi. It collects process metrics directly from `/proc` and provides a modular architecture with pluggable encoders and outputs, currently supporting Prometheus text format over HTTP.

## Build

Requirements: GCC and GNU Make.

```bash
make
```

## Run

```bash
./microagent
```

## Development Status

This project is currently under active development and is not yet production-ready. The main goals are simplicity, minimal resource usage, and zero external library dependencies.