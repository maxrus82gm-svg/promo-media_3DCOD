#!/usr/bin/env bash
set -euo pipefail
# Run in scratch from build.sh. Only the last 300 frames are new.
mode=render
if [[ $# -gt 0 ]]; then mode=$1; fi
./film 2 "$mode" 2>joints.tsv | ffmpeg -nostdin -hide_banner -loglevel error -y -xerror \
  -f rawvideo -s 1920x1080 -r 24 -pix_fmt rgba -i - \
  -vf scale=out_color_matrix=bt709,format=yuv420p -color_primaries bt709 -color_trc bt709 \
  -colorspace bt709 -an -c:v libx264 -crf 18 -maxrate 4070k -bufsize 4300k -preset medium \
  -threads 1 -filter_threads 2 -video_track_timescale 12288 -movflags +faststart next.mp4
test "$(wc -l < joints.tsv)" -eq 300
