#!/usr/bin/env bash
# Rebuild V16 from its own approved streams. Optional old-style base is still accepted.
set -euo pipefail
src=$(dirname "$(realpath "$0")")
base=""
if [[ -n "${1:-}" ]];then base=$(realpath "$1");fi
patches=$(realpath "${2:-$src/Base}")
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
test "$(frames sword.mp4)" = 48
test "$(frames orb.mp4)" = 52
if [[ -z "$base" ]];then
  for part in base0-0 base0-1 base0-2 v2 base4-0 base4-1;do ln -s "$src/Base/$part.mp4" "$part.mp4";done
  base="$src/Base/sound.m4a"
  for part in base0-0 base0-1 base0-2 sword v2 orb base4-0 base4-1;do
    diff <(header base0-0.mp4) <(header "$part.mp4")
    frames "$part.mp4"
  done | diff - <(printf '119\n73\n99\n48\n48\n52\n90\n95\n')
  cat >parts.txt <<'LIST'
file base0-0.mp4
duration 4.958333
file base0-1.mp4
duration 3.041667
file base0-2.mp4
duration 4.125
file sword.mp4
duration 2
file v2.mp4
duration 2
file orb.mp4
duration 2.166667
file base4-0.mp4
duration 3.75
file base4-1.mp4
LIST
else
  for patch in sword.mp4 orb.mp4;do diff <(header "$base") <(header "$patch");done
  "${ff[@]}" -i "$base" -map 0:v:0 -c copy -avoid_negative_ts disabled -f segment -segment_times 12.125,14.125,16.125,18.291666667 -reset_timestamps 1 "v%d.mp4"
  for i in 0 1 2 3 4;do frames "v$i.mp4";done | diff - <(printf '291\n48\n48\n52\n185\n')
  printf 'file v0.mp4\nduration 12.125\nfile sword.mp4\nduration 2\nfile v2.mp4\nduration 2\nfile orb.mp4\nduration 2.166667\nfile v4.mp4\n' > parts.txt
fi
clean="$out/Yadviga_V16_Evil_Clean_26s.mp4"
mux="$out/Yadviga_V16_Evil_Irina_26s.mp4"
"${ff[@]}" -f concat -auto_convert 0 -i parts.txt -map 0:v:0 -c copy -video_track_timescale 12288 -movflags +faststart "$clean"
"${ff[@]}" -i "$clean" -i "$base" -map 0:v:0 -map 1:a:0 -c copy -movflags +faststart -metadata title="Ядвига V16 · Злая Ядвига · Полная сцена" "$mux"
for f in "$clean" "$mux";do test "$(frames "$f")" = 624;done
