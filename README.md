# MicroAgent

MicroAgent monitors a Linux process from `/proc` on x86-64, ARM64, and ARMv7. It exports up to 33 metrics in Prometheus text format through one selected output.

- **Collect locally. Calculate centrally.** MicroAgent reports process measurements. The backend calculates rates, aggregates, and alerts.
- **Pay only for what you use.** Collectors, outputs, and Push DNS support can be selected at build time.
- **Minimize by design, not by compression.** The core uses no explicit heap allocation and runs on one thread. Libraries can allocate internally.
- **Never monitor at the expense of the monitored application.** Choose the collectors and collection or scrape cadence appropriate for the monitored process. Pull collects on demand, with no background collector or persistent metric cache.
- **One collection pipeline. Multiple triggers and outputs.** Periodic ticks and eligible scrapes use the same sampling, normalization, and encoding logic.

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

## Quick start from develop

On Linux with GCC, libc development headers, GNU Make, and Git:

```sh
git clone --branch develop https://github.com/dandidev/microagent.git
cd microagent
make
./microagent --output stdout
```

This monitors MicroAgent itself and prints a sample once per second. Stop with Ctrl+C. To push to a compatible backend listening on localhost:

```sh
./microagent --output http-push --target-host 127.0.0.1 --target-port 8428
```

For Pull, install GNU libmicrohttpd 1.x development headers and `pkg-config`, then build and start the listener:

```sh
make WITH_OUTPUT_HTTP_PULL=1
./microagent --output http-pull
```

From another terminal, run `curl http://127.0.0.1:9469/metrics`. Read the [Pull deployment policy](docs/usage.md#http-pull-deployment) before exposing the listener beyond trusted scrapers.

## Published v0.1.0

Get the published Linux archives from the [v0.1.0 release](https://github.com/dandidev/microagent/releases/tag/v0.1.0) or use the published image `ghcr.io/dandidev/microagent:0.1.0`. These artifacts use the [v0.1.0 instructions](https://github.com/dandidev/microagent/blob/v0.1.0/README.md). The source quick start above uses the current implementation, including renamed Push options and optional HTTP Pull.

## Reference

- [Usage, configuration, deployment, and migration from v0.1.0](docs/usage.md)
- [Build profiles, Docker, and dependencies](docs/build.md)
- [Metric and label reference](docs/metrics.md)
- [Architecture and process sampling](docs/architecture.md)
- [Compose examples](docs/usage.md#integration-examples) and [Telegraf gateway](examples/telegraf/README.md)
- [Release validation](docs/release-validation.md), [benchmark reproduction](docs/benchmarks.md), and [changelog](CHANGELOG.md)

MicroAgent is licensed under the [GNU General Public License v3.0](LICENSE).
