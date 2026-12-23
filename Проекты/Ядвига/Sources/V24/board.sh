#!/usr/bin/env bash
# Timestamps are in seconds and hundredths relative to the preview.
set -euo pipefail
f=(49 119 164 248 373 406 435 460 491 519)
names=("Частица кода" "Семь конвертов" "Цифровой шлюз" "Шифр и поле ответа" "Маршрут" "Удачи!" "Первый удар по щиту" "Ребята, поторопитесь!" "Квант уходит" "Второй удар и дальний выстрел")
selects=""; labels=""
for i in "${!f[@]}"; do
 j=${f[i]}
 printf -v ts '%02d,%02d' "$((j/24))" "$(((j%24*100+12)/24))"
 selects+="${selects:++}eq(n,$j)"
 labels+=",drawtext=fontfile=/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf:text='$ts с':x=18:y=384:fontsize=24:fontcolor=0x65E8F3:enable='eq(n,$i)'"
 labels+=",drawtext=fontfile=/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf:text='${names[i]}':x=155:y=383:fontsize=25:fontcolor=0xFAFAFF:enable='eq(n,$i)'"
done
ffmpeg -nostdin -loglevel error -xerror -y -i "$1" -vf "select='$selects',scale=640:360:flags=lanczos,pad=640:430:0:0:0x101D31${labels},tile=2x5:padding=9:margin=10:color=0x050E1B" -frames:v 1 -q:v 2 "$2"
