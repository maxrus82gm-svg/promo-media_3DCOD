#include "projection.hpp"
using namespace Mission;
#include "shield.hpp"
Frame shots(N),shieldLayer(N),objectLayer(N),labels(N),routeLayer(N);
void sendFrame(const Frame& a){ if(fwrite(a.data(),4,N,stdout)!=N)throw runtime_error("output"); }
int main(int argc,char**argv){
 if(argc<3)return 1;
 int aa=atoi(argv[1]);string mode=argv[2];
 ifstream v("mouth.txt");
 for(auto&a:words)if(!(v>>a.open>>a.round>>a.wide))return 2;
 ifstream town("city.rgba");readat(town,sky,0);

 bool layers=mode=="layers",test=mode=="proof",fixed=mode=="fixed";
 ofstream io[7];
 string names[]={"sky","shots","shield","actor","light","route","labels"};
 if(layers)for(int i=0;i<7;i++)io[i].open(names[i]+".rgba");
 vector<int> frames;
 if(argc>3){for(int n=3;n<argc;n++)frames.push_back(atoi(argv[n]));}
 else for(int n=0;n<120;n++)frames.push_back(n);
 for(int fi:frames){
   if(fi<0||fi>=120)return 3;
   frame=fi;float u=frame/24.f,t=56+u;timeSec=fixed?56.f:t;
   float drop=bump(.478,.78,.89,1.42,u),escape=s(2.83,3.99,u);
   float scale=.818f+.105f*bump(.78,1.74,2.63,3.41,u);
   float pan=-292-48*drop+263*s(.8,1.62,u)+65*pulse(u,2.83,.145)-1700*escape;
   float py=4+174*drop+57*s(.85,1.21,u)+155*escape-28*pulse(u,2.87,.14)+12*pulse(u,2.35,.14);
   init(scale,pan,py,aa);
   auto& bot=Render::hero;
   bot.build(t,false);finish(heroLayer);
   V lamp=project(bot.antenna),face=project(bot.head),pad=bot.pad;
   if(!isfinite(bot.jointErr)||bot.jointErr>.01f)return 4;
   blank(routeLayer);blank(labels);
   if(!fixed){
      if(u<.875f){
         props(objectLayer,18+u,aa);cone(routeLayer,18+u,pad);readouts(labels,18+u);
         over(routeLayer,objectLayer);Guard::erase(routeLayer,u);Guard::erase(labels,u,false);
      }
      city(rear,t);
      Guard::hits(shots,shieldLayer,u);
      lights(front,lamp,pad,18+u,scale,bot.mouth);
   }
   int actorPixels=0,coverage=0,cells=0,routePixels=0,wrong=0,bolt=0;
   for(int k=0;k<N;k++){
      bool heroHere=heroLayer[k].a>30;
      actorPixels+=heroHere;
      coverage+=heroHere&&shieldLayer[k].a>30;
      cells+=shieldLayer[k].a>30;
      bolt+=shots[k].a>30;
      routePixels+=routeLayer[k].a>30;
      wrong+=heroHere&&(routeLayer[k].a>100||labels[k].a>100);
   }
   fprintf(stderr,"%d %.3f %.3f %.3f %.3f %.4f %.4f %.7f %.3f %.3f %.3f %.3f %.3f %d %d %d %d %d %d\n",
     frame,face.x,face.y,pad.x,pad.y,bot.reach[0],bot.reach[1],bot.jointErr,bot.turn,bot.gx,bot.gy,bot.mouth,bot.blink,actorPixels,cells,coverage,routePixels,wrong,bolt);
   Frame* lane[]={&rear,&shots,&shieldLayer,&heroLayer,&front,&routeLayer,&labels};
   if(fixed)fill(pic.begin(),pic.end(),RGBA{13,151,92,255});else pic=sky;
   for(int i=0;i<7;i++){
      if(layers)save(io[i],*lane[i]);
      over(pic,*lane[i]);
   }
   if(test){
      sendFrame(pic);
      Frame alt=sky;over(alt,rear);over(alt,shots);over(alt,shieldLayer);sendFrame(alt);
      fill(alt.begin(),alt.end(),RGBA{22,161,123,255});over(alt,heroLayer);sendFrame(alt);
      over(alt,routeLayer);over(alt,labels);sendFrame(alt);
   }else sendFrame(pic);
 }
}
