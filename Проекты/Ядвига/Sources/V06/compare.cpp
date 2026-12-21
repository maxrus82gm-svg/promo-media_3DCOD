// Compile twice with -I ../V05 or -I . to compare each version's actual rig.
#include <world.hpp>
#include <character.hpp>
int main(){
 load();
 constexpr int wide=768,high=640;
 byte8 row[wide*3];
 double delta=0;
 for(frame=0;frame<624;frame++){
   pose();
   if(cam.id>=0){
     auto h=faces[cam.id];
     auto length=[](P a,P b){return hypot(a.x-b.x,a.y-b.y);};
#ifdef OLD
     auto position=[](P p){
       P q=p;
       for(int i=0;i<16;i++)q=q+(p-skull(cam.id,q));
       return q;
     };
#else
     head.setup(cam.id);
     auto position=[](P p){return head.apply(p);};
#endif
     double r=length(position(h.le),position(h.re))/length(h.le,h.re);
     delta=max(delta,abs(r-1));
   }
   bool point=frame>=192&&frame<224;
   if(frame>=119&&!point&&(frame<566||frame>=617))continue;
   cam.eye=point?P{577,550}:P{595,238};
   cam.focus={wide/2,high/2};cam.roll=0;cam.scale=point?2.25:1.18;
   hero.clear();character();
   int copies=point?2:frame==616?7:1;
   for(int k=0;k<copies;k++)for(int y=0;y<high;y++){
     for(int x=0;x<wide;x++){
       auto q=hero[y][x];double f=1-q.a/255.;
       row[x*3]=lim(q.r+20*f);row[x*3+1]=lim(q.g+25*f);row[x*3+2]=lim(q.b+40*f);
     }
     if(fwrite(row,1,sizeof row,stdout)!=sizeof row)return 3;
   }
 }
 fprintf(stderr,"Eye anchor distance: max deviation %.3f%%\n",delta*100);
}
