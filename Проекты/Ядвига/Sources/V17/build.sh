#!/usr/bin/env bash
# V17 uses the approved final four seconds of the full-resolution V16 master.
set -euo pipefail
src=$(dirname "$(realpath "$0")")
layers=()
if [[ ${1:-} == --layers ]];then layers=(layers); shift;fi
dest=$(realpath -m "${1:-$src/rendered}")
mkdir -p "$dest"/{Exports,Editing}
tmp=$(mktemp -d "${KVANT_WORK:-$dest}/kv17.XXXXXXXX")
trap 'rm -rf -- "$tmp"' EXIT
if [[ -n ${2:-} ]];then
 v16=$(realpath "$2")
else
 bash "$src/../V16/assemble.sh" "" "" "$tmp/input"
 v16="$tmp/input/Yadviga_V16_Evil_Irina_26s.mp4"
fi
cd "$tmp"
ff=(ffmpeg -nostdin -y -xerror -loglevel error)
"${ff[@]}" -ss 22 -i "$v16" -t 4 -map 0:v -vf 'scale=in_color_matrix=bt709,format=rgba' -f rawvideo tail.rgba \
  -t 4 -map 0:a -ar 48000 -ac 2 tail.wav
test "$(stat -c %s tail.rgba)" = 796262400
"${ff[@]}" -i "$src/City.png" -vf 'scale=1920:1080:flags=lanczos,gblur=sigma=1.1' -pix_fmt rgba -f rawvideo city.rgba
export OMP_NUM_THREADS=${OMP_NUM_THREADS:-8} OMP_WAIT_POLICY=PASSIVE
cxx=(g++ -std=c++17 -O3 -ffast-math -fopenmp -march=native)
"${cxx[@]}" "$src/actor.cpp" -o actor
"${cxx[@]}" "$src/scene.cpp" -o scene -l:libcairo.so.2
python3 "$src/mix.py"
./actor 2 -1 180 > actors.rgba 2>joints.tsv
./scene "${layers[@]}"
bash "$src/encode.sh" "$dest/Exports" "$dest/Editing"
python3 "$src/verify.py" "$dest/Exports" "$dest/Editing"
bash "$src/board.sh" "$dest/Exports/Kvant_V17_19s5.mp4" "$dest/Exports/Kvant_V17_10.jpg"
if (( ${#layers[@]} ));then bash "$src/layers.sh" "$dest/Resolve";fi
cp mouth.txt joints.tsv "$dest/"
echo "OK $dest"
