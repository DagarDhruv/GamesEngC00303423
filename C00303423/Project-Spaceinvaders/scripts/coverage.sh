#!/usr/bin/env bash
# Statement + branch coverage report for the game logic (needs: cmake, g++, gcovr)
#   pip install gcovr      (or: sudo apt install gcovr)
set -euo pipefail
cd "$(dirname "$0")/.."
rm -rf build-cov
cmake -S . -B build-cov -DCMAKE_BUILD_TYPE=Debug -DENABLE_COVERAGE=ON -DBUILD_GAME=OFF
cmake --build build-cov -j
(cd build-cov && ctest --output-on-failure)
mkdir -p coverage
gcovr -r . build-cov --filter 'src/' --exclude-throw-branches \
      --txt --txt-metric branch \
      --html-details coverage/index.html
echo
echo "--- statement (line) coverage ---"
gcovr -r . build-cov --filter 'src/' --print-summary | tail -4
echo "HTML report: coverage/index.html"
