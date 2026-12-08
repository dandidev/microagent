# Changelog

## [0.1.0]

Initial public release.

### Added

- Process monitoring by PID or process name.
- Automatic self-monitoring when no target process is specified.
- Automatic process rediscovery in name-based monitoring mode.
- 33 metrics covering CPU, memory, process status, I/O and open file descriptors.
- Prometheus text format encoding.
- HTTP and STDOUT outputs.
- Persistent HTTP connections with automatic reconnection.
- Optional DNS resolution.
- Configurable collection interval and metric labels.
- Command-line and environment variable configuration.
- Compile-time collector, output and logging configuration.
- Graceful shutdown handling.
- Docker images for AMD64, ARM64 and ARMv7.
- Docker Compose integration examples.
