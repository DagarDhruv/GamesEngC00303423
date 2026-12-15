#!/usr/bin/env bash
# Build and run all tests (use after every code change = regression run)
set -euo pipefail
cd "$(dirname "$0")/.."
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DBUILD_GAME=OFF
cmake --build build -j
cd build && ctest --output-on-failure
