#!/usr/bin/env bash
set -euo pipefail
src=$1
root=$(dirname "$(dirname "$src")")
edit=$2
out=$3
mkdir -p "$edit" "$out"
ff=(ffmpeg -v error -y -nostdin -xerror)
"${ff[@]}" -i pass.mp4 -i Master.wav -map 0:v -map 1:a -c:v copy -c:a aac \
 -b:a 164k -movflags +faststart "$out/Final_V25_40s.mp4"
"${ff[@]}" -i pass.mp4 -map 0:v -c copy -movflags +faststart "$edit/Final_V25_Clean_40s.mp4"
for stem in A1 A2 A3 ME Kvant Yadviga;do cp "$stem.wav" "$edit/${stem}_Final_V25_40s.wav"; done
"${ff[@]}" -i A1.wav -c:a libmp3lame -q:a 2 "$edit/A1_Final_V25_40s.mp3"
bash "$src/board.sh" "$out/Final_V25_40s.mp4" "$out/Final_V25_10.jpg"
