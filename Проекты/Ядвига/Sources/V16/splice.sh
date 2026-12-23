#!/usr/bin/env bash
# Replace only the two closed GOPs and 48/29/29 intra pictures on the three changed tracks.
set -euo pipefail
base=$1
actor=$2
action=$3
light=$4
for f in "$base" "$actor" "$action" "$light";do
 if [[ -n "$f" ]];then test -f "$f" && [[ "$f" == /* ]] || { echo "Expected absolute file path: $f" >&2; exit 2; };fi
done
dir=$(realpath "${5:?raw shots}")
out=$(realpath -m "${6:?output directory}")
patches=$(realpath -m "${7:?repository exports directory}")
mkdir -p "$out" "$patches"
src=$(dirname "$(realpath "$0")")
d=$(mktemp -d)
trap 'rm -rf -- "$d"' EXIT
cd "$d"
ff=(ffmpeg -nostdin -v error -y -xerror)
raw=(-f rawvideo -s 1920x1080 -r 24 -pix_fmt bgra)
color=(-color_primaries bt709 -color_trc bt709 -colorspace bt709)
frames(){ ffprobe -v error -select_streams v:0 -show_entries stream=nb_frames -of csv=p=0 "$1"; }
encode(){
 test "$(stat -c %s "$dir/$1.pic")" = "$((8294400*$2))"
 "${ff[@]}" "${raw[@]}" -i "$dir/$1.pic" -an "${color[@]}" -vf scale=out_color_matrix=bt709,format=yuv420p -c:v libx264 -preset veryfast -crf 15 -threads 3 -filter_threads 1 -video_track_timescale 12288 -movflags +faststart "$patches/Yadviga_V16_${3}_${2}f.mp4"
}
encode new 48 Sword
encode orb 52 Orb
if [[ -z "$base" && -n "$actor" ]];then
  # Use the two baseline renders only for legacy layer comparisons.
  mkdir "$dir/previous"
  ( patches="$dir/previous"; encode old 48 Sword; encode v15 52 Orb )
  bash "$src/assemble.sh" "" "$dir/previous" "$dir/reference-master"
  base="$dir/reference-master/Yadviga_V16_Evil_Irina_26s.mp4"
fi
bash "$src/assemble.sh" "$base" "$patches" "$out"
if [[ -z "$actor" ]];then exit 0;fi
layer(){
 local orig=$1 shot=$2 quality=$3 dest=$4
 local start=16.125 finish=17.333333333 length=1.208333 n=29 head=387 tail=208
 if [[ $shot == new.actor ]];then
   start=12.125 finish=14.125 length=2 n=48 head=291 tail=285
 fi
 test "$(stat -c %s "$dir/$shot")" = "$((8294400*n))"
 "${ff[@]}" "${raw[@]}" -i "$dir/$shot" -an "${color[@]}" -vf scale=out_color_matrix=bt709,format=yuva444p10le -c:v prores_ks -profile:v 4 -vendor apl0 -alpha_bits 8 -qscale:v "$quality" -threads 2 -filter_threads 1 patch.mov
 test "$(frames patch.mov)" = "$n"
 "${ff[@]}" -i "$orig" -map 0:v:0 -c copy -avoid_negative_ts disabled -f segment -segment_times "$start,$finish" -reset_timestamps 1 'v%d.mov'
 for i in 0 1 2;do frames "v$i.mov";done | diff - <(printf '%d\n' "$head" "$n" "$tail")
 printf 'file v0.mov\nduration %s\nfile patch.mov\nduration %s\nfile v2.mov\n' "$start" "$length" > parts.txt
 "${ff[@]}" -f concat -auto_convert 0 -i parts.txt -map 0:v:0 -c copy -timecode 00:00:00:00 -video_track_timescale 12288 -movflags +faststart "$out/$dest"
 test "$(frames "$out/$dest")" = 624
}
layer "$actor" new.actor 11 V3_V16_Yadviga.mov
layer "$action" orb.rear 12 V2_V16_Action.mov
layer "$light" orb.light 15 V4_V16_Light.mov
