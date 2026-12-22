#!/bin/sh
# Builds OFS-SE on Linux into bin/. On Debian and Ubuntu it needs:
#   sudo apt install build-essential cmake git pkg-config libmpv-dev libglvnd-dev \
#     libx11-dev libxext-dev libxrandr-dev libxcursor-dev libxi-dev libxss-dev libxfixes-dev
set -e
cd "$(dirname "$0")"
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_POLICY_VERSION_MINIMUM=3.5
cmake --build build --target OFS-SE -j "$(nproc)"
echo "Built bin/OFS-SE"
