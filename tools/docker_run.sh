#!/usr/bin/env bash
set -euo pipefail

target="${1:-relink}"
image="${VJOE_DOCKER_IMAGE:-vjoe-unmasked-gc-amd64}"
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

"$root/tools/docker_build.sh"
docker run --rm --platform linux/amd64 \
  -u "$(id -u):$(id -g)" \
  -v "$root:/work" \
  -w /work \
  "$image" \
  python3 tools/docker_link.py "$target"
