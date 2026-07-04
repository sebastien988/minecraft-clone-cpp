#!/usr/bin/env bash
# One-shot build script for Linux / macOS.
# Windows users: use `cmake -S . -B build && cmake --build build --config Release` in a Developer Command Prompt.
set -euo pipefail
cd "$(dirname "$(readlink -f "$0")")"

echo "==> Configuring (Release)..."
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release

echo "==> Building..."
cmake --build build -j"$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)"

echo
echo "==> Done. Run with:"
echo "    ./build/voxel_clone"
