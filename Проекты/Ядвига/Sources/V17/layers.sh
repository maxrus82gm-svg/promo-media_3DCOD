#!/usr/bin/env bash
set -euo pipefail
dest=$(realpath -m "$1")
mkdir -p "$dest"
alpha(){
 ffmpeg -nostdin -v error -y -xerror -f rawvideo -s 1920x1080 -r 24 -pix_fmt rgba -ss "$3" -i "$1.rgba" \
    -an -vf scale=out_color_matrix=bt709,format=yuva444p10le \
    -c:v prores_ks -profile:v 4 -vendor apl0 -alpha_bits 8 -qscale:v 10 -threads 5 -filter_threads 2 \
    -color_primaries bt709 -color_trc bt709 -colorspace bt709 -timecode 00:00:00:00 "$dest/$2.mov"
 test "$(ffprobe -v error -select_streams v:0 -show_entries stream=nb_frames -of csv=p=0 "$dest/$2.mov")" = "$4"
}
alpha break V2_V17_Break 0 96
alpha call V2_V17_Call 0 96
alpha rear V2_V17_Drones 0 180
alpha actors V3_V17_Kvant 0.041667 180
alpha front V4_V17_Light 0 180
alpha lock V5_V17_Connect 0 180
for f in screen city;do
  ffmpeg -nostdin -v error -xerror -y -f rawvideo -s 1920x1080 -r 24 -pix_fmt rgba -i "$f.rgba" -frames:v 1 "$dest/V1_V17_$f.png"
done
