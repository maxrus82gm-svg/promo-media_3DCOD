#!/usr/bin/env bash
# Re-render only shot 8, with both versions of the actor and the same camera.
set -euo pipefail
actor=$(realpath "${1:?V3_V14_Yadviga.mov required}")
src=$(dirname "$(realpath "$0")")
out=$(realpath -m "${2:-$src/rendered/cast}")
base=""
if [[ -n ${3:-} ]];then base=$(realpath "$3");fi
old=$(realpath "${4:-$src/../V14}")
mkdir -p "$out"
d=$(mktemp -d)
trap 'rm -rf -- "$d"' EXIT
if [[ -z "$base" ]];then
 bash "$old/assemble.sh" "$src/../../Exports/V13/Yadviga_V13_Evil_Irina_26s.mp4" "$src/../../Exports/V14/Yadviga_V14_Orb_52f.mp4" "$d/previous"
 base="$d/previous/Yadviga_V14_Evil_Irina_26s.mp4"
fi
cd "$d"
export OMP_WAIT_POLICY=PASSIVE GOMP_SPINCOUNT=35
cp "$src/controls.dat" .
ffmpeg -nostdin -v error -xerror -i "$src/poses.webp" -pix_fmt rgb24 -f rawvideo all.rgb
ffmpeg -nostdin -v error -xerror -i "$src/seam.png" -pix_fmt rgb24 -f rawvideo a.rgb
for n in 14 15; do
 inc="$src"
 if [[ $n == 14 ]];then inc="$old";fi
 g++ -I"$inc" -std=c++17 -fopenmp -O3 -ffast-math -march=native "$src/casting_shot.cpp" -l:libcairo.so.2 -o "shot$n"
 "./shot$n" "v$n.actor" "v$n.pic"
done
g++ -O2 -std=c++17 -fopenmp "$src/casting_scope.cpp" -l:libcairo.so.2 -o scope
./scope
bash "$src/review_cast.sh" "$d" "$out"
bash "$src/splice.sh" "$base" "$actor" "$d" "$out"
bash "$src/verify_cast.sh" "$base" "$actor" "$out"
ffmpeg -nostdin -v error -y -s 1920x1080 -pixel_format bgra -framerate 24 -f rawvideo -ss 0.583333333 -i v15.pic -vf format=rgb24 -frames:v 1 "$out/Yadviga_V15_Sleeve_401.png"
ffmpeg -nostdin -v error -y -i "$out/Yadviga_V15_Evil_Irina_26s.mp4" -map 0:v -c copy -avoid_negative_ts disabled -f segment -segment_times 16.125,18.291666667 -reset_timestamps 1 part%d.mp4
cp part1.mp4 "$out/Yadviga_V15_Orb_52f.mp4"
bash "$src/contact_probe.sh" "$out/V3_V15_Yadviga.mov"
bash "$src/eye_probe.sh" "$out/V3_V15_Yadviga.mov"
