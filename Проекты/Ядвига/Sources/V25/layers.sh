#!/usr/bin/env bash
# Lossless straight-alpha output for the 960 new frames. Avoid raw multilayer scratch files.
set -euo pipefail
out=$1
mkdir -p "$out"
names=(town air story magic orbit kvant lighting)
tracks=(V1_City V2_Wind V3_Yadviga V4_Sphere V5_Props V6_Kvant V7_Light)
ff=(ffmpeg -loglevel error -xerror -nostdin -y)
raw=(-f rawvideo -pix_fmt rgba -s 1920x1080 -framerate 24)
pids=()
cleanup(){
 for id in "${pids[@]}";do kill "$id" 2>/dev/null || true;done
}
trap cleanup EXIT
for i in "${!names[@]}";do
  fifo="${names[i]}.rgba"
  mkfifo "$fifo"
  "${ff[@]}" "${raw[@]}" -i "$fifo" -an -filter_threads 1 -threads 1 \
    -c:v qtrle -pix_fmt argb -timecode 00:00:00:00 "$out/${tracks[i]}_V25_40s.mov" &
  pids+=("$!")
done
bash "$2/video.sh" layers
for i in "${!pids[@]}"; do
  wait "${pids[i]}"
  test "$(ffprobe -v error -select_streams v:0 -show_entries stream=nb_frames -of csv=p=0 "$out/${tracks[i]}_V25_40s.mov")" = 960
  unset 'pids[i]'
done
trap - EXIT
