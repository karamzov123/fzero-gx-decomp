#!/bin/sh
# full pre-commit gate: three region configures, ninja builds for every region with orig/<V>, + lint.
# Captures ninja output and prints one line per step (errors only on failure).
cd "$(dirname "$0")/../.." || exit 1
built=0
for v in GFZP01 GFZJ01 GFZE01; do
  python3 configure.py --version "$v" >/dev/null || { echo "$v configure FAILED"; exit 1; }
  if [ ! -d "orig/$v" ]; then
    echo "$v: configure-only (no orig/$v)"
    continue
  fi
  built=$((built + 1))
  out=$(ninja "build/$v/ok" 2>&1); rc=$?
  if [ $rc -eq 0 ]; then
    echo "$v: rc=0 stamp=$(stat -c %y "build/$v/ok" | cut -c12-19)"
  else
    echo "$v: rc=$rc"
    printf '%s\n' "$out" | grep -E "FAILED|Error|error|mismatch|sha1" | head -20
    exit 1
  fi
done
[ $built -gt 0 ] || { echo "no orig/<VERSION> directory found; nothing built" >&2; exit 1; }
out=$(uv run tools/fzgx.py lint 2>&1); rc=$?
printf '%s\n' "$out"
exit "$rc"
