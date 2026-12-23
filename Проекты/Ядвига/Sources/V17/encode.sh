#!/usr/bin/env bash
# Run from the directory containing master.rgba and Master.wav.
set -euo pipefail
out=$(realpath -m "$1")
edit=$(realpath -m "$2")
mkdir -p "$out" "$edit"
main="$out/Kvant_V17_19s5.mp4"
ff=(ffmpeg -nostdin -v error -xerror -y)
raw=(-f rawvideo -s 1920x1080 -r 24 -pix_fmt rgba)
"${ff[@]}" "${raw[@]}" -i master.rgba -i Master.wav -vf scale=out_color_matrix=bt709,format=yuv420p \
  -color_primaries bt709 -color_trc bt709 -colorspace bt709 -c:v libx264 -crf 18 -preset medium \
  -maxrate 11200k -bufsize 10200k -threads 1 -filter_threads 2 -force_key_frames 4,8,12 \
  -video_track_timescale 12288 -movflags +faststart -c:a aac -b:a 224k "$main"
# Decode only audio from PCM to give each standalone file exact boundaries.
"${ff[@]}" -i "$main" -map 0:v -c copy -avoid_negative_ts disabled -f segment -segment_times 4,8,12 -reset_timestamps 1 "video%d.mp4"
clip(){
  "${ff[@]}" -i "video$4.mp4" -ss "$1" -t "$2" -i Master.wav -map 0:v:0 -map 1:a:0 \
       -c:v copy -c:a aac -b:a 224k -movflags +faststart "$edit/$3.mp4"
}
clip 0 4 Yadviga_V17_Break_4s 0
clip 8 4 Kvant_V17_Call_4s 2
clip 12 7.5 Kvant_V17_Intro_7s5 3
"${ff[@]}" -i "$edit/Kvant_V17_Intro_7s5.mp4" -c:v copy -an -movflags +faststart "$edit/Kvant_V17_Clean_7s5.mp4"
for stem in A1_Voice_and_tail A2_Score A3_FX; do
  "${ff[@]}" -ss 12 -i "$stem.wav" -c:a pcm_s16le "$edit/${stem%_and_tail}_V17_7s5.wav"
done
cp ME_Kvant.wav "$edit/ME_Kvant_V17_7s5.wav"
cp Ring.wav "$edit/Ring_V17.wav"
"${ff[@]}" -t 4 -i A3_FX.wav -c:a pcm_s16le "$edit/A3_Break_V17_4s.wav"
"${ff[@]}" -ss 8 -t 4 -i A3_FX.wav -c:a pcm_s16le "$edit/A3_Call_V17_4s.wav"
"${ff[@]}" -ss 11.5 -i "$main" -frames:v 1 "$edit/Kvant_V17_Hold.png"
for f in "$main" "$edit"/*.mp4; do
  ffprobe -v error -show_entries stream=codec_name,nb_frames,duration -of csv=p=0 "$f"
  "${ff[@]}" -i "$f" -f null -
done
