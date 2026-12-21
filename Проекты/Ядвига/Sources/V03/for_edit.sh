#!/usr/bin/env bash
# Optional single multi-track file for an NLE. The 4 WAVs start at zero.
set -euo pipefail
cd "$(dirname "$0")"
ffmpeg -nostdin -v error -y -i Yadviga_V03_Jennifer_20s.mp4 \
-i Resolve/01_Jennifer.wav -i Resolve/02_Music.wav -i Resolve/03_Digital_FX.wav -i Resolve/04_Jennifer_echo.wav \
-map 0:v:0 -map 1:a:0 -map 2:a:0 -map 3:a:0 -map 4:a:0 -c:v copy -c:a pcm_s24le \
-metadata:s:a:0 handler_name="01 Jennifer" -metadata:s:a:1 handler_name="02 Music" \
-metadata:s:a:2 handler_name="03 Digital FX" -metadata:s:a:3 handler_name="04 Jennifer Echo" \
-disposition:a:0 default -disposition:a:1 0 -disposition:a:2 0 -disposition:a:3 0 \
-timecode 00:00:00:00 -movflags +faststart -t 20 Yadviga_V03_Resolve_4tracks_20s.mov
