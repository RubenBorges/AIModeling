#!/usr/bin/env bash

set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="${BUILD_DIR:-$ROOT_DIR/build}"

if [[ ! -d "$BUILD_DIR" ]]; then
	echo "[clean.sh] Nothing to clean. Build directory not found: $BUILD_DIR"
	exit 0
fi

echo "[clean.sh] Cleaning build directory: $BUILD_DIR"
cmake --build "$BUILD_DIR" --target clean
echo "[clean.sh] Clean complete."
