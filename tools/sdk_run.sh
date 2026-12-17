#!/usr/bin/env bash
# Run a command inside org.gnome.Sdk//51 with MWCC/Wibo multiarch permissions,
# network access, home and /tmp mounts, and host uv on PATH.
#
#   tools/sdk_run.sh COMMAND [ARGS...]
#   tools/sdk_run.sh 'python3 configure.py --version GFZE01 && ninja'
set -euo pipefail
[ $# -ge 1 ] || { sed -n '2,6p' "$0"; exit 2; }

uv_path=$(command -v uv 2>/dev/null || true)
uv_dir=${uv_path:+$(dirname "$uv_path")}
cwd=$(pwd)

if [ $# -eq 1 ]; then
  cmd=$1
else
  printf -v cmd '%q ' "$@"
fi

exec flatpak run --command=sh \
  --devel --allow=multiarch --share=network \
  --filesystem=home --filesystem=/tmp \
  org.gnome.Sdk//51 -c \
  "${uv_dir:+export PATH=\"$uv_dir:\$PATH\"; }cd $(printf '%q' "$cwd") && $cmd"
