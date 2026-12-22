// Anatomy review. Read the actual solved joints of the corresponding build.
#include <world.hpp>
#include <character.hpp>
int main(){
 load();
 constexpr int w=840,h=490;
 for(frame=291;frame<339;frame++){
   pose();cam.eye={472,700};cam.focus={w/2.,h/2.};cam.roll=0;cam.scale=1.34;
   hero.clear();character();bind(hero);
   for(int j:{1,0}){
     using namespace Grasp;
     const auto& a=arms[j];
     P chain[]={cam.map(flat(a.shoulder)),cam.map(flat(a.bent)),
                cam.map(flat(a.held)),cam.map(moveWithGrip(contact[j]))};
     int color=j?0x63ffe4:0xffd657;
     for(int k=1;k<4;k++){
       line(chain[k-1],chain[k],4.,0x050e1a,.67);
       line(chain[k-1],chain[k],1.9,color,.98);
     }
     for(P p:chain){dot(p,6.2,0x06111f,.88);dot(p,4.3,color,1.);}
   }
   done();
   for(int y=0;y<h;y++){
     byte8 row[w*3];
     for(int x=0;x<w;x++){
       auto q=read(hero[y][x]).over({{20,25,40},1.}).pixel();
       row[x*3]=q.r;row[3*x+1]=q.g;row[3*x+2]=q.b;
     }
     if(fwrite(row,1,sizeof row,stdout)!=sizeof row)return 4;
   }
 }
}
