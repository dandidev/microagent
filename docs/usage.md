# Usage and deployment

This guide describes MicroAgent v0.2.0. For a v0.1.0 binary or image, use the [v0.1.0 README](https://github.com/dandidev/microagent/blob/v0.1.0/README.md).

## Configuration

MicroAgent loads defaults, then environment variables, then CLI arguments. Each level overrides valid values from the previous level. An invalid environment value fails startup even if a CLI argument would override it. Use CLI options as separate name and value arguments. Run `./microagent --help` or `./microagent --version` on its own.

| CLI argument | Environment variable | Default | Meaning |
| --- | --- | --- | --- |
| `--pid` | `MICROAGENT_PID` | Own PID | Monitor a fixed process ID. |
| `--process` | `MICROAGENT_PROCESS` | Unset | Discover a target by exact Linux `comm` name. |
| `--hostname` | `MICROAGENT_HOSTNAME` | System hostname | Override the metric source hostname. |
| `--service` | `MICROAGENT_SERVICE` | Unset | Optional service label. |
| `--instance` | `MICROAGENT_INSTANCE` | Unset | Optional instance label. |
| `--interval` | `MICROAGENT_INTERVAL` | `1000` | Periodic collection interval in milliseconds. |
| `--output` | `MICROAGENT_OUTPUT` | First compiled output | Select `http-push`, `stdout`, or `http-pull`. |
| `--target-host` | `MICROAGENT_TARGET_HOST` | `127.0.0.1` | Push destination address or hostname. |
| `--target-port` | `MICROAGENT_TARGET_PORT` | `8428` | Push destination port. |
| `--target-path` | `MICROAGENT_TARGET_PATH` | `/api/v1/import/prometheus` | Push POST request path. |
| `--listen-address` | `MICROAGENT_LISTEN_ADDRESS` | `127.0.0.1` | Pull numeric bind address or `dual`. |
| `--listen-port` | `MICROAGENT_LISTEN_PORT` | `9469` | Pull listening port. |

PID and name are mutually exclusive within one configuration level. The CLI can replace an environment PID with a name or an environment name with a PID. Linux `comm` names are limited to 15 bytes excluding the terminating NUL. See [process identity and sampling](architecture.md#process-identity-and-sampling).

Exactly one output runs. The first compiled output in this order is the default: HTTP Push, HTTP Pull, then STDOUT. A compiled-in output's settings remain visible and validated while it is inactive. A compiled-out output's environment variables are ignored, its CLI options and selection are rejected, and its settings are absent from help. Ports accept values from 1 through 65535.

```sh
./microagent --output stdout --pid 1234
MICROAGENT_PROCESS=myapp MICROAGENT_SERVICE=payment MICROAGENT_INSTANCE=payment-01 ./microagent --output stdout
```

The target host, port, and path describe delivery. They are independent of the metric source labels.

## HTTP Push

Push sends Prometheus text in an HTTP POST with `Content-Type: text/plain`. Use a numeric IPv4 address, a bare IPv6 literal, or an IPv6 literal enclosed in one pair of brackets. Specify the port separately. Numeric targets work with either DNS build setting. Hostnames require DNS support.

```sh
./microagent --output http-push --target-host '[::1]' --target-port 8428
MICROAGENT_TARGET_HOST='fe80::1234%eth0' ./microagent --output http-push
```

Link-local unicast needs a scope. Use a raw `%` and an existing interface name or decimal interface index in the agent's network namespace. The HTTP Host authority brackets IPv6 literals and omits the local scope. A hostname stays in the Host header regardless of the address chosen by DNS.

For hostnames, libc resolves IPv4 and IPv6 candidates when opening a connection. MicroAgent tries them sequentially in libc order and discards the result list after that attempt. TCP establishment has one three-second budget starting after DNS resolution. Remaining time is shared among candidates still to try. Immediate errors leave the unused time for later candidates. Synchronous DNS and the separate three-second send and receive socket timeouts sit outside that TCP budget.

Push treats a 2xx response as success. It only reuses a connection after a bodyless HTTP/1.1 204 response that allows keep-alive. A reused connection needs no new DNS lookup. If delivery fails, a later collection cycle can reconnect without restarting MicroAgent. An in-flight POST is never replayed in the same cycle.

## HTTP Pull

Build with `WITH_OUTPUT_HTTP_PULL=1` as described in the [build guide](build.md). The default bind is loopback-only. Use a bare numeric IPv4 or IPv6 bind address. An IPv6 URL needs brackets. The IPv6 wildcard `::` is IPv6-only. The explicit `dual` token listens on all IPv4 and IPv6 interfaces using one socket.

```sh
./microagent --output http-pull --listen-address ::1 --listen-port 9469
```

From a second terminal:

```sh
curl -g 'http://[::1]:9469/metrics'
```

For a trusted network that requires wildcard listening on both families:

```sh
MICROAGENT_OUTPUT=http-pull MICROAGENT_LISTEN_ADDRESS=dual ./microagent
```

Each eligible bodyless `GET /metrics` triggers a fresh sample. `--interval` only affects periodic outputs. The listener supports keep-alive and sequential responses to pipelined requests. Invalid requests do not trigger collection.

| Status | Meaning |
| --- | --- |
| `200` | Sample returned as `text/plain; version=0.0.4; charset=utf-8`. |
| `400` | Request framing indicates an unsupported body when the request reaches the handler. |
| `404` | Unknown path. |
| `405` | Unsupported method on `/metrics`. The response includes `Allow: GET`. |
| `500` | Encoding or response allocation failed. |
| `503` | Metrics are unavailable, including empty collection or a terminated fixed PID. |

libmicrohttpd can reject malformed or oversized requests before the handler, or close the connection without an application response. Named targets are rediscovered on later scrapes. When a scrape detects fixed-PID termination, MicroAgent tries to return a terminal 503 and stops when the response completes or the connection closes. An idle listener does not poll process state.

### HTTP Pull deployment

Direct HTTP Pull is intended for loopback or trusted scrapers. It serves plaintext without authentication. Untrusted access requires an HTTP gateway that enforces an absolute request-header deadline, with network controls restricting direct access that could bypass the gateway.

```mermaid
flowchart LR
    U["Untrusted scraper"] --> G["HTTP gateway with absolute request-header deadline"]
    G --> P["MicroAgent Pull on a restricted listener"]
    U -.->|"Direct access blocked"| P
```

The limits are eight connections, a 32 KiB libmicrohttpd memory pool per connection, and five seconds of connection inactivity. Clients that keep making I/O progress can hold slots beyond five seconds. In testing, eight clients sending incomplete requests slowly occupied all slots and prevented a legitimate scrape until a slot was released. At capacity, new connections can fail before receiving an HTTP status. The inactivity timeout provides no absolute header deadline, connection lifetime, or scrape rate limit.

The encoder scratch buffer is capped at 128 KiB. libmicrohttpd copies only the encoded bytes for each active response. Eight maximum-sized responses could retain up to 1 MiB of payload copies in addition to the pools, scratch buffer, library and allocator overhead, and kernel socket buffers. Actual memory depends on payload sizes and active connections. SIGINT and SIGTERM stop the listener and release connections and queued responses. See the [resource-protection and gateway validation plan](release-validation.md#http-pull-resource-protection).

## STDOUT

STDOUT uses the same sample format as the HTTP outputs and writes operational logs to stderr. It uses nonblocking writes with `poll()` when output is temporarily unavailable. A slow reader can delay collection. SIGINT and SIGTERM allow shutdown while waiting, though a partially written sample may remain in the stream.

```sh
./microagent --output stdout > metrics.txt
```
## Process visibility and permissions

MicroAgent reads process information from Linux procfs (`/proc`). A process being visible does not necessarily mean that all of its procfs entries are accessible.

When running MicroAgent in a container:

- Use `pid: service:<application>` to share the monitored application's PID namespace.
- Use `pid: host` when monitoring host processes.
- PID namespace sharing does not grant additional access permissions.

When monitoring a process owned by another user, access to entries such as `/proc/PID/io` and `/proc/PID/fd` may be restricted.

Running MicroAgent with the same UID and GID as the monitored process can resolve permission issues. For example, in Docker Compose:

```yaml
user: "1000:985"
```

Replace these values with the appropriate numeric UID and GID. Access also depends on kernel security checks, process attributes, user namespaces, and security policies.

Use the minimum permissions required. Privileged mode and additional capabilities should not be enabled by default.

### Partial metric collection

A collector failure does not prevent other collectors from providing metrics. MicroAgent continues to emit successfully collected metric groups.

Permission failures are reported with the affected procfs path, error description, and numeric errno:

```text
[WARN] Cannot open /proc/12345/io: Permission denied (errno=13)
[WARN] io collection failed
```

In this example, I/O metrics are omitted while other accessible metric groups remain available.

Missing metrics should not be interpreted as zero values.

## Integration examples

| Example | Use |
| --- | --- |
| [Sidecar](../examples/sidecar/compose.yaml) | Application and MicroAgent sharing a PID namespace, with an existing backend on the host. |
| [Standalone](../examples/standalone/compose.yaml) | Demo application, MicroAgent, and VictoriaMetrics. |
| [Multiple](../examples/multiple/compose.yaml) | Independently monitored applications using one backend. |
| [VictoriaMetrics and Grafana](../examples/victoriametrics/README.md) | HTTP Push and HTTP Pull monitoring with a provisioned Grafana dashboard. |
| [Prometheus and Grafana](../examples/prometheus/README.md) | HTTP Pull monitoring with a provisioned Grafana dashboard. |
| [Telegraf](../examples/telegraf/README.md) | MicroAgent pushes to Telegraf, which caches the latest series values for VictoriaMetrics to scrape. |

The sidecar examples use `pid: service:<application>` to share the monitored application's PID namespace without privileged mode. If its namespace's PID 1 terminates, the namespace's other processes terminate too. Start the application and sidecar again. Restarting only the sidecar does not interrupt the monitored application.

### Demo image

The demo generates repeating CPU, memory, thread, descriptor, and file I/O activity. Build it from the repository root:

```sh
docker build -t dandidev/microagent-demo:latest examples/demo/
```

### Standalone example

With the demo image built, run from the repository root:

```sh
docker build -t dandidev/microagent:latest .
cd examples/standalone
docker compose up
```

Open the VictoriaMetrics UI at `http://localhost:8428/vmui/`.

## Migration from v0.1.0

- Replace `--output http` with `--output http-push` and `MICROAGENT_OUTPUT=http` with `MICROAGENT_OUTPUT=http-push`.
- Replace `WITH_OUTPUT_HTTP` with `WITH_OUTPUT_HTTP_PUSH` in Make invocations, Docker build arguments, and build automation.
- Remove Push CLI settings from builds that omit Push. Those builds ignore Push environment settings.
- Keep existing target host, port, and path names for Push builds. Push remains the default when compiled in.

- Pull plus STDOUT builds now default to HTTP Pull. Set `--output stdout` or `MICROAGENT_OUTPUT=stdout` to retain STDOUT.
- Choose an explicit HTTP Push or HTTP Pull release profile when upgrading a published archive or image.

See the [v0.2.0 changelog](../CHANGELOG.md#020) for the rest of the 0.2.0 changes.