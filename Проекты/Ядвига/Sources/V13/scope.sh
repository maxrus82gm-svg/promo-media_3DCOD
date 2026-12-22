#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
d="$(mktemp -d)"
trap 'rm -f -- "$d"/{all.rgb,a.rgb,controls.dat,V12,V13};rmdir "$d"' EXIT
for file in controls.dat poses.webp seam.png;do cmp "$file" "../V12/$file";done
cp controls.dat "$d"/
ffmpeg -loglevel error -i poses.webp -pix_fmt rgb24 -f rawvideo "$d/all.rgb"
ffmpeg -loglevel error -i seam.png -pix_fmt rgb24 -f rawvideo "$d/a.rgb"
export OMP_WAIT_POLICY=PASSIVE
for ver in V12 V13;do
  g++ -O3 -ffast-math -march=native -fopenmp -std=c++17 -I"../$ver" scope.cpp -l:libcairo.so.2 -o "$d/$ver"
done
cd "$d"
./V12 | ./V13 check
