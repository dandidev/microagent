# Build and packaging reference

Building MicroAgent requires Linux, a C11 compiler such as GCC, libc development headers, and GNU Make. Use Git to obtain the source.

The supported Linux targets are AMD64 (x86-64), ARM64 (AArch64), and ARMv7. Validation has used native x86-64 and ARM functional smoke tests under QEMU. QEMU results do not represent native ARM performance.

## Build profiles

The default Make build enables all collectors, HTTP Push, STDOUT, and Push DNS, with INFO logging. Use at least one collector and one output for monitoring.

| Make setting | Default | Purpose |
| --- | --- | --- |
| `WITH_STATUS` | `1` | Process status metrics. |
| `WITH_STAT` | `1` | STAT metrics. Identity checks still use STAT when this collector is disabled. |
| `WITH_IO` | `1` | Process I/O metrics. |
| `WITH_FD` | `1` | Open file descriptor count. |
| `WITH_OUTPUT_HTTP_PUSH` | `1` | Periodic HTTP POST delivery. |
| `WITH_OUTPUT_HTTP_PULL` | `0` | Request-driven HTTP listener. |
| `WITH_OUTPUT_STDOUT` | `1` | Periodic STDOUT delivery. |
| `WITH_DNS` | `1` | Resolve hostnames for HTTP Push. |
| `LOG_LEVEL` | `INFO` | Set the compile-time threshold to `ERROR`, `WARN`, `INFO`, or `DEBUG`. |

Collector and output flags are independent. Set a flag to `0` to omit that module. See the [metric catalog](metrics.md) and [runtime settings](usage.md#configuration).

```sh
# Default
make
# HTTP Push only with numeric destinations
make WITH_OUTPUT_STDOUT=0 WITH_DNS=0
# STDOUT only with two collectors
make WITH_OUTPUT_HTTP_PUSH=0 WITH_DNS=0 WITH_IO=0 WITH_FD=0
# HTTP Pull only
make WITH_OUTPUT_HTTP_PUSH=0 WITH_OUTPUT_STDOUT=0 WITH_OUTPUT_HTTP_PULL=1 WITH_DNS=0
# All three outputs compiled in
make WITH_OUTPUT_HTTP_PULL=1
```

MicroAgent logs to stderr. Compile-time filtering removes disabled log levels. DEBUG HTTP Push logs can include request payloads and response headers.

## Dependencies and licenses

Push and STDOUT need libc. DNS uses libc resolution.

Pull-enabled builds also need `pkg-config` and GNU libmicrohttpd 1.x development headers and library. The normal system-package build uses dynamic linking.

A system libmicrohttpd compiled with HTTPS support can bring in GnuTLS and its transitive dependencies even when Pull is inactive and MicroAgent serves no TLS. Pull-disabled builds skip the libmicrohttpd package query and link.

MicroAgent uses the [GNU General Public License v3.0](../LICENSE). GNU libmicrohttpd's upstream licensing includes LGPL 2.1 or later and offers an eCos license option for builds without HTTPS support. Consult the license notices supplied with the exact library build.

For any redistributed profile, confirm the applicable notices and terms for libc and all included dependencies against the actual artifact.

## Static musl and Docker

The repository Dockerfile builds MicroAgent with musl on Alpine, strips the executable, and copies it into a scratch image together with the applicable license notices.

All collector, output, DNS, and logging settings listed above are also available as Docker build arguments. The `VERSION` build argument overrides the default application version.

For a local STDOUT-only image:

```sh
docker build --build-arg WITH_OUTPUT_HTTP_PUSH=0 \
    --build-arg WITH_DNS=0 -t microagent:local-stdout .
docker run --rm --network none microagent:local-stdout
```

For a local Push-only image:

```sh
docker build --build-arg WITH_OUTPUT_STDOUT=0 \
    -t microagent:local-push .
```

For a local Pull-only image:

```sh
docker build --build-arg WITH_OUTPUT_HTTP_PUSH=0 \
    --build-arg WITH_OUTPUT_HTTP_PULL=1 \
    --build-arg WITH_OUTPUT_STDOUT=0 \
    --build-arg WITH_DNS=0 -t microagent:local-pull .
```

These tags identify local builds.

## Release profiles

| Profile | Default output | Push DNS | HTTP server library |
| --- | --- | --- | --- |
| `http-push` | HTTP Push | Enabled | None |
| `http-pull` | HTTP Pull | Disabled | Static GNU libmicrohttpd with HTTPS disabled |

Both profiles include all 33 metrics and STDOUT. Each is built for AMD64, ARM64, and ARMv7 using static musl and a scratch image.

See the [download section](../README.md#download) for published archives and container images.

### Rebuild HTTP Pull with a modified library

The distributed HTTP Pull executable statically links GNU libmicrohttpd under LGPL 2.1. The accompanying license permits modifying the combined work for your own use and reverse engineering to debug those modifications.

Download and unpack the corresponding-source archive for the distributed executable. It includes the complete application and library source, the Alpine musl source inputs, and the build recipe.

To relink, extract and modify the libmicrohttpd source, then repack it with the original top-level `libmicrohttpd-1.0.11` directory.

Put the resulting `libmicrohttpd-1.0.11.tar.gz` next to the extracted Dockerfile. In that copy of the Dockerfile, add `COPY libmicrohttpd-1.0.11.tar.gz /tmp/` just before the Pull build step. Remove the libmicrohttpd download command and replace its pinned SHA-256 with the checksum of your modified tarball.

Run from the extracted source tree:

```sh
docker buildx build --platform linux/amd64 --load -t microagent:local-pull \
    --build-arg WITH_OUTPUT_HTTP_PUSH=0 \
    --build-arg WITH_OUTPUT_HTTP_PULL=1 \
    --build-arg WITH_DNS=0 .
```

Choose `linux/arm64` or `linux/arm/v7` for those targets.

See the [release validation checklist](release-validation.md#packaging-and-publication-checklist).
