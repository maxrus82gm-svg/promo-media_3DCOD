#!/usr/bin/env bash
set -euo pipefail
base=$(realpath "${1:?V14 master MP4}")
actor=$(realpath "${2:?V14 V3 MOV}")
out=$(realpath "${3:?V15 exports}")
cd "$out"
v=Yadviga_V15_Evil_Irina_26s.mp4
c=Yadviga_V15_Evil_Clean_26s.mp4
p=V3_V15_Yadviga.mov
for f in "$v" "$c" "$p";do
 ffprobe -v error -show_entries stream=codec_name,pix_fmt,width,height,nb_frames,channels,duration,avg_frame_rate,time_base,start_time,profile -of compact "$f"
 test "$(ffprobe -v error -select_streams v:0 -show_entries stream=width,height,avg_frame_rate,start_time,duration,nb_frames -of csv=p=0 "$f")" = "1920,1080,24/1,0.000000,26.000000,624"
done
hash(){ ffmpeg -nostdin -v error -xerror -i "$1" -map "$2" -c copy -f hash -hash sha256 -; }
diff <(hash "$v" 0:v:0) <(hash "$c" 0:v:0)
diff <(hash "$base" 0:a:0) <(hash "$v" 0:a:0)
echo 'Identical AAC and identical picture in clean and voiced versions.'
packets(){
 ffprobe -v error -select_streams "$2" -show_packets -show_entries packet=pts,dts,duration,data_hash -show_data_hash sha256 -of compact "$1" | grep '^packet' | sort -t '|' -k2,2V
}
diff <(packets "$base" a:0) <(packets "$v" a:0)
compare(){
 local a=$1 b=$2
 paste <(packets "$a" v:0) <(packets "$b" v:0) | awk -F '\t' '
 {if($1!=$2){if(NR<388||NR>439)bad++;changes++}}
 END{printf("Compared %d compressed frames with timestamps. Changed %d, outside [387,438] changed %d\n",NR,changes,bad);if(NR!=624||bad||changes!=52)exit 1}'
}
compare "$base" "$v"
compare "$actor" "$p"
frames(){ ffmpeg -nostdin -v error -xerror -threads 4 -i "$1" -map 0:v -f framemd5 - | grep '^0,'; }
paste <(frames "$base") <(frames "$v") | awk -F '\t' '
 {if($1!=$2){if(NR<388||NR>439)bad++;changes++}}
 END{printf("Compared %d decoded frames. Changed %d, outside [387,438] changed %d\n",NR,changes,bad);if(NR!=624||bad||changes!=52)exit 1}'
