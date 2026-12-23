#!/usr/bin/env bash
# Resolve interchange only on request. The two files in final/ are untouched.
set -euo pipefail
s=$1
out=$2
edit="$out/Editing/V26"
mkdir -p "$edit"
cp Voice.wav "$edit/A1_V26_Before.wav"
cp ME.wav "$edit/ME_V26_Before.wav"
cp end/{A1,A2,A3,ME,Kvant,Yadviga}.wav "$edit/"
cp end/joints.tsv "$edit/V26_joints.tsv"
for title in 01_До_игры 02_После_игры; do
  master="$out/final/$title.mp4"
  clean="$edit/${title}_V26_Clean.mp4"
  ffmpeg -v error -nostdin -xerror -y -i "$master" -map 0:v -c copy -movflags +faststart "$clean"
  packets(){ ffmpeg -v error -xerror -i "$1" -map 0:v -c copy -f hash -; }
  test "$(packets "$master")" = "$(packets "$clean")"
done
bash "$s/board.sh" "$out/final/01_До_игры.mp4" "$edit/Before_V26_10.jpg"
bash "$s/../V25/board.sh" "$out/final/02_После_игры.mp4" "$edit/After_V26_10.jpg"
