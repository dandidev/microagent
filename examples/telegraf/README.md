# MicroAgent with Telegraf

This example connects two instances of the demo application to a pull-based monitoring backend. Each MicroAgent sidecar shares its demo's PID namespace and identifies its samples with `instance="demo1"` or `instance="demo2"`.

## How It Works

```text
demo1 ← MicroAgent ──┐
                     ├─ HTTP POST → Telegraf ← GET /metrics ─ VictoriaMetrics
demo2 ← MicroAgent ──┘
         ingestion network                 monitoring network
```

MicroAgent uses the `http-push` output to send Prometheus text to `http://telegraf:8428/api/v1/import/prometheus`. Telegraf returns HTTP 204 on successful ingestion and exposes the latest cached value for each series at `http://telegraf:9273/metrics`. VictoriaMetrics scrapes that endpoint every second. The matching Prometheus input and output formats preserve metric names and labels, and `honor_labels` preserves the application instance label at scrape time.

Telegraf 1.40.4 is built with the HTTP listener, Prometheus parser and Prometheus client output. The gateway runs as a non-root user in a scratch image. It joins both Docker networks, while VictoriaMetrics joins only the monitoring network. The gateway ports are available within Docker. Only the VictoriaMetrics UI and API are published on host loopback. This example uses plain HTTP.

## Start

First [build the demo image](../../docs/usage.md#demo-image). Then start the example from the repository root. Compose builds both MicroAgent sidecars from the current source.

```bash
cd examples/telegraf
docker compose up --build -d
```

Open `http://127.0.0.1:8428/vmui/` and query `microagent_fd_open{service="demo"}`. Once both sidecars have sent metrics, the query returns a series for each instance.

## Metric Expiration

A cached series expires five seconds after Telegraf last updates it. Stop one sidecar to see its series disappear from the gateway on subsequent scrapes while the other instance keeps sending:

```bash
docker compose stop microagent1
sleep 6
docker compose start microagent1
```

Previously scraped samples remain in VictoriaMetrics. The gateway holds the latest value per series, so a newer push can replace an intermediate sample before VictoriaMetrics scrapes it.

## Stop

```bash
docker compose down
```

The `metrics-data` volume retains the recorded samples for the next startup.
