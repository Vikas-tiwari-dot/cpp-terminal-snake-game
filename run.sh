#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="${ROOT_DIR}/build"

if ! command -v cmake >/dev/null 2>&1; then
    echo "Error: CMake is not installed."
    echo "macOS: brew install cmake ncurses"
    echo "Ubuntu/Debian: sudo apt install build-essential cmake libncurses-dev"
    exit 1
fi

CMAKE_ARGS=()
if [[ "$(uname -s)" == "Darwin" ]] && command -v brew >/dev/null 2>&1; then
    NCURSES_PREFIX="$(brew --prefix ncurses 2>/dev/null || true)"
    if [[ -n "${NCURSES_PREFIX}" ]]; then
        CMAKE_ARGS+=("-DCMAKE_PREFIX_PATH=${NCURSES_PREFIX}")
    fi
fi

echo "==> Configuring Console Snake..."
cmake -S "${ROOT_DIR}" -B "${BUILD_DIR}" "${CMAKE_ARGS[@]}"

echo "==> Building..."
cmake --build "${BUILD_DIR}" --parallel

echo "==> Starting Snake..."
cd "${ROOT_DIR}"
exec "${BUILD_DIR}/snake"
