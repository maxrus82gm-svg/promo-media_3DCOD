#!/usr/bin/env bash
# Half-speed, identical crop on both sides. First 48 pairs then 52 pairs.
set -euo pipefail
d=$(realpath "${1:?shot directory}")
out=$(realpath -m "${2:?output directory}")
mkdir -p "$out"
raw=(-f rawvideo -video_size 1920x1080 -pixel_format bgra -framerate 12)
ffmpeg -nostdin -v error -xerror -y "${raw[@]}" -i "$d/old.pic" "${raw[@]}" -i "$d/new.pic" "${raw[@]}" -i "$d/v15.pic" "${raw[@]}" -i "$d/orb.pic" -filter_complex_threads 3 -filter_complex "
[0:v]crop=528:550:562:530,scale=960:1000:flags=lanczos,setsar=1[a];
[1:v]crop=528:550:562:530,scale=960:1000:flags=lanczos,setsar=1[b];
[2:v]crop=864:900:234:0,scale=960:1000:flags=lanczos,setsar=1[c];
[3:v]crop=864:900:234:0,scale=960:1000:flags=lanczos,setsar=1[e];
[a][b]hstack=2[s];[c][e]hstack=2[o];
[s][o]concat=n=2:v=1:a=0,pad=1920:1080:0:80:color=0x0b1221,
drawbox=x=958:y=0:w=4:h=1080:color=0x0b1221:t=fill,
drawtext=font='DejaVu Sans':text='V15    /    До':x=38:y=24:fontsize=32:fontcolor=0xd5dce9,
drawtext=font='DejaVu Sans':text='V16    /    Край рукава у гарды':x=998:y=24:fontsize=32:fontcolor=0x8af5da:enable='lt(n,48)',
drawtext=font='DejaVu Sans':text='V16    /    Сфера перед ладонью':x=998:y=24:fontsize=32:fontcolor=0x8af5da:enable='gte(n,48)',
drawtext=font='DejaVu Sans':text='× 0,5':x=1790:y=25:fontsize=30:fontcolor=0xbac5d9,
fps=24,scale=out_color_matrix=bt709,format=yuv420p[v]" -map '[v]' -an -threads 4 -preset fast -c:v libx264 -crf 16 -frames:v 200 -color_primaries bt709 -color_trc bt709 -colorspace bt709 -movflags +faststart "$out/Yadviga_V16_vs_V15_8s33.mp4"
test "$(ffprobe -v error -select_streams v:0 -show_entries stream=nb_frames -of csv=p=0 "$out/Yadviga_V16_vs_V15_8s33.mp4")" = 200
ffmpeg -nostdin -v error -y -xerror -i "$out/Yadviga_V16_vs_V15_8s33.mp4" -vf 'select=eq(n\,68)+eq(n\,124),scale=1360:765:flags=lanczos,format=rgb24,tile=1x2' -frames:v 1 "$out/Yadviga_V16_325_401.png"
