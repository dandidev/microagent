FROM golang:1.27-trixie AS builder

WORKDIR /src
RUN git clone --branch v1.40.4 --depth 1 https://github.com/influxdata/telegraf.git .
RUN CGO_ENABLED=0 go build -trimpath \
    -tags 'custom,inputs.http_listener_v2,parsers.prometheus,outputs.prometheus_client' \
    -ldflags '-s -w -X github.com/influxdata/telegraf/internal.Version=1.40.4' \
    -o /out/telegraf ./cmd/telegraf

FROM scratch

COPY --from=builder /out/telegraf /telegraf
COPY telegraf.conf /etc/telegraf/telegraf.conf

USER 65532:65532
EXPOSE 8428 9273
ENTRYPOINT ["/telegraf"]
CMD ["--config", "/etc/telegraf/telegraf.conf"]
