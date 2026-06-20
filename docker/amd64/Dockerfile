FROM debian:bookworm-slim

RUN apt-get update \
    && apt-get install -y --no-install-recommends \
        ca-certificates \
        curl \
        ninja-build \
        python3 \
        unzip \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /work
