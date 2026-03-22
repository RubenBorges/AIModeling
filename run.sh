#!/usr/bin/env bash

set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="${BUILD_DIR:-$ROOT_DIR/build}"
EXECUTABLE_NAME="${EXECUTABLE_NAME:-YOLOv26_OpenVINO}"
EXECUTABLE_PATH="${EXECUTABLE_PATH:-$BUILD_DIR/$EXECUTABLE_NAME}"
AUTO_BUILD="${AUTO_BUILD:-1}"

echo "[run.sh] Root directory  : $ROOT_DIR"
echo "[run.sh] Build directory : $BUILD_DIR"
echo "[run.sh] Executable path : $EXECUTABLE_PATH"
echo "[run.sh] Auto-build      : $AUTO_BUILD"

if [[ ! -x "$EXECUTABLE_PATH" ]]; then
	if [[ "$AUTO_BUILD" == "1" ]]; then
		echo "[run.sh] Executable not found. Building project first..."
		BUILD_DIR="$BUILD_DIR" "$ROOT_DIR/build.sh"
	else
		echo "[run.sh] ERROR: Executable not found or not executable: $EXECUTABLE_PATH" >&2
		exit 1
	fi
fi

echo "[run.sh] Launching $EXECUTABLE_NAME"
exec "$EXECUTABLE_PATH" "$@"