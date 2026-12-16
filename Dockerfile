
FROM alpine:3.23 AS build-env

RUN apk add --no-cache gcc=15.2.0-r2 musl-dev=1.2.5-r24 make binutils

ARG WITH_OUTPUT_HTTP_PULL=0
RUN if [ "$WITH_OUTPUT_HTTP_PULL" = 1 ]; then \
        set -eu; \
        apk add --no-cache pkgconf; \
        cd /tmp; \
        wget -q https://ftp.gnu.org/gnu/libmicrohttpd/libmicrohttpd-1.0.11.tar.gz; \
        echo 'f227a044b75688e449b58ddedf0582255cc562899ff69f173a8ef76439744b4e  libmicrohttpd-1.0.11.tar.gz' | sha256sum -c; \
        tar -xzf libmicrohttpd-1.0.11.tar.gz; \
        cd libmicrohttpd-1.0.11; \
        CFLAGS=-O2 ./configure --disable-https --disable-shared --enable-static \
            --disable-doc --disable-examples --disable-poll --disable-epoll --disable-sendfile \
            > /tmp/mhd-configure.log 2>&1 || { cat /tmp/mhd-configure.log; exit 1; }; \
        tail -n 55 /tmp/mhd-configure.log; \
        if grep -E 'custom build with missing symbols|unrecognized options' /tmp/mhd-configure.log; then exit 1; fi; \
        make -j2 && make install; \
        test -f /usr/local/lib/libmicrohttpd.a; \
    fi

FROM build-env AS builder

WORKDIR /build

COPY Makefile .
COPY LICENSE /licenses/MicroAgent.txt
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
ARG VERSION=0.2.1

RUN PKG_CONFIG_PATH=/usr/local/lib/pkgconfig make CC="gcc -static" PKG_CONFIG="pkgconf --static" \
    VERSION=${VERSION} \
    WITH_STATUS=${WITH_STATUS} \
    WITH_STAT=${WITH_STAT} \
    WITH_IO=${WITH_IO} \
    WITH_FD=${WITH_FD} \
    WITH_DNS=${WITH_DNS} \
    WITH_OUTPUT_HTTP_PUSH=${WITH_OUTPUT_HTTP_PUSH} \
    WITH_OUTPUT_HTTP_PULL=${WITH_OUTPUT_HTTP_PULL} \
    WITH_OUTPUT_STDOUT=${WITH_OUTPUT_STDOUT} \
    LOG_LEVEL=${LOG_LEVEL}

RUN strip /build/microagent

RUN set -eu; cd /tmp; \
    wget -q https://distfiles.alpinelinux.org/distfiles/v3.23/musl-1.2.5.tar.gz; \
    echo 'a9a118bbe84d8764da0ea0d28b3ab3fae8477fc7e4085d90102b8596fc7c75e4  musl-1.2.5.tar.gz' | sha256sum -c; \
    tar -xOf musl-1.2.5.tar.gz musl-1.2.5/COPYRIGHT > /licenses/musl.txt; \
    wget -qO GCC-Runtime-Library-Exception.txt https://raw.githubusercontent.com/gcc-mirror/gcc/releases/gcc-15.2.0/COPYING.RUNTIME; \
    echo '9d6b43ce4d8de0c878bf16b54d8e7a10d9bd42b75178153e3af6a815bdc90f74  GCC-Runtime-Library-Exception.txt' | sha256sum -c; \
    cp GCC-Runtime-Library-Exception.txt /licenses/; \
    if [ "$WITH_OUTPUT_HTTP_PULL" = 1 ]; then \
        cp /tmp/libmicrohttpd-1.0.11/COPYING /licenses/libmicrohttpd.txt; \
        printf '%s\n' 'MicroAgent HTTP Pull uses libmicrohttpd under LGPL 2.1.' \
            "Corresponding source and rebuild instructions: https://github.com/dandidev/microagent/releases/tag/v$VERSION" \
            > /licenses/REBUILD.txt; \
    fi

FROM scratch
LABEL org.opencontainers.image.description="Minimal-footprint Linux process monitoring for embedded systems, containers, and resource-constrained environments."

COPY --from=builder /build/microagent /microagent
COPY --from=builder /licenses/ /licenses/

ENTRYPOINT ["/microagent"]