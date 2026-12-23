#!/usr/bin/env bash
set -euo pipefail
s=$1
cxx=(g++ -std=c++17 -O3 -ffast-math -march=native -fopenmp)
"${cxx[@]}" -I "$s/../V04" -I "$s" intro/intro.cpp -o intro/intro -l:libcairo.so.2
"${cxx[@]}" "$s/../V16/film.cpp" -o evil/evil -l:libcairo.so.2
"${cxx[@]}" -I "$s/../V17" evil/damage.cpp -o evil/damage -l:libcairo.so.2
printf '<fontconfig><dir>%s</dir><include>/etc/fonts/fonts.conf</include></fontconfig>\n' "$(realpath "$s/../V04/fonts")" >intro/local-fonts.conf
