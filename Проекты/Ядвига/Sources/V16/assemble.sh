#!/usr/bin/env bash
# Rebuild the full-resolution V16 master from three files stored in the repo.
set -euo pipefail
src=$(dirname "$(realpath "$0")")
base=$(realpath "${1:-$src/../../Exports/V13/Yadviga_V13_Evil_Irina_26s.mp4}")
patches=$(realpath "${2:-$src/../../Exports/V16}")
out=$(realpath -m "${3:-$src/rendered}")
mkdir -p "$out"
d=$(mktemp -d)
trap 'rm -rf -- "$d"' EXIT
cd "$d"
ff=(ffmpeg -nostdin -v error -y -xerror)
ln -s "$patches/Yadviga_V16_Sword_48f.mp4" sword.mp4
ln -s "$patches/Yadviga_V16_Orb_52f.mp4" orb.mp4
frames(){ ffprobe -v error -select_streams v:0 -show_entries stream=nb_frames -of csv=p=0 "$1"; }
header(){ ffprobe -v error -of default -select_streams v:0 -show_data -show_entries stream=extradata "$1"; }
for patch in sword.mp4 orb.mp4;do diff <(header "$base") <(header "$patch");done
test "$(frames sword.mp4)" = 48
test "$(frames orb.mp4)" = 52
"${ff[@]}" -i "$base" -map 0:v:0 -c copy -avoid_negative_ts disabled -f segment -segment_times 12.125,14.125,16.125,18.291666667 -reset_timestamps 1 "v%d.mp4"
for i in 0 1 2 3 4;do frames "v$i.mp4";done | diff - <(printf '291\n48\n48\n52\n185\n')
printf 'file v0.mp4\nduration 12.125\nfile sword.mp4\nduration 2\nfile v2.mp4\nduration 2\nfile orb.mp4\nduration 2.166667\nfile v4.mp4\n' > parts.txt
clean="$out/Yadviga_V16_Evil_Clean_26s.mp4"
mux="$out/Yadviga_V16_Evil_Irina_26s.mp4"
"${ff[@]}" -f concat -auto_convert 0 -i parts.txt -map 0:v:0 -c copy -video_track_timescale 12288 -movflags +faststart "$clean"
"${ff[@]}" -i "$clean" -i "$base" -map 0:v:0 -map 1:a:0 -c copy -movflags +faststart -metadata title="Ядвига V16 · Злая Ядвига · Полная сцена" "$mux"
for f in "$clean" "$mux";do test "$(frames "$f")" = 624;done
