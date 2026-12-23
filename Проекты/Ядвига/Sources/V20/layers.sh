#!/usr/bin/env bash
# Lossless straight-alpha output for the 300 new frames. Avoid raw multilayer scratch files.
set -euo pipefail
out=$1
mkdir -p "$out"
names=(sky hunters actor front runner signal)
tracks=(V2_CityFX V3_Pursuit V4_Kvant V5_Light V6_Scout V7_Signal)
ff=(ffmpeg -loglevel error -xerror -nostdin -y)
raw=(-f rawvideo -pix_fmt rgba -s 1920x1080 -framerate 24)
"${ff[@]}" "${raw[@]}" -i city.rgba -frames:v 1 "$out/V1_City_V20.png"
pids=()
cleanup(){
 for id in "${pids[@]}";do kill "$id" 2>/dev/null || true;done
}
trap cleanup EXIT
for i in "${!names[@]}";do
  fifo="${names[i]}.rgba"
  mkfifo "$fifo"
  "${ff[@]}" "${raw[@]}" -i "$fifo" -an -filter_threads 1 -threads 1 \
    -c:v qtrle -pix_fmt argb -timecode 00:00:07:12 "$out/${tracks[i]}_V20_12s5.mov" &
  pids+=("$!")
done
bash "$2/video.sh" layers
for i in "${!pids[@]}"; do
  wait "${pids[i]}"
  test "$(ffprobe -v error -select_streams v:0 -show_entries stream=nb_frames -of csv=p=0 "$out/${tracks[i]}_V20_12s5.mov")" = 300
  unset 'pids[i]'
done
trap - EXIT
