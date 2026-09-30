#!/usr/bin/env bash
set -euo pipefail

image="${VJOE_DOCKER_IMAGE:-vjoe-unmasked-gc-amd64}"
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
context="$root/docker/amd64"

docker build --platform linux/amd64 -t "$image" -f "$context/Dockerfile" "$context"
