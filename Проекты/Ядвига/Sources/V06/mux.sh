#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
ffmpeg -v error -y -i rendered/Yadviga_V06_Evil_Clean_26s.mp4 -i rendered/mix.wav -map 0:v:0 -map 1:a:0 \
 -c:v copy -c:a aac -b:a 256k -t 26 -movflags +faststart \
 -metadata title="Ядвига V06 · Злая Ядвига · Полная сцена" rendered/Yadviga_V06_Evil_Irina_26s.mp4
