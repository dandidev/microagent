# MicroAgent with VictoriaMetrics and Grafana

This example monitors the existing demo application with two MicroAgent sidecars, one using HTTP Push and one using HTTP Pull. VictoriaMetrics stores both streams; Grafana uses the shared Process Overview dashboard.

## Run

From this directory:

```sh
docker compose up -d --build
```

Open [Grafana](http://localhost:3000/d/microagent-process/microagent-process-overview) (initial login `admin` / `admin`; change the password when prompted).

Select `push` or `pull` in the Instance filter.

Additional endpoints:

- [VictoriaMetrics UI](http://localhost:8428/vmui/)
- [Scrape targets](http://localhost:8428/targets)

Check that each instance supplies 33 metrics when all collectors succeed:

```promql
count by (instance) ({__name__=~"microagent_.*"})
```

## Configuration

The example uses the following tested image versions by default:

| Component | Environment variable | Default |
|---|---|---|
| MicroAgent | `MICROAGENT_VERSION` | `0.2.0` |
| VictoriaMetrics | `VM_VERSION` | `v1.157.0` |
| Grafana | `GRAFANA_VERSION` | `13.4.0` |

Versions can be overridden through environment variables or a local `.env` file.

The example uses a shared PID namespace with the demo, not the host. No elevated capabilities are required. If the demo container is recreated, recreate its sidecars too.

The bridge name follows the local firewall naming convention. HTTP endpoints published to the host are loopback-only. This is a local demonstration, not a production security configuration.

VictoriaMetrics retains data for one month. Data volumes persist after shutdown.

The Grafana host port is shared with the Prometheus example; stop that example before starting this one.

## Stop

```sh
docker compose down
```

Add `-v` only to intentionally remove stored metrics and Grafana data.