#!/usr/bin/env bash
set -euo pipefail
base=$(realpath "${1:?comparison master MP4}")
actor=$(realpath "${2:?original V3 MOV}")
action=$(realpath "${3:?original V2}")
light=$(realpath "${4:?original V4}")
out=$(realpath "${5:?V16 exports}")
cd "$out"
v=Yadviga_V16_Evil_Irina_26s.mp4
c=Yadviga_V16_Evil_Clean_26s.mp4
p=V3_V16_Yadviga.mov
for f in "$v" "$c" "$p" V2_V16_Action.mov V4_V16_Light.mov;do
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
frames(){ ffmpeg -nostdin -v error -xerror -threads 4 -i "$1" -map 0:v:0 -f framemd5 - | grep '^0,'; }
compare(){
 local a=$1 b=$2 r=$3 read=$4
 local d
 d=$(mktemp -d)
 if [[ $read == packets ]];then
  packets "$a" v:0 > "$d/was"
  packets "$b" v:0 > "$d/now"
 else
  frames "$a" > "$d/was"
  frames "$b" > "$d/now"
 fi
 printf '%s %s\n' "$b" "$read"
 paste "$d/was" "$d/now" | awk -F '\t' -v track="$r" '
 {n=NR-1; sword=(n>=291 && n<339); orb=(n>=387 && n<439);
  if($1!=$2){
   changes++;
   if(track=="mp4" && !sword && !orb)bad++
   if(track=="actor" && !sword)bad++
   if(track=="fx" && !(orb && n<416))bad++
  }
  if(!$1||!$2)bad++
 }
 END{printf("Compared %d. Changed %d, outside requested range %d\n",NR,changes,bad);
 if(NR!=624||bad||changes<1||(track=="actor"&&changes!=48)||(track=="fx"&&changes!=29))exit 1}'
 rm -rf -- "$d"
}
compare "$base" "$v" mp4 packets
compare "$actor" "$p" actor packets
compare "$action" V2_V16_Action.mov fx packets
compare "$light" V4_V16_Light.mov fx packets
compare "$base" "$v" mp4 frames
