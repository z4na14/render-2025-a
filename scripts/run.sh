#!/bin/bash
set -Eeuo pipefail
export LD_LIBRARY_PATH="/opt/gcc-14/lib64${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"

perf stat out/build/default/aos/Release/render-aos utcommon/input-files/configs/config1.txt utcommon/input-files/scenes/scene1.txt uwu2.ppm