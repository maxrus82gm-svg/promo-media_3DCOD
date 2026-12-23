#!/usr/bin/env bash
# Decode all seven transparent movies and compare the raw camera output.
set -euo pipefail
src=$(cd "$(dirname "$0")" && pwd)
tmp=$(mktemp -d)
trap 'rm -rf -- "$tmp"' EXIT
g++ -O3 -ffast-math -march=native -fopenmp -std=c++17 "$src/recompose.cpp" -o "$tmp/check" -l:libcairo.so.2
cd "$1"
export OMP_NUM_THREADS=4 OMP_WAIT_POLICY=PASSIVE
"$tmp/check" V[1-7]_*_V25_40s.mov | sha256sum -c V25_Master.sha256
