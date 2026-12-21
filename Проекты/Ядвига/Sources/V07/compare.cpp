// Render the actual rig of each revision through the same locked camera.
#include <world.hpp>
#include <character.hpp>
int main(){
 load();
 constexpr int wide=768,high=640;
 byte8 row[wide*3];
 int count=0;
 for(frame=0;frame<617;frame++){
   if(frame>=189&&frame<566)continue;
   pose();
   cam.eye=frame<48?P{608,224}:frame<119?P{604,365}:frame<189?P{560,278}:P{599,336};
   cam.focus={wide/2,high/2};cam.roll=0;
   cam.scale=frame<48?1.36:frame<119?2.91:frame<189?1.14:2.13;
   hero.clear();
#ifdef OLD
   character();
#else
   performActor(true);
#endif
   for(int y=0;y<high;y++){
     for(int x=0;x<wide;x++){
       auto q=hero[y][x];double f=1-q.a/255.;
       row[x*3]=lim(q.r+20*f);row[x*3+1]=lim(q.g+25*f);row[x*3+2]=lim(q.b+40*f);
     }
     if(fwrite(row,1,sizeof row,stdout)!=sizeof row)return 3;
   }
   ++count;
 }
 return count==240?0:2;
}
