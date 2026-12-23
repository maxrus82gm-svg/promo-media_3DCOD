#include "projection.hpp"
using namespace Mission;
#include "shield.hpp"
Frame emitter(N),objectLayer(N),labels(N),rounds(N),shield(N);
// A smaller streak crosses the far skyline well above the second impact.
// It goes right to left and exits the shot. No third impact on the shield.
void distant(Frame& f,int n){
   if(n<516||n>527)return;
   float a=(n-516)/11.f;
   V p=mix(V(1970,172,0),V(-390,44,0),a), tail=p+V(358,19.42f,0);
   Chase::beam(f,tail,p,10,{255,43,31},.60);
   Chase::beam(f,tail,p,3.6,{255,114,32},.95);
   Chase::beam(f,p+V(207,11,0),p,1.7,Guard::hot,.98);
   glow(f,p.x,p.y,44,25,{255,61,28},.71);
   glow(f,p.x,p.y,14,7,Guard::hot,.96);
}
void sendFrame(const Frame& a){ if(fwrite(a.data(),4,N,stdout)!=N)throw runtime_error("output"); }
int main(int argc,char**argv){
 if(argc<3)return 1;
 int aa=atoi(argv[1]);string mode=argv[2];
 ifstream v("mouth.txt");
 for(auto&a:words)if(!(v>>a.open>>a.round>>a.wide))return 2;
 ifstream town("city.rgba");readat(town,sky,0);

 bool layers=mode=="layers",test=mode=="proof",fixed=mode=="fixed";
 ofstream io[8];
 string names[]={"sky","shots","shield","beam","actor","props","light","labels"};
 if(layers)for(int i=0;i<8;i++)io[i].open(names[i]+".rgba");
 vector<int> frames;
 if(argc>3){for(int n=3;n<argc;n++)frames.push_back(atoi(argv[n]));}
 else for(int n=0;n<528;n++)frames.push_back(n);
 for(int fi:frames){
   if(fi<0||fi>=528)return 3;
   frame=fi;float u=frame/24.f,t=38+u;timeSec=fixed?38.f:t;
   float a=fixed?1.f:s(18.31f,16.71f,18+u)+s(.07f,1.16f,u);
   float scale=.948f-.063f*a+.037f*bump(5.38,7.81,11.22,13.5,u)-.067f*s(15.5,16.67,u);
   if(fixed)scale=.85f;
   float pan=-54-357*a+119*s(15.41,16.62,u),py=16+9*a-21*s(15.68,16.59,u);
   float q=(fi-416)/24.f;
   float dip=bump(.478,.78,.89,1.42,q),escape=s(2.83,3.99,q);
   // The viewpoint and city are locked. Only Kvant approaches the lens and retreats.
   if(!fixed)scale+=.105f*bump(.78,1.74,2.63,3.41,q);
   pan+=-48*dip+263*s(.8,1.62,q)+65*pulse(q,2.83,.145)-1700*escape;
   py+=174*dip+57*s(.85,1.21,q)+155*escape-28*pulse(q,2.87,.14)+12*pulse(q,2.35,.14);
   init(scale,pan,py,aa);
   auto& bot=Render::hero;
   bot.build(t,false);finish(heroLayer);
   V lamp=project(bot.antenna),face=project(bot.head),pad=bot.pad;
   if(!isfinite(bot.jointErr)||bot.jointErr>.01f)return 4;
   if(!fixed){
      city(rear,t); Chase::tracers(rear,t);
      Guard::hits(rounds,shield,q);
      distant(rounds,fi);
      lights(front,lamp,pad,u,scale,bot.mouth);
      if(q<.875f){
         props(objectLayer,u,aa);cone(emitter,u,pad);readouts(labels,u);
         Guard::erase(emitter,q,false);Guard::erase(objectLayer,q);Guard::erase(labels,q,false);
      }else{
         blank(emitter);blank(objectLayer);blank(labels);
      }
   }
   int overlap=0,left=W,silhouette=0,covered=0,cells=0,mapPixels=0,bolts=0,high=0;
   for(int k=0;k<N;k++){
      bool on=heroLayer[k].a>30;
      if(on){left=min(left,k%W);silhouette++;overlap+=int(objectLayer[k].a>30);}
      if(shield[k].a>30){cells++;covered+=on;}
      if(objectLayer[k].a>30)mapPixels++;
      if(rounds[k].a>30){bolts++;high+=(k/W<200);}
   }
   fprintf(stderr,"%d %.3f %.3f %.3f %.3f %.4f %.4f %.7f %.3f %.3f %.3f %.3f %.3f %.3f %.3f %.3f %d %d %.2f %.4f %.4f %.4f %d %.3f %d %d %d %d %d %d\n",
     frame,face.x,face.y,pad.x,pad.y,bot.reach[0],bot.reach[1],bot.jointErr,bot.turn,bot.gx,bot.gy,bot.mouth,bot.tip.x,bot.tip.y,bot.wristP.x,bot.wristP.y,overlap,countNow,nearest,signOn(u),slotOn(u),mapOn(u),left,bot.blink,silhouette,cells,covered,mapPixels,bolts,high);
   Frame* lane[]={&rear,&rounds,&shield,&emitter,&heroLayer,&objectLayer,&front,&labels};
   if(fixed)fill(pic.begin(),pic.end(),RGBA{13,151,92,255});else pic=sky;
   for(int i=0;i<8;i++){
      if(layers)save(io[i],*lane[i]);
      over(pic,*lane[i]);
   }
   if(test){
      sendFrame(pic);
      Frame alt=sky;over(alt,rear);over(alt,rounds);over(alt,shield);over(alt,emitter);over(alt,objectLayer);over(alt,labels);sendFrame(alt);
      fill(alt.begin(),alt.end(),RGBA{22,161,123,255});over(alt,heroLayer);sendFrame(alt);
      over(alt,objectLayer);sendFrame(alt);
   }else sendFrame(pic);
 }
}
