#include "material.hpp"
int main(int argc,char**argv){
 ifstream ctrl("mouth.txt");
 for(auto& a:words) if(!(ctrl>>a.open>>a.round>>a.wide))return 2;
 int q=argc>1?atoi(argv[1]):1;
 int st=argc>2?atoi(argv[2]):0,fin=argc>3?atoi(argv[3]):180;
 Frame dst(N);
 for(frame=st;frame<fin;frame++){
   timeSec=frame/24.f;
   bool icon=frame<0;
   float track=s(0,6.7,timeSec);
   float zoom=icon?.86f:.981f+.041f*track;
   Render::init(zoom,icon?0:-52,icon?30:14,q);
   Render::hero.build(timeSec,icon);
   Render::finish(dst);
   auto &h=Render::hero;auto p=Render::project(h.antenna);
   fprintf(stderr,"%d %.3f %.3f %.4f %.4f %.4f %.4f %.6f\n",frame,p.x,p.y,h.blink,h.mouth,h.reach[0],h.reach[1],h.jointErr);
   if(fwrite(dst.data(),4,N,stdout)!=N)return 3;
 }
}
