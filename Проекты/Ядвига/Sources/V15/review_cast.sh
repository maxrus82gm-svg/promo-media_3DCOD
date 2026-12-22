#!/usr/bin/env bash
set -euo pipefail
dir=$(realpath "${1:?folder containing the V14 and V15 raw shots}")
out=$(realpath -m "${2:?output directory}")
mkdir -p "$out"
cd "$(dirname "$0")"
g++ -std=c++17 -O2 -fopenmp casting_map.cpp -l:libcairo.so.2 -o "$dir/casting_map"
cd "$dir"
export OMP_WAIT_POLICY=PASSIVE GOMP_SPINCOUNT=35
./casting_map --check
./casting_map --compare | ffmpeg -y -nostdin -loglevel error -f rawvideo -pix_fmt bgra -r 24 -s 1920x1080 -i - -vf "
drawtext=font='DejaVu Sans':text='V14      До':x=40:y=27:fontcolor=0xffc887:fontsize=32:enable='lt(n,208)',
drawtext=font='DejaVu Sans':text='V15      Край рукава':x=998:y=27:fontcolor=0x67ffdd:fontsize=32:enable='lt(n,208)',
drawtext=font='DejaVu Sans':text='Изгиб    /    50%':expansion=none:x=w-tw-40:y=30:fontcolor=0xc9d6ec:fontsize=25:enable='lt(n,104)',
drawtext=font='DejaVu Sans':text='Движение кисти    /    50%':expansion=none:x=w-tw-40:y=30:fontcolor=0xc9d6ec:fontsize=25:enable='between(n,104,207)',
drawtext=font='DejaVu Sans':text='V15    /    Персонаж    ·    100%':expansion=none:x=42:y=36:fontcolor=white:fontsize=32:box=1:boxcolor=0x070f1edd:boxborderw=14:enable='between(n,208,259)',
drawtext=font='DejaVu Sans':text='V15    /    Со светом и сферой    ·    100%':expansion=none:x=42:y=36:fontcolor=white:fontsize=32:box=1:boxcolor=0x070f1edd:boxborderw=14:enable='gte(n,260)',
scale=out_color_matrix=bt709,format=yuv420p" -an -c:v libx264 -preset fast -crf 15 -threads 4 -filter_threads 2 -movflags +faststart -color_primaries bt709 -color_trc bt709 -colorspace bt709 "$out/Yadviga_V15_Sleeve_vs_V14_13s.mp4"
