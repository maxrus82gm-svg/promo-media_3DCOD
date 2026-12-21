#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
tmp="$(mktemp -d)"
trap 'rm -f -- "$tmp/char.rgb" "$tmp/point.rgb" "$tmp/evil.rgb" "$tmp/shot" "$tmp/verify" "$tmp/controls.dat" "$tmp/local-fonts.conf"; rmdir "$tmp" 2>/dev/null || true' EXIT
echo '<fontconfig><dir prefix="relative">fonts</dir><include>/etc/fonts/fonts.conf</include></fontconfig>' | sed "s|<dir prefix=\"relative\">fonts</dir>|<dir>$PWD/fonts</dir>|g" > "$tmp/local-fonts.conf"
export FONTCONFIG_FILE="$tmp/local-fonts.conf"
ffmpeg -nostdin -loglevel error -i Yadviga_Good_Reference.png -f rawvideo -pix_fmt rgb24 "$tmp/char.rgb"
ffmpeg -nostdin -loglevel error -i Yadviga_Point.png -f rawvideo -pix_fmt rgb24 "$tmp/point.rgb"
ffmpeg -nostdin -loglevel error -i Yadviga_Red.png -f rawvideo -pix_fmt rgb24 "$tmp/evil.rgb"
g++ -O3 -ffast-math -march=native -fopenmp -std=c++17 shot.cpp -o "$tmp/shot" -l:libcairo.so.2
cp controls.dat "$tmp/"
g++ -O3 -fopenmp -std=c++17 verify.cpp -o "$tmp/verify" -l:libcairo.so.2
(cd "$tmp" && ./verify)
rm -f -- "$tmp/verify"
(cd "$tmp" && ./shot) | ffmpeg -nostdin -hide_banner -loglevel error -y -f rawvideo -s 1920x1080 -r 24 -pix_fmt bgra -i - -i mix.wav -c:v libx264 -crf 15 -preset veryfast -threads 6 -vf 'scale=out_color_matrix=bt709,format=yuv420p' -colorspace bt709 -color_primaries bt709 -color_trc bt709 -c:a aac -b:a 192k -movflags +faststart -metadata title="Ядвига. Знакомство" -t 20 Yadviga_V03_Irina_20s.mp4
ffprobe -v error -show_entries format=duration,size:stream=codec_name,channels,width,height,nb_frames,r_frame_rate,duration -of compact Yadviga_V03_Irina_20s.mp4

if [ ! -f Audio/Jennifer_mix.wav ]; then python3 performance.py; fi
ffmpeg -nostdin -loglevel error -y -i Yadviga_V03_Irina_20s.mp4 -i Audio/Jennifer_mix.wav -map 0:v:0 -map 1:a:0 -c:v copy -c:a aac -b:a 224k -movflags +faststart -t 20 -metadata title="Ядвига. Знакомство • Jennifer" Yadviga_V03_Jennifer_20s.mp4
ffprobe -v error -show_entries format=duration,size:stream=codec_name,channels,width,height,nb_frames,r_frame_rate,duration -of compact Yadviga_V03_Jennifer_20s.mp4
