#!/usr/bin/env bash
# Regenerate the two shots only. V15 and V16 must be side by side in Sources.
set -euo pipefail
actor=$(realpath "${1:?V3_V15_Yadviga.mov}")
action=$(realpath "${2:?V2_V13_Action.mov}")
light=$(realpath "${3:?V4_V13_Light.mov}")
src=$(dirname "$(realpath "$0")")
out=$(realpath -m "${4:-$src/rendered/retake}")
base=""
if [[ -n ${5:-} ]];then base=$(realpath "$5");fi
old=$(realpath "${6:-$src/../V15}")
mkdir -p "$out"
d=$(mktemp -d)
trap 'rm -rf -- "$d"' EXIT
if [[ -z "$base" ]];then
 bash "$old/assemble.sh" "$src/../../Exports/V13/Yadviga_V13_Evil_Irina_26s.mp4" "$src/../../Exports/V15/Yadviga_V15_Orb_52f.mp4" "$d/previous"
 base="$d/previous/Yadviga_V15_Evil_Irina_26s.mp4"
fi
cd "$d"
export OMP_WAIT_POLICY=PASSIVE GOMP_SPINCOUNT=35
cp "$src/controls.dat" .
ffmpeg -nostdin -loglevel error -xerror -i "$src/poses.webp" -pix_fmt rgb24 -f rawvideo all.rgb
ffmpeg -nostdin -loglevel error -xerror -i "$src/seam.png" -pix_fmt rgb24 -f rawvideo a.rgb
for inc in "$old" "$src"; do
 g++ -I"$inc" -std=c++17 -fopenmp -O3 -ffast-math -march=native "$src/retake.cpp" -l:libcairo.so.2 -o shot
 if [[ "$inc" == "$old" ]];then ./shot old; ./shot v15; else ./shot new; ./shot orb; fi
done
cmp old.tsv new.tsv
cmp v15.tsv orb.tsv
g++ -O3 -std=c++17 "$src/occlusion.cpp" -o check
./check
bash "$src/splice.sh" "$base" "$actor" "$action" "$light" "$d" "$out" "$out/exports"
bash "$src/compare.sh" "$d" "$out"
bash "$src/preview.sh" "$out" "$out/exports"
bash "$src/verify.sh" "$base" "$actor" "$action" "$light" "$out"
bash "$src/contact_probe.sh" "$out/V3_V16_Yadviga.mov"
bash "$src/eye_probe.sh" "$out/V3_V16_Yadviga.mov"
