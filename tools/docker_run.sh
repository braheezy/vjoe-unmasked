#!/usr/bin/env bash
set -euo pipefail

target="${1:-relink}"
image="${VJOE_DOCKER_IMAGE:-vjoe-unmasked-gc-amd64}"

docker build --platform linux/amd64 -t "$image" -f docker/amd64/Dockerfile .
docker run --rm --platform linux/amd64 \
  -u "$(id -u):$(id -g)" \
  -v "$PWD:/work" \
  -w /work \
  "$image" \
  python3 tools/docker_link.py "$target"
