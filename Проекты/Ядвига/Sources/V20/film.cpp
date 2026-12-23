#include "chase.hpp"
using namespace Chase;

Frame hunters(N), runner(N), lights(N), offair(N);
void transmit(float t){
    float a=t-7.5f;
    blank(offair);
    if(a>=1.5f)return;
    float lost=bump(.21f,.42f,.96f,1.41f,a);
    float broken=.83f*pulse(a,.13f,.073f)+.86f*pulse(a,.32f,.119f)
          +.9f*pulse(a,1.105f,.125f)+.39f*pulse(a,1.352f,.046f);
    damage(offair,pic,broken,frame+97);
    if(lost>.001f){
      float y=539+8*sinf(frame*5);
      float band=5+290*sq(1-lost);
      #pragma omp parallel for
      for(int j=0;j<H;j++){
        float amp=bell((y-j)/band);
        float r=rnd(j+61*frame);
        for(int i=0;i<W;i++){
          float q=rnd(i+517*j+18071*frame);
          V c=V(2,6,14)+V(12,27,35)*(.25f*q+.19f*r);
          float line=amp*(.05+.58*sq(rnd(i/111+frame)))*bell((i-960)/520.f)*(.35+.65*q);
          c+=V(55,137,199)*line;
          over(offair[j*W+i],rgba(c,lost));
        }
      }
    }
    if(a>.965&&a<1.41){
       float pos=H*s(.965,1.41,a);
       glow(offair,960,pos,942,8,{51,191,249},.3f);
    }
}
void writeRaw(const Frame& a,FILE* stream){
 if(fwrite(a.data(),4,N,stream)!=N)throw runtime_error("frame output failed");
}
int main(int argc,char**argv){
 if(argc<3)return 1;
 int aa=atoi(argv[1]);string mode=argv[2];
 ifstream ctrl("mouth.txt");
 for(auto& a:words)if(!(ctrl>>a.open>>a.round>>a.wide))return 2;
 ifstream town("city.rgba");readat(town,sky,0);
 vector<int> frames;
 if(mode=="poses"||mode=="proof"){
    for(int i=3;i<argc;i++)frames.push_back(atoi(argv[i]));
 }else for(int i=180;i<480;i++)frames.push_back(i);
 bool layer=mode=="layers";
 ofstream g,a,h,r,f,b;
 if(layer){g.open("sky.rgba");a.open("actor.rgba");h.open("hunters.rgba");
           r.open("runner.rgba");f.open("signal.rgba");b.open("front.rgba");}
 for(int fi:frames){
    if(fi<180||fi>=480)throw range_error("frame");
    frame=fi;float t=timeSec=frame/24.f;
    float wide=s(7.61,9.66,t),settle=s(14.7,19.8,t);
    float scale=1.022f-.182f*wide+.108f*settle;
    float pan=-52+159*wide-161*settle;
    float y=14+14*wide-12*settle+25*pulse(t,13.96,.23)+16*pulse(t,14.48,.25);
    Render::init(scale,pan,y,aa);
    auto& hero=Render::hero;
    hero.build(t,false);
    Render::finish(heroLayer);
    V bulb=project(hero.antenna),face=project(hero.head);
    float jerr=hero.jointErr;
    if(!isfinite(jerr)||jerr>.01)throw runtime_error("Elbow alignment");
    blank(front);
    glow(front,bulb.x,bulb.y,59*scale,59*scale,{56,199,255},.22+.08*sinf(5*t)+.12*hero.mouth);
    glow(front,bulb.x-5,bulb.y-9,77*scale,2.5f,{145,235,255},.32f*hero.mouth);
    if(t>=13.2f&&t<15.28f){
       for(int n=0;n<2;n++){
          auto v=pass(t,n);
          float intensity=bell((v.x-face.x)/445.f);
          glow(front,face.x+.4*(v.x-face.x),face.y-153,205,122,{255,28,68},.16*intensity);
       }
    }
    city(rear,t);
    tracers(rear,t);
    pursuit(hunters,t);
    scout(runner,t);
    pic=sky;
    over(pic,rear);
    if(layer)save(g,rear);
    over(pic,hunters);
    over(pic,heroLayer);
    over(pic,front);
    over(pic,runner);
    transmit(t);
    over(pic,offair);
    float veil=offair[N/2+960].a/255.f;
    fprintf(stderr,"%d %.2f %.2f %.2f %.2f %.5f %.5f %.7f %.3f %.3f %.3f %.3f %.3f\n",
        fi,face.x,face.y,bulb.x,bulb.y,hero.reach[0],hero.reach[1],jerr,hero.turn,hero.gx,hero.gy,hero.mouth,veil);
    if(layer){save(a,heroLayer);save(h,hunters);save(r,runner);save(b,front);save(f,offair);}
    if(mode=="proof"){
      writeRaw(pic,stdout);
      Frame alt=sky;over(alt,rear);over(alt,hunters);over(alt,runner);writeRaw(alt,stdout);
      fill(alt.begin(),alt.end(),RGBA{19,159,98,255});over(alt,heroLayer);writeRaw(alt,stdout);
      over(alt,front);over(alt,runner);writeRaw(alt,stdout);
      Frame rebuild=sky;
      for(Frame* l:{&rear,&hunters,&heroLayer,&front,&runner,&offair})over(rebuild,*l);
      if(memcmp(rebuild.data(),pic.data(),bytes))throw runtime_error("layer mismatch");
    }else writeRaw(pic,stdout);
 }
}
