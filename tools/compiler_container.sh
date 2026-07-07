#!/usr/bin/env bash
set -euo pipefail

image="${VJOE_DOCKER_IMAGE:-vjoe-unmasked-gc-amd64}"
name="${VJOE_COMPILER_CONTAINER:-vjoe-unmasked-gc-compiler}"
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

case "${1:-}" in
  build)
    docker build --platform linux/amd64 -t "$image" -f "$root/docker/amd64/Dockerfile" "$root"
    ;;
  start)
    if docker ps --format '{{.Names}}' | grep -qx "$name"; then
      exit 0
    fi
    if docker ps -a --format '{{.Names}}' | grep -qx "$name"; then
      docker start "$name" >/dev/null
      exit 0
    fi
    docker run -d \
      --name "$name" \
      --platform linux/amd64 \
      -u "$(id -u):$(id -g)" \
      -v "$root:/work" \
      -w /work \
      "$image" \
      sleep infinity >/dev/null
    ;;
  stop)
    if docker ps --format '{{.Names}}' | grep -qx "$name"; then
      docker stop "$name" >/dev/null
    fi
    ;;
  exec)
    shift
    "$0" start
    docker exec -w /work "$name" "$@"
    ;;
  *)
    cat >&2 <<EOF
usage: tools/compiler_container.sh <build|start|stop|exec> [command...]
EOF
    exit 2
    ;;
esac
