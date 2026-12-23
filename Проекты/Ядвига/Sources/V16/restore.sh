#!/usr/bin/env bash
# Reproduce the ten accepted V16 files, leaving custom renders alone.
set -euo pipefail
src=$(dirname "$(realpath "$0")")
cd "$src"
if [[ ${1:-} == --from-render ]];then
  shift
  r="$src/rendered/Resolve"
  work=""
else
  work=$(mktemp -d "$src/.restore.XXXXXXXX")
  trap 'rm -rf -- "$work"' EXIT
  mkdir "$work/V16"
  cp -a "$src"/*.{sh,cpp,hpp,dat,py,txt,png,webp} "$src/irina" "$work/V16/"
  bash "$work/V16/render.sh" --layers
  r="$work/V16/rendered/Resolve"
fi
out=$(realpath -m "${1:-$src/rendered/approved}")
mkdir -p "$out"
bash "$src/assemble.sh" "" "" "$out"
cp "$r"/{A1_V16_Irina.wav,A2_V16_Music.wav,A3_V16_Effects.wav,ME_V16_Music_FX.wav,V1_V16_Lab.mp4} "$out/"
for name in V2_V16_Action.mov V3_V16_Yadviga.mov V4_V16_Light.mov;do
  ffmpeg -nostdin -v error -xerror -y -i "$r/$name" -map 0:v:0 -c copy -timecode 00:00:00:00 -video_track_timescale 12288 -movflags +faststart "$out/$name"
done
cd "$out"
sha256sum -c "$src/Approved.sha256"
echo "V16 verified: $out"
