#!/usr/bin/env bash
# Low-bandwidth review copies. Never used to reconstruct the masters.
set -euo pipefail
src=$(realpath "${1:?V15 output folder}")
out=$(realpath -m "${2:?destination}")
mkdir -p "$out"
d=$(mktemp -d)
trap 'rm -rf -- "$d"' EXIT
cd "$d"
ff=(ffmpeg -nostdin -v error -y -xerror)
v=(-i "$src/Yadviga_V15_Evil_Irina_26s.mp4" -vf scale=1280:720:flags=lanczos -c:v libx264 -preset medium -threads 6 -pix_fmt yuv420p -b:v 3000k)
"${ff[@]}" "${v[@]}" -pass 1 -an -f null /dev/null
"${ff[@]}" "${v[@]}" -pass 2 -c:a copy -movflags +faststart -metadata title="Ядвига V15 · Просмотр 720p" "$out/Yadviga_V15_Review_26s_720p.mp4"
"${ff[@]}" -i "$src/Yadviga_V15_Sleeve_vs_V14_13s.mp4" -vf scale=1280:720:flags=lanczos -crf 17 -preset fast -c:v libx264 -threads 6 -an -movflags +faststart "$out/Yadviga_V15_Sleeve_vs_V14_13s_720p.mp4"
"${ff[@]}" -ss 16.708333333 -i "$src/Yadviga_V15_Evil_Irina_26s.mp4" -frames:v 1 -vf 'scale=in_color_matrix=bt709,format=rgb24' "$out/Yadviga_V15_401.png"
