// Re-render the two revisions with a matched camera over a neutral background.
// The second crop repeats each original frame twice to inspect the blink.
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
   frame=seq<72?120+seq:seq<144?135+(seq-72)/2:291+(seq-144)%48;
   pose();
   cam.eye=seq<72?P{534,345}:seq<144?P{531,349}:seq<192?P{342,745}:P{556,413};
   cam.focus={wide/2,high/2};cam.roll=0;
   cam.scale=seq<72?1.77:seq<144?3.00:seq<192?2.23:2.36;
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
