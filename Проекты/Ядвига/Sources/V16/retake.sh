#!/usr/bin/env bash
# Regenerate the sword and sphere shots. No archive or other version is needed.
set -euo pipefail
src=$(dirname "$(realpath "$0")")
actor=""; action=""; light=""; base=""
if (( $# != 0 ));then
 actor=$(realpath "${1:?actor layer}")
 action=$(realpath "${2:?action layer}")
 light=$(realpath "${3:?light layer}")
 if [[ -n ${5:-} ]];then base=$(realpath "$5");fi
fi
out=$(realpath -m "${4:-$src/rendered/retake}")
mkdir -p "$out"
d=$(mktemp -d)
trap 'rm -rf -- "$d"' EXIT
old="$d/reference"
if [[ -n ${6:-} ]];then
 old=$(realpath "$6")
else
 mkdir "$old"
 cp "$src"/{film.cpp,*.hpp} "$old/"
 cp "$src"/Before/*.hpp "$old/"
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
if [[ -z "$actor" ]];then
 echo "Both shots rebuilt. Use render.sh --layers for the complete timeline."
 exit 0
fi
if [[ -z "$base" ]];then base="$d/reference-master/Yadviga_V16_Evil_Irina_26s.mp4";fi
bash "$src/verify.sh" "$base" "$actor" "$action" "$light" "$out"
bash "$src/contact_probe.sh" "$out/V3_V16_Yadviga.mov"
bash "$src/eye_probe.sh" "$out/V3_V16_Yadviga.mov"
