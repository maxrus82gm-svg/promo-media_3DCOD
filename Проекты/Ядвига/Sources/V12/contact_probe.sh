#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
d=$(mktemp -d)
trap 'rm -f -- "$d/probe";rmdir "$d"' EXIT
g++ -O2 -std=c++17 -fopenmp contact_probe.cpp -l:libcairo.so.2 -o "$d/probe"
ffmpeg -v error -nostdin -xerror -threads 3 -i "${1:-rendered/Resolve/V3_V12_Yadviga.mov}" -map 0:v:0 -vf alphaextract -pix_fmt gray -f rawvideo - | "$d/probe"
