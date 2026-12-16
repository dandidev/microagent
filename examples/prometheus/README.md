# MicroAgent with Prometheus and Grafana

This example monitors the existing demo application with MicroAgent HTTP Pull. Prometheus scrapes `/metrics` every second; Grafana uses the shared Process Overview dashboard.

## Run

From this directory:

```sh
docker compose up -d --build
```

Open [Grafana](http://localhost:3000/d/microagent-process/microagent-process-overview) (initial login `admin` / `admin`; change the password when prompted).

Select `pull` in the Instance filter.

Additional endpoints:

- [Prometheus UI](http://localhost:9090/)
- [Scrape targets](http://localhost:9090/targets)

Check that the instance supplies 33 metrics when all collectors succeed:

```promql
count({__name__=~"microagent_.*", instance="pull"})
```

## Configuration

Image versions are pinned in [compose.yaml](compose.yaml) and can be overridden through environment variables or a local `.env` file.

| Component | Environment variable |
| --- | --- |
| MicroAgent | `MICROAGENT_VERSION` |
| Prometheus | `PROMETHEUS_VERSION` |
| Grafana | `GRAFANA_VERSION` |

The example uses a shared PID namespace with the demo, not the host. No elevated capabilities are required. If the demo container is recreated, recreate its sidecar too.

The bridge name follows the local firewall naming convention. HTTP endpoints published to the host are loopback-only. This is a local demonstration, not a production security configuration.

Prometheus retains data for one day. Data volumes persist after shutdown.

The Grafana host port is shared with the VictoriaMetrics example; stop that example before starting this one.

## Stop

```sh
docker compose down
```

Add `-v` only to intentionally remove stored metrics and Grafana data.