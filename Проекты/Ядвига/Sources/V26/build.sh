#!/usr/bin/env bash
# Linux / WSL. Use a separate, empty destination. Leave original versions intact.
set -euo pipefail
s=$(cd "$(dirname "$0")" && pwd)
root=$(realpath "$s/../..")
out=$(realpath -m "${1:?Specify a separate destination}")
mkdir -p "$out"
mkdir "$out/final"
tmp=$(mktemp -d "$out/run.XXXXXXXX")
trap 'rm -rf -- "$tmp"' EXIT
export OMP_NUM_THREADS=${OMP_NUM_THREADS:-6} OMP_WAIT_POLICY=PASSIVE PYTHONDONTWRITEBYTECODE=1
cd "$tmp"
python3 "$s/prepare.py" "$s"
ff=(ffmpeg -v error -xerror -nostdin -y)
"${ff[@]}" -i "$root/Sources/V04/Yadviga_Good_Reference.png" -pix_fmt rgb24 -f rawvideo intro/char.rgb
"${ff[@]}" -i "$root/Sources/V04/Yadviga_Point.png" -pix_fmt rgb24 -f rawvideo intro/point.rgb
"${ff[@]}" -i "$root/Sources/V04/Yadviga_Red.png" -pix_fmt rgb24 -f rawvideo intro/evil.rgb
"${ff[@]}" -i "$root/Sources/V16/poses.webp" -pix_fmt rgb24 -f rawvideo evil/all.rgb
"${ff[@]}" -i "$root/Sources/V16/seam.png" -pix_fmt rgb24 -f rawvideo evil/a.rgb
cp intro/char.rgb evil/all.rgb evil/a.rgb end/
"${ff[@]}" -i "$root/Sources/V17/City.png" -vf 'scale=1920:1080:flags=lanczos,gblur=sigma=1.1' -pix_fmt rgba -f rawvideo end/city.rgba
"${ff[@]}" -i "$root/Sources/V25/Day.png" -vf 'scale=1920:1080:flags=lanczos,gblur=sigma=0.88' -pix_fmt rgba -f rawvideo end/day.rgba
bash "$s/compile.sh" "$s"
python3 "$s/mix.py" "$s"
bash "$s/before.sh" "$s" "$out/final"
bash "$s/after.sh" "$s" "$out/final"
python3 "$s/verify.py" "$root" "$out/final"
if [[ ${2:-} == --edit ]];then
  bash "$s/extras.sh" "$s" "$out"
fi
echo "OK $out/final"
