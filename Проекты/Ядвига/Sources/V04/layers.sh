#!/usr/bin/env bash
# Invoked by render.sh --layers using the very same shot, timing and typeface.
set -euo pipefail
cd "$(dirname "$0")"
tmp="${1:?Use bash render.sh --layers}"
out=Resolve_V04
mkdir -p "$out"
python3 guide.py
cmp controls.dat "$tmp/controls.dat"
cp Yadviga.srt "$out/Yadviga_V04_RU.srt"
cp MONTAGE.txt "$out/README_V04.txt"
encode(){
  local layer=$1 name=$2
  shift 2
  echo "V$layer $name"
  (cd "$tmp" && ./shot 0 480 "$layer") | ffmpeg -y -nostdin -hide_banner -loglevel error \
    -f rawvideo -pix_fmt bgra -s 1920x1080 -r 24 -i - -an "$@" \
    -threads 6 -colorspace bt709 -color_trc bt709 -color_primaries bt709 \
    -timecode 00:00:00:00 -movflags +faststart "$out/V${layer}_V04_${name}"
}
alpha=(-vf scale=out_color_matrix=bt709,format=yuva444p10le -c:v prores_ks -profile:v 4 -alpha_bits 8 -vendor apl0)
encode 3 Yadviga.mov "${alpha[@]}" -qscale:v 9
encode 1 Background.mp4 -vf scale=out_color_matrix=bt709,format=yuv420p -c:v libx264 -crf 13 -preset veryfast
encode 2 Rings.mov "${alpha[@]}" -qscale:v 7
encode 4 Titles.mov "${alpha[@]}" -qscale:v 6
bash test_motion.sh "$out"
