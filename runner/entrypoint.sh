#!/bin/sh
set -eu
# Only initialize the container's own named volumes. No host checkout is mounted.
chown runner:runner /state /codex
if [ -f /run/secrets/runner_token ]; then
    install -o runner -g runner -m 600 /run/secrets/runner_token /state/enrollment.token
    export FACTORY_TOKEN_FILE=/state/enrollment.token
fi
if [ ! -e /state/cache/native-tools ]; then
    mkdir -p /state/cache
    cp -a /opt/tool-cache/. /state/cache/
    chown -R runner:runner /state/cache
fi
exec gosu runner "$@"
