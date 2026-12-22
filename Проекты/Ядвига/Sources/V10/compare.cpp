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
   frame=seq<73?119+seq:seq<140?119+seq-73:seq<188?291+seq-140:387+seq-188;
   pose();
   cam.eye=seq<73?P{183,643}:seq<140?P{530,362}:seq<188?P{422,703}:P{607,342};
   cam.focus={wide/2,high/2};cam.roll=0;
   cam.scale=seq<73?2.46:seq<140?2.50:seq<188?1.23:2.89;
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
