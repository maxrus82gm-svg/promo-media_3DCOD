#!/usr/bin/env bash
set -euo pipefail
src=$(cd "$(dirname "$0")" && pwd)
root=$(dirname "$(dirname "$src")")
layers=0
if [[ ${1:-} == --layers ]];then layers=1;shift;fi
out=$(realpath -m "${1:-$src/rendered}")
mkdir -p "$out/Editing/V25" "$out/Exports/V25"
tmp=$(mktemp -d "$out/work.XXXXXXXX")
trap 'rm -rf -- "$tmp"' EXIT
export OMP_NUM_THREADS=${OMP_NUM_THREADS:-7} OMP_WAIT_POLICY=PASSIVE PYTHONDONTWRITEBYTECODE=1
cd "$tmp"
python3 "$src/prepare.py" "$src"
cxx=(g++ -std=c++17 -O3 -ffast-math -fopenmp -march=native)
"${cxx[@]}" -c good.cpp -I "$src/../V04" -o good.o
"${cxx[@]}" -c "$src/red.cpp" -I "$src/../V16" -o red.o
"${cxx[@]}" film.cpp red.o good.o -o film -l:libcairo.so.2
ff=(ffmpeg -v error -xerror -nostdin -y)
"${ff[@]}" -i "$root/Sources/V17/City.png" -vf 'scale=1920:1080:flags=lanczos,gblur=sigma=1.1' -pix_fmt rgba -f rawvideo city.rgba
"${ff[@]}" -i "$src/Day.png" -vf 'scale=1920:1080:flags=lanczos,gblur=sigma=0.88' -pix_fmt rgba -f rawvideo day.rgba
"${ff[@]}" -i "$root/Sources/V04/Yadviga_Good_Reference.png" -pix_fmt rgb24 -f rawvideo char.rgb
"${ff[@]}" -i "$root/Sources/V16/poses.webp" -pix_fmt rgb24 -f rawvideo all.rgb
"${ff[@]}" -i "$root/Sources/V16/seam.png" -pix_fmt rgb24 -f rawvideo a.rgb
python3 "$src/mix.py" "$src"
if ((layers)); then
  bash "$src/layers.sh" "$out/Resolve" "$src"
  cp master.rgba.sha "$out/Resolve/V25_Master.sha256"
  cp joints.tsv "$out/Resolve/V25_joints.tsv"
else
  bash "$src/video.sh"
fi
bash "$src/assemble.sh" "$src" "$out/Editing/V25" "$out/Exports/V25"
python3 "$src/verify.py" "$root" "$out"
echo "OK $out"
