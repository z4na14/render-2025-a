#!/bin/bash
set -Eeuo pipefail
export LD_LIBRARY_PATH="/opt/gcc-14/lib64${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"

perf stat out/build/default/aos/Release/render-aos utcommon/input-files/configs/config1.txt utcommon/input-files/scenes/scene1.txt render-1-aos.ppm
perf stat out/build/default/aos/Release/render-aos utcommon/input-files/configs/config2.txt utcommon/input-files/scenes/scene2.txt render-2-aos.ppm
perf stat out/build/default/aos/Release/render-aos utcommon/input-files/configs/config3.txt utcommon/input-files/scenes/scene3.txt render-3-aos.ppm
perf stat out/build/default/aos/Release/render-aos utcommon/input-files/configs/config4.txt utcommon/input-files/scenes/scene4.txt render-4-aos.ppm

perf stat out/build/default/soa/Release/render-soa utcommon/input-files/configs/config1.txt utcommon/input-files/scenes/scene1.txt render-1-soa.ppm
perf stat out/build/default/soa/Release/render-soa utcommon/input-files/configs/config2.txt utcommon/input-files/scenes/scene2.txt render-2-soa.ppm
perf stat out/build/default/soa/Release/render-soa utcommon/input-files/configs/config3.txt utcommon/input-files/scenes/scene3.txt render-3-soa.ppm
perf stat out/build/default/soa/Release/render-soa utcommon/input-files/configs/config4.txt utcommon/input-files/scenes/scene4.txt render-4-soa.ppm

