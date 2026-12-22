#!/usr/bin/env bash
# Build from two 52-frame raw outputs by casting_shot. Reuse all old packets
# outside the closed GOP, including AAC priming and the original timebase.
set -euo pipefail
base=$(realpath "${1:?V13 master MP4}")
actor=$(realpath "${2:?V13 V3 MOV}")
dir=$(realpath "${3:?input directory}")
out=$(realpath -m "${4:?output directory}")
mkdir -p "$out"
d=$(mktemp -d)
trap 'rm -rf -- "$d"' EXIT
src=$(dirname "$(realpath "$0")")
cd "$d"
for f in v14.pic v14.actor; do test "$(stat -c %s "$dir/$f")" = 431308800; done
ff=(ffmpeg -nostdin -v error -y -xerror)
raw=(-f rawvideo -s 1920x1080 -r 24 -pix_fmt bgra)
color=(-color_primaries bt709 -color_trc bt709 -colorspace bt709)
"${ff[@]}" "${raw[@]}" -i "$dir/v14.pic" -an "${color[@]}" -vf scale=out_color_matrix=bt709,format=yuv420p -c:v libx264 -preset veryfast -crf 15 -threads 3 -filter_threads 1 -video_track_timescale 12288 patch.mp4
"${ff[@]}" "${raw[@]}" -i "$dir/v14.actor" -an "${color[@]}" -vf scale=out_color_matrix=bt709,format=yuva444p10le -c:v prores_ks -profile:v 4 -vendor apl0 -alpha_bits 8 -qscale:v 11 -threads 2 -filter_threads 1 patch.mov
bash "$src/assemble.sh" "$base" "$d/patch.mp4" "$out" "$actor" "$d/patch.mov"
