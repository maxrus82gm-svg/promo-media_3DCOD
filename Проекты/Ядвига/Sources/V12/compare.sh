#!/usr/bin/env bash
# Requires both version directories. Diagnostic clip only, never part of the scene.
set -euo pipefail
cd "$(dirname "$0")"
d="$(mktemp -d)"
trap 'rm -f -- "$d"/{all.rgb,a.rgb,controls.dat,V11,V12,V11.mkv,V12.mkv};rmdir "$d"' EXIT
mkdir -p rendered
cmp controls.dat ../V11/controls.dat
cmp poses.webp ../V11/poses.webp
cmp seam.png ../V11/seam.png
cp controls.dat "$d"/
ffmpeg -loglevel error -i poses.webp -pix_fmt rgb24 -f rawvideo "$d/all.rgb"
ffmpeg -loglevel error -i seam.png -pix_fmt rgb24 -f rawvideo "$d/a.rgb"
export OMP_WAIT_POLICY=PASSIVE
for ver in V11 V12;do
  g++ -O3 -ffast-math -march=native -fopenmp -std=c++17 -I"../$ver" compare.cpp -l:libcairo.so.2 -o "$d/$ver"
  (cd "$d"; "./$ver") | ffmpeg -nostdin -v error -y -f rawvideo -pix_fmt rgb24 -s 768x640 -r 24 -i - -c:v ffv1 -threads 2 "$d/$ver.mkv"
done
ffmpeg -y -loglevel error -i "$d/V11.mkv" -i "$d/V12.mkv" -filter_complex "
 [0:v][1:v]hstack,pad=1536:720:0:80:color=0x0a101f,
 drawbox=x=767:y=80:w=2:h=640:color=0x42556c:t=fill,
 drawtext=font='DejaVu Sans\:style=Bold':text='V11':x=31:y=24:fontsize=30:fontcolor=0xc0c6d5,
 drawtext=font='DejaVu Sans\:style=Bold':text='V12':x=1416:y=24:fontsize=30:fontcolor=0x67e6d2,
 drawtext=font='DejaVu Sans':text='Касание панели':x=(w-tw)/2:y=26:fontsize=26:fontcolor=white:enable='lt(n,72)',
 drawtext=font='DejaVu Sans':text='Взмах  ·  плечи, локти и запястья':x=(w-tw)/2:y=26:fontsize=26:fontcolor=white:enable='between(n,72,119)',
 drawtext=font='DejaVu Sans':text='Хват и края манжет':x=(w-tw)/2:y=26:fontsize=26:fontcolor=white:enable='between(n,120,167)',
 drawtext=font='DejaVu Sans':text='Поворот головы  ·  шея и воротник':x=(w-tw)/2:y=26:fontsize=26:fontcolor=white:enable='gte(n,168)',format=yuv420p[v]" \
 -map '[v]' -an -c:v libx264 -threads 3 -preset veryfast -crf 16 -movflags +faststart rendered/Yadviga_V12_vs_V11_10s.mp4
