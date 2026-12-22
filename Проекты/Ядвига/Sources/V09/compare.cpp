// Re-render the two revisions with a matched camera over a neutral background.
// Revisit the cube shot twice to inspect gaze and silhouette at the same instant.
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
   frame=seq<48?seq:seq<121?seq-48+119:seq<189?seq-121+119:seq-189+566;
   pose();
   cam.eye=seq<48?P{567,337}:seq<121?P{530,360}:seq<189?P{178,628}:P{569,345};
   cam.focus={wide/2,high/2};cam.roll=0;
   cam.scale=seq<48?2.8:seq<121?2.58:seq<189?2.51:3.28;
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
