# MicroAgent

MicroAgent is a lightweight Linux process monitoring agent written in C, designed for ARM and x86_64 platforms, including embedded systems and resource-constrained environments such as Raspberry Pi. It collects process metrics directly from `/proc` and provides a modular architecture with pluggable encoders and outputs, currently supporting Prometheus text format via HTTP Push and STDOUT.

## Quick Start

### Requirements

- Linux (AMD64, ARM64 or ARMv7)
- A running VictoriaMetrics instance or compatible HTTP endpoint when using HTTP Push output (not required for STDOUT)

### Download

Prebuilt, statically linked Linux binaries are available from [GitHub Releases](https://github.com/dandidev/microagent/releases).

| Architecture | Release archive |
| --- | --- |
| AMD64 (x86_64) | `microagent-0.1.0-linux-amd64.tar.gz` |
| ARM64 (aarch64) | `microagent-0.1.0-linux-arm64.tar.gz` |
| ARMv7 (32-bit ARM) | `microagent-0.1.0-linux-armv7.tar.gz` |

Download the archive for your architecture and the accompanying `SHA256SUMS` file. For example, on AMD64:

```bash
sha256sum --ignore-missing -c SHA256SUMS
tar -xzf microagent-0.1.0-linux-amd64.tar.gz
cd microagent-0.1.0-linux-amd64
./microagent --version
```

Official binaries include all collectors, both outputs and DNS support, with INFO logging enabled. No compiler or additional runtime libraries are required.

### Build from Source

To build MicroAgent yourself, you need:

- Linux (AMD64, ARM64 or ARMv7)
- GCC and libc development headers
- GNU Make
- Git (when cloning the repository)

Clone the repository and build the current development source:

```bash
git clone --branch develop https://github.com/dandidev/microagent.git
cd microagent
make
```

Verify the build:

```bash
./microagent --version
```

The default build includes all collectors, both outputs and DNS support, with INFO logging enabled. To create a customized build, pass the desired build options to Make. For example, to build without HTTP Push or DNS support:

```bash
make WITH_OUTPUT_HTTP_PUSH=0 WITH_DNS=0
```

See [Build Configuration](#build-configuration) for all available options. To build a Docker image from source, see [Docker Support](#docker-support).

### Run

Monitor MicroAgent itself using the default configuration:

```bash
./microagent
```

Monitor a specific process with a custom configuration:

```bash
./microagent --output http-push --pid 1234 --interval 1000 --target-host 127.0.0.1 --target-port 8428
```

Write metrics directly to standard output without a metrics backend:

```bash
./microagent --output stdout
```

### Docker

Official Docker images are available from GitHub Container Registry (GHCR) for AMD64, ARM64 and ARMv7.

Run MicroAgent using Docker:

```bash
docker run --rm --network host \
    -e MICROAGENT_SERVICE=myapp \
    -e MICROAGENT_TARGET_HOST=127.0.0.1 \
    ghcr.io/dandidev/microagent:0.1.0
```

To start a complete monitoring environment with a demo application and VictoriaMetrics, build the local MicroAgent image from the repository root and start the Compose example:

```bash
docker build -t dandidev/microagent:latest .
cd examples/standalone
docker compose up
```

Open the VictoriaMetrics UI at http://localhost:8428/vmui/.

## Configuration

MicroAgent can be configured through command-line arguments and environment variables.

Configuration is loaded once at startup, in the following order:

1. Default values
2. Environment variables
3. Command-line arguments

Each configuration level overrides the previous one.

Invalid configuration values cause MicroAgent to exit at startup, even if a higher-priority configuration would override them.

### Runtime Options

| Argument | Environment variable | Default | Description |
| --- | --- | --- | --- |
| `--pid` | `MICROAGENT_PID` | Own PID | Process ID to monitor |
| `--process` | `MICROAGENT_PROCESS` | Unset | Process name to monitor |
| `--service` | `MICROAGENT_SERVICE` | Unset | Logical service name |
| `--instance` | `MICROAGENT_INSTANCE` | Unset | Service instance identifier |
| `--hostname` | `MICROAGENT_HOSTNAME` | System hostname | Metric source hostname |
| `--interval` | `MICROAGENT_INTERVAL` | `1000` | Collection interval in milliseconds |
| `--output` | `MICROAGENT_OUTPUT` | First enabled output (see below) | Output selection (`http-push`, `stdout`, or `http-pull`) |
| `--target-host` | `MICROAGENT_TARGET_HOST` | `127.0.0.1` | Metric destination IPv4 or IPv6 address, or a hostname (requires DNS support) |
| `--target-port` | `MICROAGENT_TARGET_PORT` | `8428` | Metric destination port |
| `--target-path` | `MICROAGENT_TARGET_PATH` | `/api/v1/import/prometheus` | HTTP request path |
| `--listen-address` | `MICROAGENT_LISTEN_ADDRESS` | `127.0.0.1` | HTTP Pull bind address or `dual` |
| `--listen-port` | `MICROAGENT_LISTEN_PORT` | `9469` | HTTP Pull listen port |

PID and process name are mutually exclusive within the same configuration level.

If neither is specified, MicroAgent monitors itself.

Service and instance are optional metric labels and do not affect process selection.

### General Options

```bash
./microagent --help
./microagent --version
```

Both options must be used on their own and exit without starting monitoring. Help displays the outputs available in the current build.

### Output Selection

MicroAgent supports one active output at a time. All outputs use the same Prometheus text format.

| Output | Description |
| --- | --- |
| `http-push` | Sends metrics to an HTTP endpoint using POST requests. |
| `stdout` | Writes metrics directly to standard output without requiring a network connection or metrics backend. |
| `http-pull` | Collects a fresh sample for each bodyless GET request to `/metrics`. Requires a build with HTTP Pull enabled. |

The first enabled output in this order is the default: HTTP Push, STDOUT, HTTP Pull. Selecting an output that is not included in the build is rejected.

Each build accepts configuration for every output it includes, even when another output is selected. If an output is omitted from the build, its environment variables are ignored and its command-line options are rejected. Help lists settings for compiled-in outputs.

STDOUT keeps metric data separate from operational logs, which are written to `stderr`.

```bash
./microagent --output stdout
./microagent --output stdout > metrics.txt
```

#### Migrating from 0.1.0 to 0.2.0

- Change `--output http` to `--output http-push`.
- Change `MICROAGENT_OUTPUT=http` to `MICROAGENT_OUTPUT=http-push`.
- Replace `WITH_OUTPUT_HTTP` with `WITH_OUTPUT_HTTP_PUSH` in Make invocations, Docker build arguments, and build automation.

The old output value is rejected in 0.2.0. HTTP Push remains the default when included in the build. The target host, port, and path options and environment variables retain their existing names.

STDOUT writes use non-blocking I/O with `poll()` when the output is temporarily not writable. A slow reader can delay metric collection. SIGINT and SIGTERM allow shutdown while waiting for a full pipe, but a partially written sample may remain in the output stream.

### HTTP Pull

Install your distribution's GNU libmicrohttpd 1.x development package and `pkg-config`. Build and run with:

```bash
make WITH_OUTPUT_HTTP_PULL=1
./microagent --output http-pull
curl http://127.0.0.1:9469/metrics
```

Set `--listen-address ::` for an IPv6-only wildcard listener, or use a numeric address for a specific interface. Use a bare IPv6 address in configuration and brackets in URLs. An explicit `dual` bind listens on all IPv4 and IPv6 interfaces on a single socket.

```bash
./microagent --output http-pull --listen-address ::1 --listen-port 9469
MICROAGENT_OUTPUT=http-pull MICROAGENT_LISTEN_ADDRESS=dual MICROAGENT_LISTEN_PORT=9469 ./microagent
```

Pull collects on demand, so `--interval` applies only to periodic outputs. The listener returns Prometheus text with `Content-Type: text/plain; version=0.0.4; charset=utf-8`. A scrape returns HTTP 503 when metrics are unavailable. A missing named process is rediscovered on later scrapes. When a scrape detects that a fixed PID has terminated, MicroAgent returns 503 and exits after that response. An idle listener does not poll process state.

The limits are eight connections, a 32 KiB libmicrohttpd memory pool per connection, and five seconds of connection inactivity. Clients that keep making I/O progress can hold slots beyond five seconds. In testing, eight clients slowly sending incomplete requests occupied every slot and prevented a legitimate scrape until a slot was released. At capacity, new connections can fail before receiving an HTTP status. The inactivity timeout provides no absolute request-header deadline, connection lifetime, or scrape rate limit. SIGINT and SIGTERM stop the listener and release connections and queued responses.

The encoder reuses its existing scratch buffer, capped at 128 KiB. libmicrohttpd copies only the encoded bytes for each active response. Eight maximum-sized responses could retain up to 1 MiB of payload copies in addition to the per-connection pools, scratch buffer, library and allocator overhead, and kernel socket buffers. Actual memory depends on payload sizes and active connections.

Direct HTTP Pull is intended for loopback or trusted scrapers. Pull serves plaintext without authentication. For access from an untrusted network, place an HTTP gateway in front of MicroAgent. The gateway must enforce an absolute request-header deadline, and network controls must prevent clients from bypassing it. Validate both controls for any documented untrusted-network deployment using the [release validation plan](docs/release-validation.md).

### Process Selection

PID-based monitoring targets a specific process instance and stops when the process terminates.

Name-based monitoring uses the Linux process name (`comm`) and automatically discovers the process again after termination.

During discovery, MicroAgent waits until exactly one matching process is available.

Linux process names are limited to 15 bytes, excluding the terminating null byte.

### Command-Line Examples

Monitor a specific process:

```bash
./microagent --pid 1234
```

Monitor a process by name and assign a service identity:

```bash
./microagent --process myapp --service payment
```

### Environment Variable Examples

```bash
MICROAGENT_PROCESS=myapp \
MICROAGENT_SERVICE=payment \
MICROAGENT_INSTANCE=payment-01 \
MICROAGENT_TARGET_HOST=192.168.1.100 \
./microagent
```

Each MicroAgent process has its own environment, allowing multiple instances to run independently on the same host.

Environment-based configuration can be supplied through systemd, Docker, Docker Compose and Kubernetes without additional MicroAgent configuration files.

### Metric Identity

Metrics include the following labels:

- `host`: Metric source hostname.
- `process`: Monitored process name.
- `pid`: Current process ID.
- `service`: Logical service name (optional).
- `instance`: Service instance identifier (optional).

The target host, port and path define the metric destination and are independent of the metric source identity.

## Build Configuration

### Collectors

All collectors are enabled by default.

Individual collectors can be disabled at compile time using their corresponding `WITH_*` build options.

**Examples:**

```bash
# Build with all collectors
make
# Disable the IO collector
make WITH_IO=0
# Disable multiple collectors
make WITH_IO=0 WITH_FD=0
```

Disabled collectors are completely excluded from the binary.

See the collector documentation below for available build options.

### Outputs

HTTP Push and STDOUT are enabled by default. All outputs can be selected independently at compile time.

| Build option | Default | Description |
| --- | --- | --- |
| `WITH_OUTPUT_HTTP_PUSH` | `1` | Enable HTTP Push output |
| `WITH_OUTPUT_STDOUT` | `1` | Enable STDOUT output |
| `WITH_OUTPUT_HTTP_PULL` | `0` | Enable HTTP Pull output with GNU libmicrohttpd 1.x |

**Examples:**

```bash
# Build with both outputs
make
# Build with HTTP Push output only
make WITH_OUTPUT_STDOUT=0
# Build with STDOUT output only
make WITH_OUTPUT_HTTP_PUSH=0
# Build with HTTP Pull only
make WITH_OUTPUT_HTTP_PUSH=0 WITH_OUTPUT_STDOUT=0 WITH_OUTPUT_HTTP_PULL=1
```

Disabled outputs are excluded from the binary. Monitoring requires at least one enabled output.

Only Pull-enabled builds query `pkg-config` and dynamically link libmicrohttpd. A distribution library built with TLS support can load and initialize GnuTLS and its dependencies even when MicroAgent runs HTTP Push or STDOUT. MicroAgent uses libmicrohttpd for plaintext HTTP only. Keep Pull disabled for the existing dependency-free static musl builds and scratch release image.

### Logging

The logging level is selected at compile time using the `LOG_LEVEL` build option.

| Log level | Enabled levels |
| --- | --- |
| `ERROR` | ERROR |
| `WARN` | ERROR, WARN |
| `INFO` (default) | ERROR, WARN, INFO |
| `DEBUG` | ERROR, WARN, INFO, DEBUG |

**Examples:**

```bash
# Build with the default logging level
make
# Build with warnings and errors only
make LOG_LEVEL=WARN
# Build with detailed debug logging
make LOG_LEVEL=DEBUG
# Combine collector and logging options
make WITH_IO=0 LOG_LEVEL=WARN
```

Disabled logging levels are excluded at compile time, including their log messages and function calls.

ERROR logging is always enabled.

All log messages are written to `stderr`, keeping operational logs separate from metric data.

DEBUG logging includes HTTP requests, metric payloads and HTTP response headers.

### DNS Support

DNS resolution for HTTP Push output is enabled by default and can be disabled at compile time using the `WITH_DNS` build option.

**Examples:**

```bash
# Build with DNS support
make
# Build without DNS support
make WITH_DNS=0
```

With DNS support enabled, hostnames can resolve to IPv4 and IPv6 addresses. MicroAgent resolves a hostname when opening a connection, starting with the first transmission attempt. It tries the returned addresses in libc order and discards the list after the connection attempt. Failed resolution or connection attempts are retried during subsequent transmission attempts.

Numeric IPv4 and IPv6 destinations work with or without DNS support.

MicroAgent reuses an active HTTP connection without another lookup. A new connection resolves the hostname again. TCP connection establishment has a shared three-second budget that starts after DNS resolution. Each address gets an equal share of the time remaining among the addresses still to try. Immediate failures leave their unused time for later addresses. Synchronous DNS and the separate three-second socket send and receive timeouts are outside the TCP budget.

For IPv6, use a bare literal or one pair of brackets, for example `--target-host ::1 --target-port 8428` or `--target-host '[::1]' --target-port 8428`. Set the port separately for both forms.

Link-local unicast addresses require a scope. Use a raw `%` followed by an existing interface name or decimal interface index in the agent's network namespace, for example `MICROAGENT_TARGET_HOST='fe80::1234%eth0'` or `MICROAGENT_TARGET_HOST='fe80::1234%2'`. The HTTP `Host` header brackets IPv6 literals and omits the local scope.

DNS resolution uses libc and requires no additional library dependencies.

## Docker Support

MicroAgent provides a minimal Docker image based on `scratch`.

The binary is statically linked against musl libc using a multi-stage build. The final image contains only the executable, without a shell, package manager or additional runtime libraries.

### Published Images

```bash
docker pull ghcr.io/dandidev/microagent:0.1.0
```

The `latest` tag is also available. Use a versioned tag for reproducible deployments. Docker selects the image for the host architecture automatically.

### Build

```bash
docker build -t dandidev/microagent:latest .
```

All compile-time configuration options are available as Docker build arguments.

Build an image with STDOUT output only:

```bash
docker build \
    --build-arg WITH_OUTPUT_HTTP_PUSH=0 \
    --build-arg WITH_OUTPUT_STDOUT=1 \
    -t dandidev/microagent:stdout .
```

Build an image with HTTP Push output only:

```bash
docker build \
    --build-arg WITH_OUTPUT_HTTP_PUSH=1 \
    --build-arg WITH_OUTPUT_STDOUT=0 \
    -t dandidev/microagent:http-push .
```

### Run

```bash
docker run --rm --network host ghcr.io/dandidev/microagent:0.1.0
```

Numeric IPv4 and IPv6 HTTP Push targets in 0.2.0 work in both DNS build configurations. Hostname targets require DNS support and can resolve to IPv4 and IPv6.

Run the default image with STDOUT output and no network access:

```bash
docker run --rm --network none ghcr.io/dandidev/microagent:0.1.0 --output stdout
```

Run the STDOUT-only image using its default output:

```bash
docker run --rm --network none dandidev/microagent:stdout
```

### Demo Application

A standalone demo application is available in `examples/demo/` for testing and demonstrating MicroAgent collectors.

It generates repeating patterns of CPU usage, memory allocation, thread activity, file descriptors and file I/O within a single process.

The demo also provides a minimal scratch-based Docker image.

```bash
docker build -t dandidev/microagent-demo:latest examples/demo/
```

```bash
docker run --rm dandidev/microagent-demo:latest
```

### Docker Compose Examples

The following Docker Compose examples are available:

| Example | Description |
|---|---|
| `examples/sidecar/` | Application and MicroAgent with an existing metrics backend. |
| `examples/standalone/` | Complete monitoring environment with VictoriaMetrics. |
| `examples/multiple/` | Multiple independently monitored applications with a shared metrics backend. |
| `examples/telegraf/` | Push-to-pull monitoring through a minimal Telegraf gateway. |

### Process Isolation

MicroAgent shares the PID namespace of the monitored application using `pid: service:<application>`.

Each application can be monitored independently without exposing the host PID namespace or requiring privileged mode in the provided examples.

### Container Lifecycle

When PID 1 terminates, Linux terminates all remaining processes within its PID namespace, including MicroAgent.

In this case, both the application and its MicroAgent container must be started again.

MicroAgent can be restarted independently without interrupting the monitored application.

### Connection Recovery

When using HTTP Push output, MicroAgent automatically reconnects when the metrics backend becomes available again. No manual agent restart is required.

## Collector Documentation

MicroAgent collects process metrics directly from the Linux `/proc` filesystem.

### `WITH_STATUS`

Collects process memory usage, thread count, file descriptor table capacity and context switch counters.

- Data source: `/proc/[pid]/status`
- Metrics: 20
- Documentation: [proc_pid_status(5)](https://man7.org/linux/man-pages/man5/proc_pid_status.5.html)

### `WITH_STAT`

Collects CPU time, minor and major page faults, and process start time relative to system boot.

- Data source: `/proc/[pid]/stat`
- Metrics: 5
- Documentation: [proc_pid_stat(5)](https://man7.org/linux/man-pages/man5/proc_pid_stat.5.html)

### `WITH_IO`

Collects process I/O statistics, including transferred bytes, read and write system calls, storage I/O and cancelled writes.

- Data source: `/proc/[pid]/io`
- Metrics: 7
- Documentation: [proc_pid_io(5)](https://man7.org/linux/man-pages/man5/proc_pid_io.5.html)

### `WITH_FD`

Collects the number of open file descriptors, including files, sockets and pipes.

- Data source: `/proc/[pid]/fd`
- Metrics: 1
- Documentation: [proc_pid_fd(5)](https://man7.org/linux/man-pages/man5/proc_pid_fd.5.html)

### Linux Kernel Reference

For more information about the underlying data sources, see the official [Linux Kernel `/proc` Filesystem Documentation](https://www.kernel.org/doc/html/latest/filesystems/proc.html).

Metric availability may depend on the Linux kernel version, kernel configuration and process access permissions.

## Development Status

MicroAgent 0.1.0 is the first public release. The project is under active development. The main goals are simplicity, minimal resource usage, and minimal dependencies.

AMD64 has been tested natively on Linux. ARM64 and ARMv7 builds have passed functional smoke tests under QEMU; native ARM hardware validation is still pending.

This is an early release. Evaluate MicroAgent in your target environment before using it in production.

## License

MicroAgent is licensed under the GNU General Public License v3.0.

See the [LICENSE](LICENSE) file for details.
