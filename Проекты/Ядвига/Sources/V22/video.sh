#!/usr/bin/env bash
set -euo pipefail
# Run in scratch from build.sh. 432 frames from the V21 cut.
mode=render
if [[ $# -gt 0 ]]; then mode=$1; fi
./film 2 "$mode" 2>joints.tsv | ffmpeg -nostdin -hide_banner -loglevel error -y -xerror \
  -f rawvideo -s 1920x1080 -r 24 -pix_fmt rgba -i - \
  -vf scale=out_color_matrix=bt709,format=yuv420p -color_primaries bt709 -color_trc bt709 \
  -colorspace bt709 -an -c:v libx264 -crf 18 -maxrate 4570k -bufsize 4700k -preset medium \
  -threads 1 -filter_threads 2 -video_track_timescale 12288 -movflags +faststart pass.mp4
test "$(wc -l < joints.tsv)" -eq 432
