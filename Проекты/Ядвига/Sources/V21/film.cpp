#include "projection.hpp"
using namespace Mission;
Frame emitter(N),objectLayer(N),red(N);
void sendFrame(const Frame& a){ if(fwrite(a.data(),4,N,stdout)!=N)throw runtime_error("output"); }
int main(int argc,char**argv){
 if(argc<3)return 1;
 int aa=atoi(argv[1]);string mode=argv[2];
 ifstream v("mouth.txt");
 for(auto&a:words)if(!(v>>a.open>>a.round>>a.wide))return 2;
 ifstream town("city.rgba");readat(town,sky,0);
 makeEarth();
 bool layers=mode=="layers",test=mode=="proof",fixed=mode=="fixed";
 ofstream io[6];
 string names[]={"sky","beam","actor","props","light","red"};
 if(layers)for(int i=0;i<6;i++)io[i].open(names[i]+".rgba");
 vector<int> frames;
 if(argc>3){for(int n=3;n<argc;n++)frames.push_back(atoi(argv[n]));}
 else for(int n=0;n<432;n++)frames.push_back(n);
 for(int fi:frames){
   if(fi<0||fi>=432)return 3;
   frame=fi;float u=frame/24.f,t=20+u;timeSec=fixed?20.f:t;
   float a=fixed?1.f:bump(.05f,1.61f,16.71f,18.31f,u);
   float scale=.948f-.055f*a+.042f*bump(3.67,7,8.3,10.82,u);
   if(fixed)scale=.85f;
   float pan=-54-357*a,py=16+9*a;
   init(scale,pan,py,aa);
   auto& bot=Render::hero;
   bot.build(t,false);finish(heroLayer);
   V lamp=project(bot.antenna),face=project(bot.head),pad=bot.pad;
   if(!isfinite(bot.jointErr)||bot.jointErr>.01f)return 4;
   props(objectLayer,u,aa);
   int overlap=0;
   for(int k=0;k<N;k++)overlap+=int(heroLayer[k].a>30&&objectLayer[k].a>30);
   fprintf(stderr,"%d %.3f %.3f %.3f %.3f %.4f %.4f %.7f %.3f %.3f %.3f %.3f %.3f %.3f %.3f %.3f %d\n",
     frame,face.x,face.y,pad.x,pad.y,bot.reach[0],bot.reach[1],bot.jointErr,bot.turn,bot.gx,bot.gy,bot.mouth,bot.tip.x,bot.tip.y,bot.wristP.x,bot.wristP.y,overlap);
   if(!fixed){city(rear,t);Chase::tracers(rear,t);cone(emitter,u,pad);}
   if(!fixed){lights(front,lamp,pad,u,scale,bot.mouth);intrusion(red,u);}
   Frame* lane[]={&rear,&emitter,&heroLayer,&objectLayer,&front,&red};
   if(fixed)fill(pic.begin(),pic.end(),RGBA{13,151,92,255});else pic=sky;
   for(int i=0;i<6;i++){
      if(layers)save(io[i],*lane[i]);
      over(pic,*lane[i]);
   }
   if(test){
      sendFrame(pic);
      Frame alt=sky;over(alt,rear);over(alt,emitter);over(alt,objectLayer);over(alt,red);sendFrame(alt);
      fill(alt.begin(),alt.end(),RGBA{22,161,123,255});over(alt,heroLayer);sendFrame(alt);
      over(alt,objectLayer);sendFrame(alt);
   }else sendFrame(pic);
 }
}
