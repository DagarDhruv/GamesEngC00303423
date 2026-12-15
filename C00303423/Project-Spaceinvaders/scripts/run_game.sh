#!/usr/bin/env bash
# Build and launch the playable game (Raylib is downloaded automatically the first time)
set -euo pipefail
cd "$(dirname "$0")/.."
cmake -S . -B build-game -DCMAKE_BUILD_TYPE=Release -DBUILD_GAME=ON
cmake --build build-game --target space_invaders -j
./build-game/space_invaders
