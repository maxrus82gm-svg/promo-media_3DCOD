#!/usr/bin/env bash
set -euo pipefail
src=$1
root=$(dirname "$(dirname "$src")")
edit=$2
out=$3
mkdir -p "$edit" "$out"
ff=(ffmpeg -v error -y -nostdin -xerror)
"${ff[@]}" -i pass.mp4 -i Master.wav -map 0:v -map 1:a -c:v copy -c:a aac \
 -b:a 224k -movflags +faststart "$out/Kvant_V21_18s.mp4"
"${ff[@]}" -i pass.mp4 -map 0:v -c copy -movflags +faststart "$edit/Kvant_V21_Clean_18s.mp4"
for stem in A1 A2 A3 ME;do cp "$stem.wav" "$edit/${stem}_Kvant_V21_18s.wav"; done
"${ff[@]}" -i A1.wav -c:a libmp3lame -q:a 2 "$edit/A1_Kvant_V21_18s.mp3"
bash "$src/board.sh" "$out/Kvant_V21_18s.mp4" "$out/Kvant_V21_10.jpg"
python3 "$src/show.py" "$root" "$edit"
