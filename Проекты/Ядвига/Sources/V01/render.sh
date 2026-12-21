#!/usr/bin/env bash
set -eo pipefail
cd "$(dirname "$0")"
ffmpeg -loglevel error -y -i Yadviga_Good_Reference.png -f rawvideo -pix_fmt rgb24 char.rgb
node sound.js
bash build.sh
./shot | ffmpeg -loglevel error -y -f rawvideo -s 1920x1080 -r 24 -pix_fmt bgra -i - -f s16le -ar 48000 -ac 2 -i chime.pcm -c:v libx264 -crf 15 -preset veryfast -threads 6 -vf 'scale=out_color_matrix=bt709,format=yuv420p' -colorspace bt709 -color_primaries bt709 -color_trc bt709 -c:a aac -b:a 192k -movflags faststart -t 7 Yadviga_07s.mp4
