#!/bin/bash
set -Eeuo pipefail
export LD_LIBRARY_PATH="/opt/gcc-14/lib64${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"

cmake --preset default
cmake --build --preset gcc-release --config Release --target render-aos --parallel
cmake --build --preset gcc-release --config Release --target render-soa --parallel

#cmake --preset clang-tidy
#cmake --build --preset clang-tidy-release --config Release --target render-aos --parallel
#cmake --build --preset clang-tidy-release --config Release --target render-soa --parallel