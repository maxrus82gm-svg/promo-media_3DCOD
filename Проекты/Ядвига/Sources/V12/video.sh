#!/usr/bin/env bash
# Standard 24p picture master, optional four synchronized Resolve plates.
set -euo pipefail
cd "$(dirname "$0")"
out="$PWD/rendered"
mkdir -p "$out"/Resolve
tmp="$(mktemp -d)"
trap 'rm -f -- "$tmp"/{all.rgb,a.rgb,controls.dat,film,track1,track2,track3,track4};rmdir "$tmp"' EXIT
ffmpeg -loglevel error -i poses.webp -pix_fmt rgb24 -f rawvideo "$tmp/all.rgb"
ffmpeg -loglevel error -i seam.png -pix_fmt rgb24 -f rawvideo "$tmp/a.rgb"
cp controls.dat "$tmp/"
g++ -std=c++17 -fopenmp -O3 -ffast-math -march=native film.cpp -l:libcairo.so.2 -o "$tmp/film"
cd "$tmp"
export OMP_WAIT_POLICY=PASSIVE
export GOMP_SPINCOUNT=35
raw=(-nostdin -y -loglevel error -f rawvideo -s 1920x1080 -pix_fmt bgra -r 24)
tag=(-an -colorspace bt709 -color_primaries bt709 -color_trc bt709 -movflags +faststart)
rgb=(-vf scale=out_color_matrix=bt709,format=yuv420p -c:v libx264 -preset veryfast)
a=(-vf scale=out_color_matrix=bt709,format=yuva444p10le -c:v prores_ks -profile:v 4 -vendor apl0 -alpha_bits 8)
pids=()
args=(--render)
if [[ ${1:-} == --layers ]];then
  args+=(--layers)
  mkfifo track{1,2,3,4}
  encode(){
    local i=$1 name=$2;shift 2
    ffmpeg "${raw[@]}" -i "track$i" "${tag[@]}" -threads 2 -filter_threads 1 -timecode 00:00:00:00 "$@" "$out/Resolve/V${i}_V12_${name}" &
    pids+=($!)
  }
  encode 1 Lab.mp4 "${rgb[@]}" -crf 15
  encode 2 Action.mov "${a[@]}" -qscale:v 12
  encode 3 Yadviga.mov "${a[@]}" -qscale:v 11
  encode 4 Light.mov "${a[@]}" -qscale:v 15
fi
./film "${args[@]}" | ffmpeg "${raw[@]}" -i - "${tag[@]}" "${rgb[@]}" -crf 15 -threads 3 -filter_threads 1 "$out/Yadviga_V12_Evil_Clean_26s.mp4"
for i in "${pids[@]}";do wait "$i";done
ffprobe -v error -show_entries stream=width,height,r_frame_rate,nb_frames,duration -of compact "$out/Yadviga_V12_Evil_Clean_26s.mp4"
