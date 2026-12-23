#!/usr/bin/env bash
set -euo pipefail
src=$1
root=$(dirname "$(dirname "$src")")
edit=$2
out=$3
mkdir -p "$edit" "$out"
ff=(ffmpeg -v error -y -nostdin -xerror)
# The intro already has the original connection and movement. Copy it.
"${ff[@]}" -i "$root/Editing/V19/Kvant_V19_Intro_7s5.mp4" -map 0:v -c copy intro.mp4
printf 'file intro.mp4\nfile next.mp4\n' > sequence.txt
"${ff[@]}" -f concat -safe 1 -auto_convert 0 -i sequence.txt -i Master.wav -map 0:v:0 -map 1:a:0 \
 -c:v copy -c:a aac -b:a 224k -movflags +faststart "$out/Kvant_V20_20s.mp4"
"${ff[@]}" -i "$out/Kvant_V20_20s.mp4" -map 0:v -c copy -movflags +faststart "$edit/Kvant_V20_Clean_20s.mp4"
for stem in A1 A2 A3 ME;do cp "$stem.wav" "$edit/${stem}_Kvant_V20_20s.wav"; done
"${ff[@]}" -i A1.wav -c:a libmp3lame -q:a 2 "$edit/A1_Kvant_V20_20s.mp3"
bash "$src/board.sh" "$out/Kvant_V20_20s.mp4" "$out/Kvant_V20_10.jpg"
# The approved prelude and the looping PCM remain in V18.
sed -e '1,/<script>/s/V19/V20/g' \
    -e '1,/<script>/s|src="Kvant_V20_Intro_7s5.mp4"|src="../../Exports/V20/Kvant_V20_20s.mp4"|g' \
    -e '1,/<script>/s/папки V18 и V20 лежат рядом в Editing/сохранены папки Editing\/V18 и Exports\/V20/' \
    "$root/Editing/V19/Show_V19.html" > "$edit/Show_V20.html"
