#!/usr/bin/env bash

set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="${BUILD_DIR:-$ROOT_DIR/build}"
BUILD_TYPE="${BUILD_TYPE:-Release}"
GENERATOR="${CMAKE_GENERATOR:-Ninja}"

if command -v nproc >/dev/null 2>&1; then
	DEFAULT_JOBS="$(nproc)"
else
	DEFAULT_JOBS=4
fi

BUILD_JOBS="${BUILD_JOBS:-$DEFAULT_JOBS}"

echo "[build.sh] Root directory : $ROOT_DIR"
echo "[build.sh] Build directory: $BUILD_DIR"
echo "[build.sh] Build type     : $BUILD_TYPE"
echo "[build.sh] Generator      : $GENERATOR"
echo "[build.sh] Parallel jobs  : $BUILD_JOBS"

cmake \
	-S "$ROOT_DIR" \
	-B "$BUILD_DIR" \
	-G "$GENERATOR" \
	-DCMAKE_BUILD_TYPE="$BUILD_TYPE" \
	"$@"

cmake --build "$BUILD_DIR" --parallel "$BUILD_JOBS"

echo "[build.sh] Build completed successfully."