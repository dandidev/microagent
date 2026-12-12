FROM alpine:3.23 AS builder

RUN apk add --no-cache gcc musl-dev make binutils

WORKDIR /build

COPY Makefile .
COPY include/ include/
COPY src/ src/

ARG WITH_STATUS=1
ARG WITH_STAT=1
ARG WITH_IO=1
ARG WITH_FD=1
ARG WITH_DNS=1
ARG WITH_OUTPUT_HTTP_PUSH=1
ARG WITH_OUTPUT_STDOUT=1
ARG LOG_LEVEL=INFO

RUN make CC="gcc -static" \
    WITH_STATUS=${WITH_STATUS} \
    WITH_STAT=${WITH_STAT} \
    WITH_IO=${WITH_IO} \
    WITH_FD=${WITH_FD} \
    WITH_DNS=${WITH_DNS} \
    WITH_OUTPUT_HTTP_PUSH=${WITH_OUTPUT_HTTP_PUSH} \
    WITH_OUTPUT_STDOUT=${WITH_OUTPUT_STDOUT} \
    LOG_LEVEL=${LOG_LEVEL}

RUN strip /build/microagent

FROM scratch

COPY --from=builder /build/microagent /microagent

ENTRYPOINT ["/microagent"]