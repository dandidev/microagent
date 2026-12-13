# Changelog

## Unreleased (0.2.0)

### Added

- Numeric IPv6 and scoped link-local HTTP Push destinations.
- Dual-stack Push hostname resolution with sequential address fallback and a shared TCP connection budget.
- Optional request-driven HTTP Pull with IPv4, IPv6, dual-stack listening, and bounded connection resources.
- Telegraf Push-to-scrape integration example.

### Changed

- Release archives and images are profile-qualified. Pull plus STDOUT builds now default to HTTP Pull.
- Renamed the HTTP output to `http-push` and its build flag to `WITH_OUTPUT_HTTP_PUSH`. See [migration from v0.1.0](docs/usage.md#migration-from-v010).
- Unified output selection, triggering, and configuration through compiled module descriptors and option tables. Compiled-out module settings are no longer available.
- Unified process sampling and reused the validated STAT observation for STAT metrics while retaining the final identity check.
- Simplified Prometheus label assembly while preserving metric names and payload semantics.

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
