#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
python3 voice.py
python3 score.py
bash video.sh "$@"
bash mux.sh
cp Readme_V15.txt rendered/Resolve/
if [[ ${1:-} == --layers ]];then
  vtmp="$(mktemp -d)"
  trap 'rm -f -- "$vtmp"/{controls.dat,all.rgb,a.rgb,check}; rmdir "$vtmp"' EXIT
  cp controls.dat "$vtmp/"
  ffmpeg -loglevel error -i poses.webp -pix_fmt rgb24 -f rawvideo "$vtmp/all.rgb"
  ffmpeg -loglevel error -i seam.png -pix_fmt rgb24 -f rawvideo "$vtmp/a.rgb"
  g++ -O2 -std=c++17 -fopenmp check.cpp -l:libcairo.so.2 -o "$vtmp/check"
  (cd "$vtmp"; ./check)
  python3 check.py
  bash eye_probe.sh
  bash contact_probe.sh
fi
