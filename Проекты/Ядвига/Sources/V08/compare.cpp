// Re-render the two revisions with a matched camera over a neutral background.
// Only the suit wake and blade light behind the actor are kept for inspection.
#include <world.hpp>
#include <character.hpp>
#include <set.hpp>
#include <elements.hpp>
int main(){
 load();
 constexpr int wide=768,high=640;
 byte8 row[wide*3];
 int count=0;
 for(frame=0;frame<339;frame++){
   if(frame>=192&&frame<291)continue;
   pose();
   cam.eye=frame<48?P{608,224}:frame<119?P{749,462}:frame<192?P{542,279}:P{339,459};
   cam.focus={wide/2,high/2};cam.roll=0;
   cam.scale=frame<48?1.34:frame<119?2.01:frame<192?1.10:.93;
   hero.clear();fx.clear();
   bind(fx);
   if(cut==6)elements();
#ifndef OLD
   else ionWake();
#endif
   done();
#ifndef OLD
   flameField();
#endif
   performActor(true);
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
