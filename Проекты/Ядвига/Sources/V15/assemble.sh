#!/usr/bin/env bash
# V13 and V14 share the 572 packets outside the throw and all AAC.
# Use the last full master stored in Git for a direct, single-step restore.
set -euo pipefail
src=$(dirname "$(realpath "$0")")
base=$(realpath "${1:-$src/../../Exports/V13/Yadviga_V13_Evil_Irina_26s.mp4}")
patch=$(realpath "${2:-$src/../../Exports/V15/Yadviga_V15_Orb_52f.mp4}")
out=$(realpath -m "${3:-$src/rendered}")
if [[ $# == 5 ]]; then
 actor=$(realpath "$4")
 actorpatch=$(realpath "$5")
elif [[ $# -gt 3 ]];then echo 'Expected either zero to three arguments or both MOV paths as well.' >&2;exit 2;fi
mkdir -p "$out"
d=$(mktemp -d)
trap 'rm -rf -- "$d"' EXIT
cd "$d"
ff=(ffmpeg -nostdin -v error -y -xerror)
ln -s "$patch" patch.mp4
if [[ $# == 5 ]];then ln -s "$actorpatch" patch.mov;fi
frames(){ ffprobe -v error -select_streams v:0 -show_entries stream=nb_frames -of csv=p=0 "$1"; }
header(){ ffprobe -v error -of default -select_streams v:0 -show_data -show_entries stream=extradata "$1"; }
diff <(header "$base") <(header patch.mp4)
part(){
 local ext=$1 input=$2
 test "$(frames "patch.$ext")" = 52
 "${ff[@]}" -i "$input" -map 0:v:0 -c copy -avoid_negative_ts disabled -f segment -segment_times 16.125,18.291666667 -reset_timestamps 1 "clip%d.$ext"
 for i in 0 1 2;do ffprobe -v error -select_streams v:0 -show_entries stream=nb_frames -of csv=p=0 "clip$i.$ext";done | diff - <(printf '387\n52\n185\n')
 printf 'file clip0.%s\nduration 16.125\nfile patch.%s\nduration 2.166667\nfile clip2.%s\n' "$ext" "$ext" "$ext" > parts.txt
}
part mp4 "$base"
clean="$out/Yadviga_V15_Evil_Clean_26s.mp4"
mux="$out/Yadviga_V15_Evil_Irina_26s.mp4"
"${ff[@]}" -f concat -auto_convert 0 -i parts.txt -map 0:v:0 -c copy -video_track_timescale 12288 -movflags +faststart "$clean"
"${ff[@]}" -i "$clean" -i "$base" -map 0:v:0 -map 1:a:0 -c copy -movflags +faststart -metadata title="Ядвига V15 · Злая Ядвига · Полная сцена" "$mux"
for f in "$clean" "$mux";do test "$(frames "$f")" = 624;done
if [[ $# != 5 ]];then exit 0;fi
part mov "$actor"
"${ff[@]}" -f concat -auto_convert 0 -i parts.txt -map 0:v:0 -c copy -timecode 00:00:00:00 -video_track_timescale 12288 -movflags +faststart "$out/V3_V15_Yadviga.mov"
test "$(frames "$out/V3_V15_Yadviga.mov")" = 624
