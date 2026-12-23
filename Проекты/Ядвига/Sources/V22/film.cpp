#include "projection.hpp"
using namespace Mission;
Frame emitter(N),objectLayer(N),labels(N);
void sendFrame(const Frame& a){ if(fwrite(a.data(),4,N,stdout)!=N)throw runtime_error("output"); }
int main(int argc,char**argv){
 if(argc<3)return 1;
 int aa=atoi(argv[1]);string mode=argv[2];
 ifstream v("mouth.txt");
 for(auto&a:words)if(!(v>>a.open>>a.round>>a.wide))return 2;
 ifstream town("city.rgba");readat(town,sky,0);

 bool layers=mode=="layers",test=mode=="proof",fixed=mode=="fixed";
 ofstream io[6];
 string names[]={"sky","beam","actor","props","light","labels"};
 if(layers)for(int i=0;i<6;i++)io[i].open(names[i]+".rgba");
 vector<int> frames;
 if(argc>3){for(int n=3;n<argc;n++)frames.push_back(atoi(argv[n]));}
 else for(int n=0;n<432;n++)frames.push_back(n);
 for(int fi:frames){
   if(fi<0||fi>=432)return 3;
   frame=fi;float u=frame/24.f,t=38+u;timeSec=fixed?38.f:t;
   float a=fixed?1.f:s(18.31f,16.71f,18+u)+s(.07f,1.16f,u);
   float scale=.948f-.063f*a+.037f*bump(5.38,7.81,11.22,13.5,u)-.067f*s(15.5,16.67,u);
   if(fixed)scale=.85f;
   float pan=-54-357*a+119*s(15.41,16.62,u),py=16+9*a-21*s(15.68,16.59,u);
   init(scale,pan,py,aa);
   auto& bot=Render::hero;
   bot.build(t,false);finish(heroLayer);
   V lamp=project(bot.antenna),face=project(bot.head),pad=bot.pad;
   if(!isfinite(bot.jointErr)||bot.jointErr>.01f)return 4;
   props(objectLayer,u,aa);
   int overlap=0,left=W;
   for(int k=0;k<N;k++)if(heroLayer[k].a>30){
      overlap+=int(objectLayer[k].a>30);left=min(left,k%W);
   }
   fprintf(stderr,"%d %.3f %.3f %.3f %.3f %.4f %.4f %.7f %.3f %.3f %.3f %.3f %.3f %.3f %.3f %.3f %d %d %.2f %.4f %.4f %.4f %d\n",
     frame,face.x,face.y,pad.x,pad.y,bot.reach[0],bot.reach[1],bot.jointErr,bot.turn,bot.gx,bot.gy,bot.mouth,bot.tip.x,bot.tip.y,bot.wristP.x,bot.wristP.y,overlap,countNow,nearest,signOn(u),slotOn(u),mapOn(u),left);
   if(!fixed){city(rear,t);Chase::tracers(rear,t);cone(emitter,u,pad);}
   if(!fixed){lights(front,lamp,pad,u,scale,bot.mouth);readouts(labels,u);}
   Frame* lane[]={&rear,&emitter,&heroLayer,&objectLayer,&front,&labels};
   if(fixed)fill(pic.begin(),pic.end(),RGBA{13,151,92,255});else pic=sky;
   for(int i=0;i<6;i++){
      if(layers)save(io[i],*lane[i]);
      over(pic,*lane[i]);
   }
   if(test){
      sendFrame(pic);
      Frame alt=sky;over(alt,rear);over(alt,emitter);over(alt,objectLayer);over(alt,labels);sendFrame(alt);
      fill(alt.begin(),alt.end(),RGBA{22,161,123,255});over(alt,heroLayer);sendFrame(alt);
      over(alt,objectLayer);sendFrame(alt);
   }else sendFrame(pic);
 }
}
