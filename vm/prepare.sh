#!/usr/bin/env bash
set -euo pipefail

# Keep Linux tools, objects, Ninja state, and the factory queue on the VM disk.
# The source checkout stays shared at /work. Reapply the mount after each boot.
cd /work
test -d build || mkdir build
if ! mountpoint -q /work/build; then
  # Seed only the pinned, platform independent compiler pack from the host cache.
  if test -d build/tools/compilers && ! test -d /var/lib/vjoe/build/tools/compilers; then
    mkdir -p /var/lib/vjoe/build/tools
    cp -a build/tools/compilers /var/lib/vjoe/build/tools/
  fi
  sudo mount --bind /var/lib/vjoe/build /work/build
fi
printf 'VM workspace: /work\nVM build storage: /var/lib/vjoe/build\n'
