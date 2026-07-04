#!/usr/bin/env bash
# Launcher: runs the game from its own directory so relative shader/asset paths resolve.
set -e
cd "$(dirname "$(readlink -f "$0")")"
exec ./voxel_clone "$@"
