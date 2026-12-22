#pragma once
// Dissolving fragments live in V2 behind the actor. Locations are specified
// on the stationary rim of the suit. Each ember has its own birth and death.
struct SourceLine{P a,b;double side;};
const vector<SourceLine> emitter[4]={
 {{{765,436},{814,493},1},{{813,483},{819,596},1},{{549,441},{500,508},-1},{{845,750},{830,832},1}},
 {{{766,528},{830,600},1},{{836,608},{844,756},1},{{495,545},{430,640},-1},{{852,739},{873,879},1}},
 {{{749,493},{820,548},1},{{816,556},{803,662},1},{{803,653},{733,771},1}},
 {{{709,441},{758,502},1},{{746,514},{848,595},1},{{455,559},{469,654},-1},{{698,695},{772,787},1}}
};
struct Ember{P pos,dir;double span,opacity,rotation,heat,thickness;};
Ember release(int n,int edge,int i,double seconds){
 const auto &line=emitter[n][edge];
 int id=10000*n+317*edge+i+126;
 double lifetime=.63+.80*R(id*31+6);
 double time=seconds/lifetime+R(id*17);
 int seed=1727*int(floor(time))+id*3;
 double age=frac(time),B=R(seed+176),D=R(seed+79);
 P source=lerp(line.a,line.b,R(seed+23));
 double opacity=s(.01,.18,age)*s(.98,.54,age)*(.49+.49*R(seed+41));
 double size=(1.7+10.1*pow(R(seed+83),2.5))*s(0.,.14,age)*(1-.74*s(.6,1.,age));
 double spin=TAU*R(seed+33)+age*(1.6+3.8*D);
 auto motion=[&](double u){
   double k=(u-.08)*(61+117*B);
   return source+P{line.side*(k*(1.-.32*u)+sin(6.7*u+seed)*u*17.),
      -u*(23.+84.*D)-31.*u*u+sin(4.*u+seed)*u*17.};
 };
 P p=motion(age);
 double h=.6+.37*cos(9*age+seed);
 return {p,p-motion(age-.055),size,opacity,spin,h,.41+.56*abs(sin(spin))};
}
void ionWake(){
 int n=cam.id;if(n<0)return;
 P zero=cam.map({0,0});save(zero.x,zero.y,cam.roll,cam.scale);
 for(int j=0;j<(int)emitter[n].size();j++){
   auto edge=emitter[n][j];
   int amount=j<2?28:16;
   P source=lerp(edge.a,edge.b,.49+.25*sin(t*3+j));
   glow(source.x,source.y,84,0xff0034,.27+.1*sin(t*4+j));
   for(int i=0;i<amount;i++){
     auto v=release(n,j,i,local+.7);
     auto p=v.pos;double w=v.span,a=v.opacity;
     if(w<.2||a<.01||p.y<318)continue;
     double heat=v.heat;
     int c=blend(0xe20634,0xff9266,heat*.67);
     if(w>2.6)glow(p.x,p.y,w*(3.4+heat),Scarlet,a*(.13+.42*heat));
     if(i%5==0){
       line(p-v.dir*.96,p,1.18,0xff1334,.46*a);
       dot(p,.39*w,c,a);continue;
     }
     save(p.x,p.y,v.rotation,w);
     cairo_scale(cr,v.thickness,1.);
     box(-.56,-.56,1.12,1.12,c,a*.85);
     box(-.43,-.43,.86,.86,blend(0x3d041a,0xff082d,heat),a*.99);
     box(-.53,-.55,1.06,.14,blend(c,0xffded3,.52),a*heat);restore();
   }
 }
 restore();
}
// A continuous flame field, advected up the blade. Waves change with swing
// acceleration. Multiple scales break each flame up into curling filaments.
double sootNoise(double x,double y){
 int ix=int(floor(x)),iy=int(floor(y));double u=s(0,1,x-ix),v=s(0,1,y-iy);
 auto randAt=[](int i,int j){return R((unsigned)i*2417u+39089u*(unsigned)j);};
 return lerp(lerp(randAt(ix,iy),randAt(ix+1,iy),u),
             lerp(randAt(ix,iy+1),randAt(ix+1,iy+1),u),v);
}
Matted fireGas(double x,double y,double z,double charge){
 double width=bladeWidth(x);
 double d=abs(y)-width;
 if(x<16||x>642||d>153||d< -6)return {};
 double lift=(y>0?.93:.65)+.19*charge;
 double ax=x-z*103.;
 double flow=sootNoise(.029*ax,.028*d-z*1.8);
 double u=(x-.29*d+(flow-.5)*45.+10.*sin(d*.073+ax*.045-z*2.2));
 double h=d/lift;
 double thick=sootNoise(u*.026,h*.011-z*2.45+(y<0?41.:0.));
 double mid=sootNoise(u*.078,h*.036-z*5.16);
 double detail=sootNoise(u*.219,h*.098-z*9.7);
 double k=(.63*thick+.27*mid+.10*detail);
 double distance=max(0.,h+.57*max(0.,x-531.));
 double v=.47+k-1.08*pow(distance/133.,.79)-.003*max(0.,x-530.);
 double alpha=s(.37,.68,v)*s(15,59,x)*s(641,543,x);
 double haze=.28*G(distance/54.)*s(15,55,x)*s(630,500,x);
 if(alpha+haze<.003)return {};
 Col c=mix({153,4,31},{255,32,12},s(.35,.72,v));
 c=mix(c,{255,132,23},s(.66,.90,v));c=mix(c,{255,244,162},s(.87,1.18,v));
 double a=alpha+(1.-alpha)*haze;
 return {c*alpha+Col{255,18,31}*(a-alpha),a};
}
void flameField(){
 // Called after the Cairo pass has been flushed. Evaluate directly at
 // output resolution to keep the contour smooth on the fast strike.
 if(cam.id!=2)return;
 double charge=beat(13.28,.28);
 double a=-(weaponAngle+cam.roll+cam.swing),c=cos(a)/cam.scale,sn=sin(a)/cam.scale;
 P p=swordOrigin();
 #pragma omp parallel for num_threads(6)
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
   double x=(i-p.x)*c-(j-p.y)*sn,y=(j-p.y)*c+(i-p.x)*sn;
   if(x<16||x>642||abs(y)>187)continue;
   auto f=fireGas(x,y,local,charge);
   if(f.alpha>0)fx[j][i]=f.over(read(fx[j][i])).pixel();
 }
}
void swordAura(){
 weaponSpace();
 glow(260,0,401,0xff3207,.8,.39);glow(342,0,308,0xff0819,.58,.47);
 for(int i=0;i<92;i++){
   double u=frac(t*(1.05+.85*R(i))+R(i+163));
   double start=36+440*R(i+5531);
   double sign=R(i+32)<.6?1:-1;
   P a={start,sign*bladeWidth(start)};
   P k={35+109*R(91+i),sign*(61+127*R(i+9))};
   P p=a+k*u+P{14*sin(u*5.+i)*u,21.*sin(i+7*u)*u};
   double alpha=s(0,.24,u)*s(1,.44,u);
   line(p,p-k*(.009+.045*R(i+77)),.56+1.78*R(i*33+1),0xff993e,alpha);
   if(i%3==0)dot(p,1.16,0xffec99,alpha);
 }
 restore();
}
