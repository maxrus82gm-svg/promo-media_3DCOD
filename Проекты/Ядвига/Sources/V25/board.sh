#!/usr/bin/env bash
# Timestamps are in seconds and hundredths relative to the preview.
set -euo pipefail
f=(44 77 149 234 317 452 601 708 872 938)
names=("Семь частей ключа" "Антивирус разблокирован" "Сфера перед ладонью" "Ядвига возвращается" "Над городом светает" "«Это действительно ты?»" "Ладонь у сердца" "Единорог за спиной" "Ведущий поднимает коробку" "«До скорых встреч!»")
selects=""; labels=""
for i in "${!f[@]}"; do
 j=${f[i]}
 printf -v ts '%02d,%02d' "$((j/24))" "$(((j%24*100+12)/24))"
 selects+="${selects:++}eq(n,$j)"
 labels+=",drawtext=fontfile=/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf:text='$ts с':x=18:y=384:fontsize=24:fontcolor=0x65E8F3:enable='eq(n,$i)'"
 labels+=",drawtext=fontfile=/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf:text='${names[i]}':x=155:y=383:fontsize=25:fontcolor=0xFAFAFF:enable='eq(n,$i)'"
done
ffmpeg -nostdin -loglevel error -xerror -y -i "$1" -vf "select='$selects',scale=640:360:flags=lanczos,pad=640:430:0:0:0x101D31${labels},tile=2x5:padding=9:margin=10:color=0x050E1B" -frames:v 1 -q:v 2 "$2"
