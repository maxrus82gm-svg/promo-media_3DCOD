#include "projection.hpp"
using namespace Mission;
#include "magic.hpp"
#include "actors.hpp"
int main(int argc,char**argv){
 if(argc<3)return 1;
 int aa=atoi(argv[1]);bool layers=string(argv[2])=="layers";
 ifstream v("mouth.txt");
 for(auto&a:words)if(!(v>>a.open>>a.round>>a.wide))return 2;
 ifstream f("city.rgba"),d("day.rgba");readat(f,sky,0);readat(d,day,0);
 red_setup();good_setup();
 ofstream io[7];
 const char* streams[]={"town","air","story","magic","orbit","kvant","lighting"};
 if(layers)for(int i=0;i<7;i++)io[i].open(string(streams[i])+".rgba");
 vector<int> frames;
 if(argc>3){for(int n=3;n<argc;n++)frames.push_back(atoi(argv[n]));}
 else for(int n=0;n<960;n++)frames.push_back(n);
 for(int fi:frames){
   if(fi<0||fi>=960)return 3;
   frame=fi;sec=fi/24.f;timeSec=70.f+sec;
   for(Frame* a:{&rear,&redLayer,&kindLayer,&prop,&front,&fairy,&heroLayer,&lights25})blank(*a);
   skyline();
   if(fi<96)gateOpen(aa);
   if(fi>=96&&fi<282)breakFree(aa);
   if((fi>=344&&fi<678)||fi>=771)good((unsigned char*)prop.data(),fi);
   if(fi>=670&&fi<795)foal(aa);
   V facePt;
   if(fi>=400)facePt=robot25(aa);
   for(float c:{3.985f,11.725f,14.31f}){
      float amount=pulse(sec,c,.127);
      if(amount>.002){
         glow(lights25,960+(sec-c)*3281,472,1022,882,c<5?ice:white,.61*amount);
         glow(lights25,960+(sec-c)*3281,466,1657,29,white,.88*amount);
      }
   }
   if(sec>39.48){
       float k=s(39.48,39.958,sec);
       for(auto &p:lights25)over(p,rgba({3,12,28},k));
   }
   if(string(argv[2])=="matte"){
      fill(town.begin(),town.end(),RGBA{29,142,89,255});
      blank(front);blank(fairy);blank(rear);blank(lights25);
   }
   Frame* lane[]={&town,&rear,&prop,&front,&fairy,&heroLayer,&lights25};
   pic=town;
   int count[7]={};
   for(int i=0;i<7;i++){
      if(layers)save(io[i],*lane[i]);
      if(i>0)over(pic,*lane[i]);
      for(auto q:*lane[i])count[i]+=q.a>30;
   }
   auto &h=Render::hero;
   fprintf(stderr,"%d %.4f %.4f %.8f %.4f %.4f %.4f %.4f %d %d %d %d %d %d %d\n",fi,facePt.x,facePt.y,h.jointErr,h.gx,h.turn,h.mouth,h.blink,count[0],count[1],count[2],count[3],count[4],count[5],count[6]);
   if(fwrite(pic.data(),4,N,stdout)!=N)return 11;
 }
}
