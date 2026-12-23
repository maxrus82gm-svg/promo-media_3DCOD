#!/usr/bin/env bash
# One continuous video stream and sample clock even across cut points.
set -euo pipefail
s=$1
out=$2
root=$(realpath "$s/../..")
ff=(ffmpeg -v error -xerror -nostdin -y -threads 2 -filter_threads 2)
{
  {
    (cd intro; export FONTCONFIG_FILE="$PWD/local-fonts.conf"; ./intro 0 480 0)
    (cd evil; ./evil --render | ./damage)
    dd if=/dev/zero bs=8294400 count=96 status=none
  } | "${ff[@]}" -f rawvideo -pix_fmt bgra -s 1920x1080 -r 24 -i - \
    -vf scale=out_color_matrix=bt709,format=yuv420p -threads 2 -f rawvideo -
  for f in Editing/V18/Kvant_V18_Call_4s.mp4 Exports/V20/Kvant_V20_20s.mp4 \
           Exports/V21/Kvant_V21_18s.mp4 Exports/V24/Kvant_V24_22s.mp4; do
    "${ff[@]}" -i "$root/$f" -an -pix_fmt yuv420p -threads 2 -f rawvideo -
  done
} | "${ff[@]}" -f rawvideo -pix_fmt yuv420p -r 24 -s 1920x1080 -i - -i Sound.wav \
  -map 0:v -map 1:a -c:v libx264 -crf 17 -maxrate 5800k -bufsize 8600k \
  -preset medium -threads 4 -color_primaries bt709 -color_trc bt709 -colorspace bt709 \
  -video_track_timescale 12288 -force_key_frames 20,46,50,54,74,92 \
  -c:a aac -b:a 192k -movflags +faststart \
  -metadata title="Ядвига и Квант • До игры • V26" "$out/01_До_игры.mp4"
