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
  g++ -O3 -ffast-math -march=native -fopenmp -std=c++17 -I"../$ver" grip_compare.cpp -l:libcairo.so.2 -o "$d/$ver"
  (cd "$d"; "./$ver") | ffmpeg -nostdin -v error -y -f rawvideo -pix_fmt rgb24 -s 840x490 -r 12 -i - -c:v ffv1 -threads 2 "$d/$ver.mkv"
done
ffmpeg -y -loglevel error -i "$d/V11.mkv" -i "$d/V12.mkv" -filter_complex "
 [0:v][1:v]hstack,pad=1680:594:0:58:color=0x0a101f,
 drawbox=x=839:y=58:w=2:h=490:color=0x42556c:t=fill,
 drawtext=font='DejaVu Sans\:style=Bold':text='V11':x=28:y=14:fontsize=27:fontcolor=0xb9c6de,
 drawtext=font='DejaVu Sans\:style=Bold':text='V12':x=1588:y=14:fontsize=27:fontcolor=0x67e6d2,
 drawtext=font='DejaVu Sans':text='Плечо   ·   локоть   ·   запястье   ·   хват      /      скорость 50%':x=(w-tw)/2:y=15:fontsize=25:fontcolor=white,
 drawtext=font='DejaVu Sans':text='Ближняя рука':x=w/2-tw-34:y=560:fontsize=21:fontcolor=0x63ffe4,
 drawtext=font='DejaVu Sans':text='Дальняя рука':x=w/2+34:y=560:fontsize=21:fontcolor=0xffd657,
 fps=24,format=yuv420p[v]" -map '[v]' -an -c:v libx264 -threads 3 -preset veryfast -crf 14 -movflags +faststart rendered/Yadviga_V12_Grip_vs_V11_4s.mp4
