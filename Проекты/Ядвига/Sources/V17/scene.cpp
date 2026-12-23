#include "call.hpp"
constexpr int bytes=N*4;
Frame icon(N),sky(N),bg(N),ui(N),heroLayer(N),rear(N),front(N),pic(N),interference(N);
void readat(ifstream& f,Frame& p,int i){
 f.seekg(1ll*bytes*i);f.read((char*)p.data(),bytes);if(!f)throw runtime_error("Missing frame "+to_string(i));
}
void blank(Frame& a){memset(a.data(),0,bytes);}
void save(ofstream& f,const Frame& p){if(!f.write((const char*)p.data(),bytes))throw runtime_error("Output failed");}
float noise(float x,float y){
 int a=floorf(x),b=floorf(y);float u=s(0,1,x-a),v=s(0,1,y-b);
 unsigned p=a+12541u*b;return mix(mix(rnd(p),rnd(p+1),u),mix(rnd(p+12541),rnd(p+12542),u),v);
}
void smoke(Frame& f,float x,float y,float wind,float rate,float size,float t){
 #pragma omp parallel for schedule(static,8)
 for(int j=0;j<min(H,int(y)+1);j++){
   float h=(y-j),q=h/size,k=t*rate;
   float u=x+wind*h+size*(.48f*sinf(q*.92f-k*.61f)+.33f*sin(q*2.07f-k));
   float width=size*.83f+.115f*h;
   for(int i=max(0,int(u-width*1.8f));i<min(W,int(u+width*1.8f));i++){
      float a=(i-u)/size,b=q-k;
      float z=noise(a*.78f+15,b*.83f);
      z=.57f*z+.26f*noise(a*1.8f+8,b*1.69f+.46f*t)+.17f*noise(a*4.2f,b*3.42f+.66f*t);
      float op=s(.06,.81,z+.19f-.64f*sq((i-u)/width))*s(0,42,h)*.57f;
      V color=mix(V(27,27,52),V(116,118,144),s(.43f,.93f,z));
      color+=V(194,51,11)*s(125,1,h);over(f[j*W+i],rgba(color,op));
   }
 }
}
struct Drone {V eye,engine[2];float scale;};
Drone machine(float x,float y,float k,float yaw,float bank,float tilt){
 using namespace Render;
 V p=unproject(x,y,-240);M m=ry(yaw)*rz(bank)*rx(tilt);float u=k*1.096f;
 auto pos=[&](V q){return p+m*(q*u);};
 auto add=[&](V q,V r,Mat color,float e=.7f,float a=0.f){
    part(pos(q),m*rz(a),r*u,color,e,.68f,0,24);
 };
 add({0,0,0},{95,61,68},DARK);add({0,13,-4},{99,52,65},MASK);
 add({0,2,49},{88,41,28},RUBBER,.55);
 add({0,3,69},{63,6,10},EYE,.54);
 add({0,41,49},{44,14,16},TRIM);
 add({0,-53,-2},{69,19,59},TRIM);
 Drone d;d.eye=project(pos({0,3,80}));d.scale=k;
 int n=0;
 for(float a:{-1.f,1.f}){
   add({a*89,-7,5},{31,21,27},TRIM);
   add({a*117,-4,4},{24,44,47},MASK,.49,-.24*a);
   add({a*123,9,-9},{26,39,44},DARK,.55,-.25*a);
   add({a*119,-43,3},{21,10,32},RUBBER);
   add({a*119,-50,4},{14,8,26},ENGINE);
   d.engine[n++]=project(pos({a*119,-59,4}));
   add({a*74,53,-18},{8,49,22},MASK,.34,-.37*a);
   add({a*43,15,73},{31,9,6},TRIM,.64,.31*a);
 }
 return d;
}
void city(Frame& f,float t){
 Render::init();Drone d[3]={
   machine(208+77*t,258+95*sinf(.54*t)+8*sinf(5*t),.48f+.031f*t,.73f+.21f*sinf(3*t),-.21f+.15f*cosf(t*2.9),.16f),
   machine(1810-49*t,427+118*cosf(.88*t)+13*sinf(4*t),.67f-.023f*t,-.56f+.49f*cosf(t*1.6f),.26f*cosf(2*t),.15f),
   machine(1390+64*t,285+32*sinf(3*t)-14*t,.34f,.86f,.17f*sinf(t*4),.09f)
 };
 Render::finish(f);
 #pragma omp parallel for
 for(int i=0;i<N;i++)if(f[i].a)f[i]=rgba(mix(rgb(f[i]),V(86,102,149),.24f),f[i].a/255.f);
 for(auto& b:d){
   glow(f,b.eye.x,b.eye.y,79*b.scale,13*b.scale,{255,49,14},.86);
   glow(f,b.eye.x,b.eye.y,131*b.scale,3*b.scale,{255,186,125},.78);
   for(auto p:b.engine){
     float u=b.scale*(.95f+.1f*sinf(t*27));
     glow(f,p.x,p.y+16*u,12*u,37*u,{255,82,21},.83);
     glow(f,p.x,p.y+5*u,7*u,20*u,{255,242,178},.88);
   }
 }
 // Far smoke and light only, behind the moving sentries.
 Frame haze(N);smoke(haze,156,563,.21,1.48,62,t);smoke(haze,1552,147,-.59,1.18,89,t);
 for(float x:{123.f,178.f}){
    float b=.61f+.16f*sin(9*t+x)+.17f*sinf(24*t);
    float y=x<150?553:610;
    glow(haze,x,y,94,71,V(255,84,7),.69*b);
    glow(haze,x,y-8,19,39*b,V(255,211,68),.91*b);
 }
 for(float at:{.47f,3.31f,3.55f,5.34f,6.84f}){
   bool r=(at==5.34f||at==3.55f||at==.47f);
   float u=t-at,amp=pulse(t,at,.12f),x=r?1558:351,y=r?290:602;
   glow(haze,x,y,289,157,{255,79,12},.48f*amp);
   glow(haze,x,y,400,4,{255,205,142},.77f*amp);
   glow(haze,x,y,63,66,{255,229,128},.93f*amp);
   if(u>0&&u<.84f)for(int i=0;i<47;i++){
      float angle=tau*rnd(i+62),v=60+252*rnd(i*9+4);
      glow(haze,x+cos(angle)*v*u,y+sin(angle)*v*u+181*u*u,2.1,2.7,{255,153,39},s(.84,.08,u));
   }
 }
 for(int i=0;i<86;i++){
   float age=fmodf(rnd(i+200)*2.7f+t,2.7f);
   glow(haze,145+42*sinf(i)+26*age+12*sinf(age*5+i),589-age*(74+66*rnd(i+209)),
    1.8f,2.2f,{255,170,52},bump(0,.25f,1.45f,2.7f,age));
 }
 over(haze,f);f.swap(haze);
}
void damage(Frame& layer,const Frame& orig,float power,int seed,float cut=0){
 blank(layer);if(power<.012f&&cut==0)return;
 #pragma omp parallel for
 for(int y=0;y<H;y++){
   int row=seed*173+y/27,block=seed*309+y/6;
   float w=rnd(row),u=rnd(block),v=rnd(122416+y+seed*H);
   float split=(2+30*power*power)*(.44f+u);
   float shift=power*(w<.30f?(rnd(row+50)-.5f)*377:4*sinf(.053f*y+seed));
   float off=(u<.16f?(rnd(block+121)-.5f)*220:0)*power;
   float alpha=sat(power*(.28f+.36f*v+1.28f*(w<.3f||u<.16f)));
   bool tear=(w<.14f&&u<.5f);
   for(int x=0;x<W;x++){
     int k=clamp(x+int(shift+off),0,W-1);
     V c(orig[y*W+max(0,k-int(split))].r,orig[y*W+k].g,orig[y*W+min(W-1,k+int(split))].b);
     if(tear&&rnd(x/110+block)>.57f)c=mix(c,seed%2?V(22,126,194):V(214,25,63),.52f);
     c+=white*(power*(.11f*(v-.47f)+.12f*(rnd(seed*N+y*W+x)-.5f)-(y%4==0?.15f:0)));
     auto &pixel=layer[y*W+x];pixel=rgba(c,alpha);
     if(cut>0)over(pixel,rgba(V(),cut));
   }
 }
}
int main(int argc,char**argv){
 bool layers=argc>1&&string(argv[1])=="layers";
 ifstream y("tail.rgba"),actor("actors.rgba"),town("city.rgba"),joint("joints.tsv");
 ofstream out("master.rgba"),g,c,h,r,f,a;
 if(layers){g.open("break.rgba");c.open("call.rgba");h.open("screen.rgba");r.open("rear.rgba");f.open("front.rgba");a.open("lock.rgba");}
 readat(actor,icon,0);readat(town,sky,0);field(bg);if(layers)save(h,bg);
 float A[181][8];for(auto &b:A)for(auto &z:b)if(!(joint>>z))return 2;
 for(int i=0;i<96;i++){
   readat(y,pic,i);float t=i/24.f;
   float q=.52*pulse(t,.94,.144)+.6*pulse(t,1.7,.105)+.32*pulse(t,1.975,.068)
          +.53*pulse(t,2.65,.21)+.45*pulse(t,3.14,.14)+.91*pulse(t,3.55,.18);
   damage(interference,pic,q,i,s(3.58,3.8,t));if(layers)save(g,interference);
   over(pic,interference);save(out,pic);
 }
 fill(pic.begin(),pic.end(),RGBA{0,0,0,255});
 for(int i=0;i<96;i++)save(out,pic);
 for(int i=0;i<96;i++){
    if(i<=72){
      pic=bg;blank(ui);call(ui,icon,i/24.f);over(pic,ui);
    }
    if(layers)save(c,ui);save(out,pic);
 }
 for(frame=0;frame<180;frame++){
    float t=timeSec=frame/24.f;
    readat(actor,heroLayer,frame+1);
    city(rear,t);if(layers)save(r,rear);pic=sky;over(pic,rear);
    over(pic,heroLayer);blank(front);
    float *p=A[frame+1];
    glow(front,p[1],p[2],59,59,{56,199,255},.22+.08*sinf(5*t)+.12*p[4]);
    glow(front,p[1]-5,p[2]-9,77,2.5,{145,235,255},.32f*p[4]);
    if(layers)save(f,front);over(pic,front);
    float tune=.81*s(.254f,-.018f,t)+.34*pulse(t,.277,.051);
    damage(interference,pic,tune,frame+331,s(.13,0,t)*.7f);
    if(layers)save(a,interference);
    over(pic,interference);save(out,pic);
 }
}
