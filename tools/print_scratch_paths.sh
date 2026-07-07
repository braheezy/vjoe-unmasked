#!/usr/bin/env bash
set -euo pipefail

unit="${1:?usage: tools/print_scratch_paths.sh <unit> <function>}"
function_name="${2:?usage: tools/print_scratch_paths.sh <unit> <function>}"

printf '\nEdit scratch files:\n'
printf '  scratch/%s/%s.c\n' "$unit" "$function_name"
printf '  scratch/%s/%s.h\n' "$unit" "$function_name"
