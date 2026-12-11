#!/bin/sh
# Older delivered snapshots attempted reviewer sandboxing inside Docker. Defer
# those calls without an agent turn; the coordinator performs read-only review.
if [ -n "${FACTORY_JOB_ID:-}" ]; then
    previous=''
    for argument in "$@"; do
        if { [ "$previous" = '-s' ] || [ "$previous" = '--sandbox' ]; } && [ "$argument" = 'read-only' ]; then
            echo 'Remote read-only review deferred to the Lima coordinator.' >&2
            exit 75
        fi
        case "$argument" in
            --sandbox=read-only) echo 'Remote read-only review deferred to the Lima coordinator.' >&2; exit 75 ;;
        esac
        previous="$argument"
    done
fi
exec /usr/local/bin/codex-real "$@"
