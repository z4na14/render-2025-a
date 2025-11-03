#! /bin/bash
set -Eeuo pipefail
export LD_LIBRARY_PATH="/opt/gcc-14/lib64${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"

cmake --build --preset gcc-release --target utcommon --parallel
echo "********* CORRIENDO TESTS DE UTCOMMON *********"
./out/build/default/utcommon/Release/utcommon | tail -n 2

cmake --build --preset gcc-release --target utaos --parallel
echo "********* CORRIENDO TESTS DE UTAOS *********"
./out/build/default/utaos/Release/utaos | tail -n 2

cmake --build --preset gcc-release --target utsoa --parallel
echo "********* CORRIENDO TESTS DE UTSOA *********"
./out/build/default/utsoa/Release/utsoa | tail -n 2
