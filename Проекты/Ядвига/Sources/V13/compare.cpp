// Re-render the two revisions with a matched camera over a neutral background.
// Full swing, hand spacing, knuckles at half speed, then back to 1x.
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
   if(seq>=96&&seq<192&&seq%2)continue;
   bool detail=seq>=96&&seq<192;
   bool pair=seq>=48&&seq<96;
   frame=291+(detail?(seq-96)/2:seq%48);
   pose();
   cam.eye=detail?P{358,703}:pair?P{380,736}:P{464,660};
   cam.focus={wide/2,high/2};cam.roll=0;
   cam.scale=detail?4.05:pair?2.42:1.17;
   hero.clear();fx.clear();performActor(true);
   for(int repeat=0;repeat<1+int(detail);repeat++)for(int y=0;y<high;y++){
     for(int x=0;x<wide;x++){
       auto q=read(hero[y][x]).over(read(fx[y][x])).over({{20,25,40},1.}).pixel();
       row[x*3]=q.r;row[x*3+1]=q.g;row[x*3+2]=q.b;
     }
     if(fwrite(row,1,sizeof row,stdout)!=sizeof row)return 3;
   }
   count+=1+int(detail);
 }
 return count==240?0:2;
}
