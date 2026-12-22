#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
d=$(mktemp -d)
trap 'rm -f -- "$d/probe";rmdir "$d"' EXIT
g++ -O2 -std=c++17 -fopenmp eye_probe.cpp -l:libcairo.so.2 -o "$d/probe"
ffmpeg -loglevel error -nostdin -xerror -ss 4.958333 -i "${1:-rendered/Resolve/V3_V15_Yadviga.mov}" -map 0:v:0 -frames:v 73 -vf 'crop=770:460:930:160,format=rgba' -pix_fmt rgba -f rawvideo - | "$d/probe"
