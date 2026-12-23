#!/usr/bin/env bash
# Re-score the approved picture. Never recompress the video stream.
set -euo pipefail
src=$(dirname "$(realpath "$0")")
root=$(realpath "$src/../..")
out=$(realpath -m "${1:-$src/rendered}")
from="${2:-$root/Exports/V18/Kvant_V18_19s5.mp4}"
if [[ ! -f "$from" && $# -lt 2 ]];then from="$root/Exports/V17/Kvant_V17_19s5.mp4";fi
from=$(realpath "$from")
mkdir -p "$out/Exports" "$out/Editing"
t=$(mktemp -d "$out/tmp.XXXXXXXX")
trap 'rm -rf -- "$t"' EXIT
cd "$t"
export PYTHONDONTWRITEBYTECODE=1
python3 "$src/mix.py" "$t"
ff=(ffmpeg -v error -nostdin -y -xerror)
"${ff[@]}" -i "$from" -map 0:v -c:v copy -avoid_negative_ts disabled -f segment -segment_times 4,8,12 -reset_timestamps 1 part%d.mp4
mux(){
  "${ff[@]}" -i "$1" -ss "$2" -t "$3" -i Master.wav -map 0:v -map 1:a -c:v copy -c:a aac -b:a 224k -movflags +faststart "$4"
}
mux "$from" 0 19.5 Kvant_V18_19s5.mp4
mux part0.mp4 0 4 Yadviga_V18_Break_4s.mp4
mux part2.mp4 8 4 Kvant_V18_Call_4s.mp4
mux part3.mp4 12 7.5 Kvant_V18_Intro_7s5.mp4
"${ff[@]}" -i part3.mp4 -c:v copy -an -movflags +faststart Kvant_V18_Clean_7s5.mp4
"${ff[@]}" -i A1_Voice_V18_7s5.wav -codec:a libmp3lame -q:a 2 A1_Voice_V18_7s5.mp3
"${ff[@]}" -i A3_Call_V18_4s.wav -codec:a libmp3lame -q:a 2 A3_Call_V18_4s.mp3
for f in *_V18_*.mp4 *_V18_*.mp3;do "${ff[@]}" -i "$f" -f null -;done
python3 "$src/player.py" "$t"
python3 "$src/check.py" "$from"
mv Kvant_V18_19s5.mp4 "$out/Exports/"
mv *_V18_*.mp4 *_V18_*.mp3 *_V18_*.wav Show_V18.html "$out/Editing/"
echo "OK $out"
