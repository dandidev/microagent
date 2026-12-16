# MicroAgent

**Minimal-footprint Linux process monitoring.**

MicroAgent monitors a Linux process from `/proc` on x86-64, ARM64, and ARMv7. It exports up to 33 metrics in Prometheus text format through one selected output: HTTP Push, HTTP Pull, or STDOUT.

Designed for embedded systems, containers, and Linux environments where monitoring overhead matters.

## Quick start with Docker

### HTTP Push

```sh
docker pull ghcr.io/dandidev/microagent:0.2.1-http-push
```

### HTTP Pull

```sh
docker pull ghcr.io/dandidev/microagent:0.2.1-http-pull
```

Start a self-monitoring HTTP Pull instance:

```sh
docker run --rm \
    -p 127.0.0.1:9469:9469 \
    ghcr.io/dandidev/microagent:0.2.1-http-pull \
    --listen-address 0.0.0.0
```

Retrieve metrics from another terminal:

```sh
curl http://127.0.0.1:9469/metrics
```

Read the [Pull deployment policy](docs/usage.md#http-pull-deployment) before exposing the listener beyond trusted scrapers.

## Docker Compose examples

Start a complete monitoring environment with a demo application, MicroAgent HTTP Push and HTTP Pull, VictoriaMetrics, and Grafana:

```sh
git clone --branch v0.2.1 https://github.com/dandidev/microagent.git
cd microagent/examples/victoriametrics
docker compose up -d --build
```

Open [Grafana](http://localhost:3000) using the initial credentials `admin` / `admin`.

The demo application generates repeating CPU, memory, thread, file descriptor, and I/O activity. Both MicroAgent instances monitor the same process, allowing HTTP Push and HTTP Pull measurements to be compared.

Stop the environment:

```sh
docker compose down
```

| Example | Description |
| --- | --- |
| [VictoriaMetrics and Grafana](examples/victoriametrics/) | HTTP Push and HTTP Pull with Grafana. |
| [Prometheus and Grafana](examples/prometheus/) | HTTP Pull with Grafana. |
| [Standalone](examples/standalone/) | Demo application, MicroAgent, and VictoriaMetrics. |
| [Multiple](examples/multiple/) | Independently monitored applications using one backend. |
| [Sidecar](examples/sidecar/) | Application and MicroAgent sharing a PID namespace. |
| [Telegraf](examples/telegraf/README.md) | Push-to-scrape integration through Telegraf. |

## Grafana dashboard

MicroAgent provides a reusable Grafana dashboard for process monitoring, with automatic datasource and dashboard provisioning in the VictoriaMetrics and Prometheus integration examples.

![MicroAgent Process Overview](dashboards/grafana/microagent-process.jpg)

The [dashboard definition](dashboards/grafana/microagent-process.json) is also available for standalone use.

## Design principles

- **Collect locally. Calculate centrally.** MicroAgent reports process measurements. The backend calculates rates, aggregates, and alerts.
- **Pay only for what you use.** Collectors, outputs, and Push DNS support can be selected at build time.
- **Minimize by design, not by compression.** The core uses no explicit heap allocation and runs on one thread. Libraries can allocate internally.
- **Never monitor at the expense of the monitored application.** Choose the collectors and collection or scrape cadence appropriate for the monitored process. Pull collects on demand, with no background collector or persistent metric cache.
- **One collection pipeline. Multiple triggers and outputs.** Periodic ticks and eligible scrapes use the same sampling, normalization, and encoding logic.

## Architecture

The output is selected once at startup. The three delivery paths below are alternatives.

```mermaid
flowchart TD
    T["Trigger for the selected output"] --> P["Validate process identity and start sample"]
    P --> C["Shared collection"]
    S["/proc/PID/status · STATUS · 20 metrics"] --> C
    A["/proc/PID/stat · STAT · 5 metrics"] --> P
    I["/proc/PID/io · IO · 7 metrics"] --> C
    F["/proc/PID/fd · FD · 1 metric"] --> C
    C --> N["Normalize valid metrics and recheck identity"]
    N --> E["Prometheus encoder"]
    E --> O{"Exactly one active output"}
    O -->|"http-push"| H["POST to backend"]
    O -->|"http-pull"| R["Reply to scraper"]
    O -->|"stdout"| W["Write to standard output"]
```

## Quick start from source

On Linux with GCC, libc development headers, GNU Make, and Git:

```sh
git clone --branch v0.2.1 https://github.com/dandidev/microagent.git
cd microagent
make
./microagent --output stdout
```

This monitors MicroAgent itself and prints a sample once per second. Stop with Ctrl+C.

To monitor a specific process by name or PID:

```sh
./microagent --output stdout --process myapp
./microagent --output stdout --pid 1234
```

To push to a compatible backend listening on localhost:

```sh
./microagent --output http-push --target-host 127.0.0.1 --target-port 8428
```

For Pull, install GNU libmicrohttpd 1.x development headers and `pkg-config`, then build and start the listener:

```sh
make WITH_OUTPUT_HTTP_PULL=1
./microagent --output http-pull
```

From another terminal:

```sh
curl http://127.0.0.1:9469/metrics
```

Read the [Pull deployment policy](docs/usage.md#http-pull-deployment) before exposing the listener beyond trusted scrapers.

See [process visibility and permissions](docs/usage.md#process-visibility-and-permissions) for permission requirements and partial metric collection.

## Download

MicroAgent is available in two release profiles:

| Profile | Included outputs | Default output |
| --- | --- | --- |
| `http-push` | HTTP Push, STDOUT | HTTP Push |
| `http-pull` | HTTP Pull, STDOUT | HTTP Pull |

Both profiles include all 33 metrics and are available for Linux AMD64, ARM64, and ARMv7.

- [Release archives](https://github.com/dandidev/microagent/releases)
- [Container images](https://github.com/dandidev?tab=packages&repo_name=microagent)

Select the release profile explicitly. The legacy `latest` image continues to reference v0.1.0.

See the [build and packaging reference](docs/build.md).

## Benchmarks

The v0.2.0 execution efficiency benchmark covers seven output
combinations in both dynamic and static builds.

All 192 measurement trials passed validation.

| Static build (v0.2.0) | Executable size |
| --- | ---: |
| STDOUT only | 71,976 bytes |
| HTTP Push + STDOUT | 100,648 bytes |
| HTTP Pull + STDOUT | 215,352 bytes |
| All outputs | 239,928 bytes |

See the [v0.2.0 benchmark results](benchmarks/release-0.2.0/)
and [benchmark methodology](docs/benchmarks.md).

## Reference

- [Usage, configuration, and deployment](docs/usage.md)
- [Build profiles, Docker, and dependencies](docs/build.md)
- [Metric and label reference](docs/metrics.md)
- [Architecture and process sampling](docs/architecture.md)
- [Release validation](docs/release-validation.md)
- [Benchmark methodology](docs/benchmarks.md)
- [Changelog](CHANGELOG.md)

MicroAgent is licensed under the [GNU General Public License v3.0](LICENSE).