# VictoriaMetrics and Grafana

A small local integration example using the existing demo workload. Two MicroAgent sidecars monitor the same process, one using HTTP Push and one using HTTP Pull. VictoriaMetrics stores both streams; Grafana provisions the shared dashboard automatically.

From this directory:

```sh
docker compose up -d --build
```

Open <http://localhost:3000/d/microagent-process/microagent-process-overview> (initial Grafana login: `admin` / `admin`; change the password when prompted). Select `push` or `pull` in the Instance filter. The VictoriaMetrics UI is at <http://localhost:8428/vmui/> and scrape status at <http://localhost:8428/targets>.

Check that each instance supplies 33 series in VMUI:

```promql
count by (instance) ({__name__=~"microagent_.*"})
```

Both agents use the published 0.2.0 images. Backend image tags can be overridden with `VM_VERSION` and `GRAFANA_VERSION` in `.env`; pin validated tags before publishing this example. The example uses a dedicated bridge and loopback-only published ports. It is intended for local testing, not untrusted network access. No host PID namespace or elevated capabilities are required. If the demo container is recreated, recreate its sidecars too.

Stop with `docker compose down`. Add `-v` only to intentionally remove stored metrics and Grafana data.
