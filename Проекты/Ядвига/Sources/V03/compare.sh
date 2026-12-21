#!/usr/bin/env bash
# Compare the same source frames with the reference soundtrack. Pass the path of version 2 as the only argument.
set -euo pipefail
source_file="$(realpath "${1:?Path to original Yadviga_20s.mp4}")"
cd "$(dirname "$0")"
font="fonts/Manrope_700Bold.ttf"
panel="crop=900:928:if(between(n\\,135\\,242)\\,42\\,913):if(between(n\\,135\\,242)\\,3\\,24),setsar=1"
ffmpeg -loglevel error -y -i "$source_file" -i Yadviga_V03_Irina_20s.mp4 -filter_complex \
"[0:v]$panel[a];[1:v]$panel[b];[a][b]hstack=inputs=2,pad=1800:1044:0:116:color=0x0B1D39,drawbox=900-2:0:4:1044:c=0x0B1D39:t=fill,drawbox=0:110:898:6:color=0x809CCA:t=fill,drawbox=902:110:898:6:color=0x18DDE9:t=fill,drawtext=fontfile=$font:text='До правки':fontsize=43:fontcolor=0xC4D6F2:x=(900-text_w)/2:y=31,drawtext=fontfile=$font:text='Новая анимация':fontsize=43:fontcolor=0xD1FDFF:x=900+(900-text_w)/2:y=31[v]" \
-map '[v]' -map 0:a:0 -c:v libx264 -threads 5 -preset veryfast -crf 16 -pix_fmt yuv420p -c:a copy -metadata title="Ядвига • сравнение движения" -movflags +faststart Yadviga_V03_vs_V02_20s.mp4
