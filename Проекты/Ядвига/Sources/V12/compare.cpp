// Re-render the two revisions with a matched camera over a neutral background.
// The sword pass is shown twice, first from elbow to elbow, then at the grip.
#include <world.hpp>
#include <character.hpp>
#include <set.hpp>
#include <elements.hpp>
int main(){
 load();
 constexpr int wide=768,high=640;
 byte8 row[wide*3];
 int count=0;
 for(int seq=0;seq<240;seq++){
   frame=seq<40?79+seq:seq<72?192+seq-40:seq<168?291+(seq-72)%48:
          seq<210?60+seq-168:140+seq-210;
   pose();
   cam.eye=seq<72?P{524,584}:seq<120?P{471,691}:seq<168?P{368,739}:
           seq<210?P{611,363}:P{593,412};
   cam.focus={wide/2,high/2};cam.roll=0;
   cam.scale=seq<72?2.13:seq<120?1.10:seq<168?2.22:seq<210?2.52:2.01;
   hero.clear();fx.clear();performActor(true);
   for(int y=0;y<high;y++){
     for(int x=0;x<wide;x++){
       auto q=read(hero[y][x]).over(read(fx[y][x])).over({{20,25,40},1.}).pixel();
       row[x*3]=q.r;row[x*3+1]=q.g;row[x*3+2]=q.b;
     }
     if(fwrite(row,1,sizeof row,stdout)!=sizeof row)return 3;
   }
   ++count;
 }
 return count==240?0:2;
}
