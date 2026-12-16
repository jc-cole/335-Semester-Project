#!/usr/bin/env bash
set -euo pipefail
project_dir=$(cd -- "$(dirname -- "$0")" && pwd)
mkdir -p "$project_dir/out"
docker run --rm --user "$(id -u):$(id -g)" \
  --mount "type=bind,src=$project_dir/source,dst=/source,readonly" \
  --mount "type=bind,src=$project_dir/out,dst=/out" \
  devkitpro/devkitarm@sha256:116afba8df8453961de2936ffab20dd441edf4d682856c1ec8b0e53d7ed0bbf5 \
  sh -ec 'mkdir -p /tmp/life-3ds/source; cp /source/*.c /tmp/life-3ds/source/; cp /opt/devkitpro/examples/3ds/templates/application/Makefile /tmp/life-3ds/Makefile; cd /tmp/life-3ds; make; cp life-3ds.3dsx /out/life-3ds.3dsx'
echo "Built $project_dir/out/life-3ds.3dsx"
