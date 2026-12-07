#!/bin/bash
set -e
cmake -S . -B build -G Ninja -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
ninja -C build
ctest --test-dir build --output-on-failure
