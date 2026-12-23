#!/usr/bin/env bash
# Called from the staging directory, after prepare.py
set -euo pipefail
s=$1
out=$2
cd end
cxx=(g++ -std=c++17 -O3 -ffast-math -march=native -fopenmp)
"${cxx[@]}" -I "$s/../V04" -I "$s" -c good.cpp -o good.o
"${cxx[@]}" -I "$s/../V16" -c "$s/../V25/red.cpp" -o red.o
"${cxx[@]}" film.cpp red.o good.o -o film -l:libcairo.so.2
python3 "$s/../V25/mix.py" "$(realpath "$s/../V25")"
./film 2 render 2>joints.tsv | ffmpeg -xerror -nostdin -v error -y \
  -f rawvideo -pix_fmt rgba -s 1920x1080 -r 24 -i - -i Master.wav \
  -map 0:v -map 1:a -vf scale=out_color_matrix=bt709,format=yuv420p \
  -color_primaries bt709 -color_trc bt709 -colorspace bt709 -c:v libx264 \
  -crf 17 -maxrate 5800k -bufsize 8600k -preset medium -threads 4 -filter_threads 2 \
  -video_track_timescale 12288 -c:a aac -b:a 164k -movflags +faststart \
  -metadata title="Ядвига и Квант • После игры • V26" "$out/02_После_игры.mp4"
test "$(wc -l < joints.tsv)" -eq 960
