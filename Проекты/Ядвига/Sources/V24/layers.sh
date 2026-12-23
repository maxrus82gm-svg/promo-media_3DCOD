#!/usr/bin/env bash
# Lossless straight-alpha output for the 528 new frames. Avoid raw multilayer scratch files.
set -euo pipefail
out=$1
mkdir -p "$out"
names=(sky shots shield beam actor props light labels)
tracks=(V2_CityFX V3_Bolts V4_Shield V5_Emitter V6_Kvant V7_Projection V8_Light V9_Labels)
ff=(ffmpeg -loglevel error -xerror -nostdin -y)
raw=(-f rawvideo -pix_fmt rgba -s 1920x1080 -framerate 24)
"${ff[@]}" "${raw[@]}" -i city.rgba -frames:v 1 "$out/V1_City_V24.png"
pids=()
cleanup(){
 for id in "${pids[@]}";do kill "$id" 2>/dev/null || true;done
}
trap cleanup EXIT
for i in "${!names[@]}";do
  fifo="${names[i]}.rgba"
  mkfifo "$fifo"
  "${ff[@]}" "${raw[@]}" -i "$fifo" -an -filter_threads 1 -threads 1 \
    -c:v qtrle -pix_fmt argb -timecode 00:00:00:00 "$out/${tracks[i]}_V24_22s.mov" &
  pids+=("$!")
done
bash "$2/video.sh" layers
for i in "${!pids[@]}"; do
  wait "${pids[i]}"
  test "$(ffprobe -v error -select_streams v:0 -show_entries stream=nb_frames -of csv=p=0 "$out/${tracks[i]}_V24_22s.mov")" = 528
  unset 'pids[i]'
done
trap - EXIT
