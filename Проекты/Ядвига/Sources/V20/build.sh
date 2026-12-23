#!/usr/bin/env bash
# Run from Sources/V20. FFmpeg + g++ + Python with NumPy and SciPy.
set -euo pipefail
src=$(cd "$(dirname "$0")" && pwd)
root=$(dirname "$(dirname "$src")")
layers=0
if [[ ${1:-} == --layers ]];then layers=1;shift;fi
out=$(realpath -m "${1:-$src/rendered}")
mkdir -p "$out/Editing/V20" "$out/Editing/V18" "$out/Exports/V20"
tmp=$(mktemp -d "$out/work.XXXXXXXX")
trap 'rm -rf -- "$tmp"' EXIT
export OMP_NUM_THREADS=${OMP_NUM_THREADS:-7} OMP_WAIT_POLICY=PASSIVE
export PYTHONDONTWRITEBYTECODE=1
cd "$tmp"
python3 "$src/prepare.py" "$src"
g++ -std=c++17 -O3 -ffast-math -fopenmp -march=native film.cpp -o film -l:libcairo.so.2
ffmpeg -v error -xerror -nostdin -y -i "$root/Sources/V17/City.png" \
 -vf 'scale=1920:1080:flags=lanczos,gblur=sigma=1.1' -pix_fmt rgba -f rawvideo city.rgba
python3 "$src/mix.py" "$src"
if ((layers)); then
  bash "$src/layers.sh" "$out/Resolve" "$src"
  for name in Battle Drop Flight;do cp "$name.wav" "$out/Resolve/${name}_V20_20s.wav";done
else
  bash "$src/video.sh"
fi
bash "$src/assemble.sh" "$src" "$out/Editing/V20" "$out/Exports/V20"
for name in Yadviga_V18_Break_4s.mp4 Kvant_V18_Call_4s.mp4; do
   dest="$out/Editing/V18/$name"
   if [[ ! -f $dest ]];then cp "$root/Editing/V18/$name" "$dest";fi
   cmp "$root/Editing/V18/$name" "$dest"
done
python3 "$src/verify.py" "$root" "$out"
echo "OK $out"
