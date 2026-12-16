# Changelog

## [0.2.1]

### Added

- Reusable Grafana dashboard for process monitoring.
- VictoriaMetrics and Grafana integration example with HTTP Push and HTTP Pull.
- Prometheus and Grafana integration example with HTTP Pull.
- Automatic Grafana datasource and dashboard provisioning.
- Detailed collector and procfs error diagnostics, including file paths, error descriptions, and numeric errno values where applicable.
- Documentation for process visibility, procfs permissions, UID/GID configuration, and partial metric collection.
- Documentation for Linux procfs memory accounting limitations.

### Changed

- Pinned tested container image versions in the new monitoring examples, with environment variable overrides.
- Reorganized the main README around Docker quick start, integration examples, and Grafana dashboard usage.
- Simplified documentation and removed redundant release-specific references.

### Fixed

- Build artifact ignore rules that excluded Grafana dashboard files.

### Validation

- Verified permission error diagnostics and partial metric collection.
- Confirmed that reported HWM fluctuations originate from Linux procfs.
- Completed a nearly 12-hour functional stability test with HTTP Push and HTTP Pull monitoring the same demo process.
- Both output modes consistently reported all 33 metrics, with no container restarts or WARN/ERROR messages.

## [0.2.0]

### Added

- Numeric IPv6 and scoped link-local HTTP Push destinations.
- Dual-stack Push hostname resolution with sequential address fallback and a shared TCP connection budget.
- Optional request-driven HTTP Pull with IPv4, IPv6, dual-stack listening, and bounded connection resources.
- Telegraf Push-to-scrape integration example.
- Execution efficiency benchmarks covering executable footprint, hardware performance counters, and system calls.
- Benchmark measurement validation, repeated trials, statistical summaries, and comparison tables.
- Optional system suspension inhibition during benchmark runs.
- Complete benchmark results for all 14 dynamic and static build variants.

### Changed

- Release archives and images are profile-qualified. Pull plus STDOUT builds now default to HTTP Pull.
- Renamed the HTTP output to `http-push` and its build flag to `WITH_OUTPUT_HTTP_PUSH`. See [migration from v0.1.0](https://github.com/dandidev/microagent/blob/v0.2.0/docs/usage.md#migration-from-v010).
- Unified output selection, triggering, and configuration through compiled module descriptors and option tables. Compiled-out module settings are no longer available.
- Unified process sampling and reused the validated STAT observation for STAT metrics while retaining the final identity check.
- Simplified Prometheus label assembly while preserving metric names and payload semantics.
- Replaced the previous benchmark infrastructure with a Bash-based execution efficiency benchmark integrated into Make.
- Restructured documentation and added architecture, metric, build, deployment, release validation, and benchmark references.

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
