#!/usr/bin/env bash

set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

echo "[hardclean.sh] Removing generated build directories and artifacts from: $ROOT_DIR"

rm -rf \
	"$ROOT_DIR/build" \
	"$ROOT_DIR/build-release" \
	"$ROOT_DIR/build-debug" \
	"$ROOT_DIR/buildLots" \
	"$ROOT_DIR/.cmake" \
	"$ROOT_DIR/.cache"

rm -rf \
	"$ROOT_DIR/yl26/CMakeFiles" \
	"$ROOT_DIR/yl26/CMakeCache.txt" \
	"$ROOT_DIR/yl26/Makefile" \
	"$ROOT_DIR/yl26/cmake_install.cmake" \
	"$ROOT_DIR/yl26/compile_commands.json"

rm -f \
	"$ROOT_DIR"/output_result_*.jpg \
	"$ROOT_DIR/YOLOv26_OpenVINO" \
	"$ROOT_DIR/CMakeCache.txt" \
	"$ROOT_DIR/cmake_install.cmake" \
	"$ROOT_DIR/compile_commands.json" \
	"$ROOT_DIR/Makefile" \
	"$ROOT_DIR/build.ninja" \
	"$ROOT_DIR/.ninja_deps" \
	"$ROOT_DIR/.ninja_log"

echo "[hardclean.sh] Hard clean complete."