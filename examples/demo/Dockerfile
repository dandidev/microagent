FROM alpine:3.23 AS builder

RUN apk add --no-cache gcc musl-dev make binutils

WORKDIR /build

COPY Makefile .
COPY demo.c .

RUN make CC="gcc -static"
RUN strip /build/demo

RUN mkdir -p /runtime/tmp && chmod 1777 /runtime/tmp

FROM scratch

COPY --from=builder /runtime/ /
COPY --from=builder /build/demo /demo

ENTRYPOINT ["/demo"]