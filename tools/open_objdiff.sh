#!/usr/bin/env bash
set -euo pipefail

project_dir="${1:?usage: tools/open_objdiff.sh <sandbox-dir>}"

if command -v objdiff >/dev/null 2>&1; then
  objdiff -p "$project_dir" >/dev/null 2>&1 &
  exit 0
fi

if [[ -n "${OBJDIFF_APP:-}" ]]; then
  open "$OBJDIFF_APP" --args -p "$project_dir"
  exit 0
fi

if open -Ra objdiff >/dev/null 2>&1; then
  open -a objdiff --args -p "$project_dir"
  exit 0
fi

cat >&2 <<EOF
error: objdiff launcher not found

Install objdiff, put an objdiff CLI on PATH, or set OBJDIFF_APP to the macOS
application name/path, for example:

  OBJDIFF_APP=/Applications/objdiff.app task objdiff UNIT=redhot/movie FUNC=fn_800E5E6C
EOF
exit 1
