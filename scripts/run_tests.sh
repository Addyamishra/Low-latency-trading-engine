#!/usr/bin/env bash

set -euo pipefail

BUILD_DIR="build"

mkdir -p "${BUILD_DIR}"

cd "${BUILD_DIR}"

cmake ..
cmake --build . --parallel 2

./orderbook_test

echo "All smoke checks passed."