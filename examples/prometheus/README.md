# MicroAgent with Prometheus and Grafana

This example monitors the existing demo application with MicroAgent HTTP Pull. Prometheus scrapes `/metrics` every second; Grafana uses the shared Process Overview dashboard.

## Run

From this directory:

```sh
docker compose up -d --build
```

Open [Grafana](http://localhost:3000/d/microagent-process/microagent-process-overview) (initial login `admin` / `admin`) or [Prometheus targets](http://localhost:9090/targets). Select instance `pull` in Grafana. Expect 33 MicroAgent metrics when all collectors succeed.

```promql
count({__name__=~"microagent_.*", instance="pull"})
```

The example uses a shared PID namespace with the demo, not the host. The bridge name follows the local firewall naming convention. HTTP endpoints published to the host are loopback-only. This is a local demonstration, not a production security configuration. Prometheus retains data for one day; data volumes persist after shutdown.

The Grafana host port is shared with the VictoriaMetrics example; stop that example before starting this one. Override `PROMETHEUS_VERSION` or `GRAFANA_VERSION` through the environment if needed. The Prometheus version is not yet pinned pending runtime testing.

## Stop

```sh
docker compose down
```
