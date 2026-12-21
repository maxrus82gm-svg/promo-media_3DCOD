#pragma once
struct Texel{byte8 r,g,b;};
Texel skin[4][1024][1024],sheet[2048][2048];
void groom();void prepareHair();
void load(){
 FILE*f=fopen("all.rgb","rb");if(!f||fread(sheet,1,sizeof sheet,f)!=sizeof sheet)exit(20);fclose(f);
 f=fopen("a.rgb","rb");if(!f)exit(21);
 for(int j=0;j<1024;j++){
   if(j<998&&fread(skin[0][j],3,998,f)!=998)exit(22);
   for(int k=1;k<4;k++)memcpy(skin[k][j],sheet[j+(k!=2)*1024]+(k==1)*1024,3072);
 }
 fclose(f);f=fopen("controls.dat","r");if(!f)exit(23);
 for(auto& v:keys)if(fscanf(f,"%lf %lf %lf %lf %lf %lf",&v.jaw,&v.width,&v.round,&v.tuck,&v.smile,&v.amp)!=6)exit(24);
 fclose(f);groom();prepareHair();
}
inline Col sample(int id,double x,double y){
 int i=x,j=y;double a=x-i,b=y-j;
 auto grab=[](Texel v){return Col{double(v.r),double(v.g),double(v.b)};};
 auto p=skin[id][j]+i;
 return mix(mix(grab(p[0]),grab(p[1]),a),mix(grab(p[L]),grab(p[L+1]),a),b);
}
struct Face{
 P lips,le,re,pivot;double angle,lipwidth,left,right,low,eyeangle;
};
const Face faces[]={
 {{571,381},{517,317},{605,297},{579,410},.047,16,392,778,415,-.205},
 {{555,428},{459,381},{586,321},{565,470},-.417,34,343,800,481,-.355},
 {{580,474},{493,411},{604,370},{582,510},-.426,35,366,794,513,-.296},
 {{607,383},{550,299},{653,298},{602,437},.021,29,377,863,445,-.046}};
#include "plates.hpp"
#include "rig.hpp"
#include "finish.hpp"
#include "dynamics.hpp"
double laughter(){
 return cut==12?e(24.48,24.74):0.;
}
struct Morph{P uv;double eye=0,shade=0;};
Morph expression(P p,int n){
 auto& h=faces[n];Morph m{p};
 double l=cos(h.angle),r=sin(h.angle);
 P d=p-h.lips;
 double x=d.x*l+d.y*r,y=d.y*l-d.x*r;
 double hardstop=s(h.low-(n==1?7:3),h.low-19,p.y);
 if(n==0)hardstop*=s(414,402,p.y+max(0.,(p.x-570)*.27));
 if(abs(x)<86&&abs(y)<83&&hardstop>0){
  double breadth=G(x/(n==0?36.:53.));
  double dd=vo.jaw*(n==0?6.2:8.3)*s(-4.,21.,y)*breadth*hardstop;
  m.uv.y-=dd;m.uv.x+=dd*r*.36;
  double smirk=cam.grin*e(.05,.52)*hardstop;
  m.uv.y+=smirk*(n==0?4.4:3.6)*G((y+2)/18.)*G((x-h.lipwidth)/13.);
  m.uv.x-=smirk*2.6*G((y-4)/13.)*G((x-h.lipwidth)/14.);
 }
 // Separate cheek lift, with an asymmetrical smirk above.
 double joy=laughter(),lift=joy*(.43+.57*vo.jaw);
 P ml=rot(p-h.lips,-h.angle);
 double cheek=G((abs(ml.x)-41)/25.)*G((ml.y+23)/20.);
 m.uv.y+=(3.0*lift+.62*cam.grin)*cheek;
 m.uv.x-=(ml.x>0?1.:-1.)*1.7*lift*cheek;
 bool right=p.x>(h.le.x+h.re.x)*.5;P center=right?h.re:h.le;
 P z=rot(p-center,-h.eyeangle);
 double w=right?(n==1?35:32):n==1?30:24;
 if(abs(z.x)<w+28&&abs(z.y)<83){
  double mask=s(w+22,w*.60,abs(z.x));
  double browLift=cam.brow*(right?1.:-.43)+2.2*vo.amp;
  m.uv.y-=mask*G((z.y+30)/15.)*browLift*e(.05,.38);
  if(n!=1||right){
    double b=cam.blink*s(1.12,.8,abs(z.x)/w);
    double wt=G(z.x/(w*.93))*G(z.y/14.)*(1.-b);
    double squeeze=(1.75*joy+1.65*lift)*mask*(1.-b);
    m.uv.y+=squeeze*(G((z.y-9)/10.)-.38*G((z.y+9)/8.));
    m.uv.x-=cam.gx*wt;m.uv.y-=cam.gy*wt;
    double v=z.x/w,edge=12*(1-v*v)+2;
    if(n==3)edge-=4;
    double line=lerp(-22+8*v*v,edge,b);
    m.eye=s(.04,.74,b)*s(line+3,line-.2,z.y)*s(-29,-13,z.y)*s(1.09,.82,abs(v));
    m.shade=(.91*G((z.y-line)/2.35)+.25*G((z.y-line+4)/4))*s(.01,.68,b)*s(1.13,.86,abs(v));
  }
 }
 return m;
}
// The lip contours have their own local axes. Interior surfaces are drawn
// behind the two lips. The projected jaw never drives the jacket.
Col mouth(Col q,P p,int n){
 const auto &h=faces[n];P d=rot(p-h.lips,-h.angle);
 if(abs(d.x)>58||abs(d.y)>40)return q;
 double k=n==0?e(.025,.20):1.;
 if(k<=0)return q;
 double open=min(1.24,vo.jaw),smile=cam.grin;
 if(n>=2){
  double base=n==2?13:19,width=n==2?36:31;
  double u=d.x/width,lip=1.-min(1.,u*u);
  double a=s(1.30,.88,abs(u))*s(37,23,abs(d.y));
  if(a<.001)return q;
  double scaleX=clamp(.80+.22*vo.width-.20*vo.round+.055*open,.66,1.1);
  double wide=lerp(1.,scaleX,s(1.24,.82,abs(u))*s(38,22,abs(d.y)));
  double v=d.y-(n==2?-.4:1.);
  double r=.13+min(1.,open)*.82;
  if(n==2)r=.19+.84*open;
  double y=abs(v)<r*base?v/r:copysign(base+(abs(v)-r*base)*(.81+.19*r),v);
  y=lerp(v,y,s(37.,12.,abs(v)));
  P z=rot({d.x/wide,y+(n==2?-.4:1.)},h.angle)+h.lips;
  Col tex=sample(n,z.x,z.y);
  tex=mix(tex,{61,16,22},s(.19,.01,open)*G(v/2.8)*lip);
  return mix(q,tex,a);
 }
 double joy=laughter();
 double m=n==0?.9:1.03;
 double width=h.lipwidth*(.81+.21*vo.width-.21*vo.round+.136*smile+.112*open);
 width+=n==0?1.8+2.25*smile+5.1*joy:0;
 double x=d.x,y=d.y,u=x/width,curv=max(0.,1.-u*u);
 double seam=n==0?-1.35+1.5*u*u:-.8-1.6*u*u;
 seam-=smile*(n==0?4.5:1.55)*u*u+joy*(1.6+1.3*open)*u*u;
 seam-=n==0?.94*smile*u:0.;
 double gap=(n==0?11.9+4.2*joy:13.7)*open*pow(curv,.73);
 double top=seam-gap*.40,lower=seam+gap*.60;
 double al=s(width+1.8,width-.4,abs(x));
 double tuck=vo.tuck;
 if(abs(x)<width+6){
   double shade=G((y-lower-6)/4)*curv;
   q=mix(q,{75,32,30},.19*shade);
   double plump=pow(curv,.6)*m;
   double cup=(3.+1.35*G((abs(u)-.25)/.18))*plump;
   double up=s(top-cup-2,top-cup+1,y)*s(top+1.3,top-.78,y);
   double lo=s(lower-1.,lower+.87,y)*s(lower+6.3*plump+1,lower+3.5*plump,y);
   q=mix(q,{100,38,43},.70*up*al);
   q=mix(q,{164,83,81},lo*al*.63*(1-.24*tuck));
   q=q+Col{40,26,21}*(G((y-lower-2.4)/.93)*G((u-.12)/.42)*lo);
   double fill=s(top-1.,top+.45,y)*s(lower+1.0,lower-.28,y)*al;
   Col inside={38,8,16};double j=(y-top)/max(.2,gap);
   inside=mix(inside,{155,52,67},.88*G((j-1.04)/.41)*G((u-.09)/.69));
   double teeth=s(.20,.42,gap)*s(.42+.085*smile+.40*tuck,.18+.05*smile,j)*s(1.02,.58,abs(u));
   Col enamel=mix({173,128,113},{245,206,184},s(.0,.25,j));
   enamel=enamel*(.93-.18*abs(u)-.037*G((frac(x*.173+.5)-.5)/.062));
   inside=mix(inside,enamel,teeth*s(1.3,5.5,gap));
   q=mix(q,inside,fill);
   q=mix(q,{40,7,15},.77*G((y-top)/.88)*al);
   q=mix(q,{82,21,26},.36*G((y-lower)/1.05)*al);
 }
 return q;
}
void character(){
 int n=cam.id;if(n<0)return;
 double seam=e(0,.76);
 auto h=faces[n];headMesh(n);throat.setup(n);
 double shine=beat(1.22,.27)+beat(3.46,.18)+beat(8.85,.16)+beat(13.25,.17)+beat(17.19,.45)+beat(24.94,.9);
 double mag=.54+.12*cos(t*6.2)+.22*shine;
 double ratio=1./cam.scale,c=cos(cam.roll),sn=sin(cam.roll);
 #pragma omp parallel for num_threads(7) schedule(dynamic,16)
 for(int j=0;j<H;j++){
  for(int i=0;i<W;i++){
   double dx=(i-cam.focus.x)*ratio,dy=(j-cam.focus.y)*ratio;
   P base={cam.eye.x+c*dx+sn*dy,cam.eye.y+c*dy-sn*dx};
   if(base.x< -170||base.x>1140||base.y< -175||base.y>1110)continue;
   P p=base;
   Matted actor;
   bool onHead=false;double coverage=0;
   if(base.y<600&&base.x>123){
     P coord=headUV(base);
     auto top=skalp[n].at(coord);
     if(top.alpha>.002){
       onHead=true;p=coord;coverage=top.alpha;
       actor=top.alpha>.999?top:top.over(underHead(base,n));
     }
   }
   if(!onHead)actor=underHead(base,n);
   // Match V04's exit key at the splice. Dissolve only the old white
   // matte over the first four frames, before her cue to look up.
   if(!onHead&&frame<5&&base.x<387&&base.x>1&&base.x<995&&base.y>1&&base.y<995){
     Col c0=sample(0,base.x,base.y);
     double a0=s(247,167,min({c0.r,c0.g,c0.b})),k=s(0,4,frame);
     actor=actor*k+Matted{c0*a0,a0}*(1-k);
   }
   double a=actor.alpha;if(a<.008)continue;
   Morph mo{p};
   bool face=onHead&&abs(p.x-h.lips.x)<165&&p.y>h.lips.y-176&&p.y<h.lips.y+58;
   Col q=actor.col*(1/a);
   if(face){
     mo=expression(p,n);
     double shift=abs(mo.uv.x-p.x)+abs(mo.uv.y-p.y);
     if(shift>.002)q=mix(q,sample(n,mo.uv.x,mo.uv.y),s(.002,.07,shift)*s(.89,1.,coverage));
   }
   double lo=min({q.r,q.g,q.b});
   if(face){
     q=mouth(q,mo.uv,n);
     P lid=p-(p.x>(h.le.x+h.re.x)*.5?h.re:h.le);
     q=mix(q,(n==0?Col{150,85,72}:Col{155,93,84})*(.75+.22*G(lid.x/21.)+.079*sin(lid.y*.24)),mo.eye);
     q=mix(q,{35,9,13},mo.shade);
   }
   double red=max(0.,q.r-max(q.b,q.g)),rim=s(73,203,lo);
   Col original=q;
   if(n==0){
     Col seamcol=q+Col{.47,.04,.045}*red;
     seamcol=mix(seamcol,{255,35,57},.53*rim);
     if(p.x<470&&p.y>80&&p.y<667)seamcol=seamcol+Col{100,18,18}*(G((j-232-fmod((479/24.+t)*552,718))/14.)*(1.-e(0,.15)*s(400,470,p.x)));
     for(P b:{P{518,317},P{606,301}})seamcol=seamcol+Col{114,6,15}*exp(-.67*(sq((p.x-b.x)/22)+sq((p.y-b.y)/12)));
     original=seamcol;
   }
   // No rectangular lighting mask on the cheeks or hair.
   double headLight=max(s(0.,.92,coverage),s(539.,592.,base.x)*s(720.,688.,base.x)*s(throat.interp(throat.base,clamp(base.x,535.,708.))+3.,throat.interp(throat.base,clamp(base.x,535.,708.))-4.,base.y));
   double em=s(20,120,red);
   double warm=G((p.x-(n==0?395.:262.))/277);
   double hair=s(h.lips.y+21,h.lips.y-96,p.y);
   double vign=s(.06,.91,a);
   q=q*(.91+.15*warm);
   q=q+Col{67,7,3}*(em*(.77+.24*sin(6*t+p.y*.044))*lerp(1.,.24+.54*s(63,137,red),headLight))+Col{59,2,11}*(warm*(.37+.65*shine)*(.35+lo/180.)*lerp(1.,.64,headLight));
   double edge=max(1.-vign,s(92.,205.,lo)*(.21+.79*hair));
   Col tint=mix({255,56,53},{77,202,253},s(h.lips.x-114,h.lips.x+248,p.x));
   q=mix(q,tint,lerp(.54,.063,headLight)*edge);
   q=q+Col{2.,17.,36.}*(s(h.lips.x+10,h.lips.x+340,p.x)*(.5+lo/155.)*lerp(1.,.58,headLight));
   if(face){
    double flush=G((abs(p.x-h.lips.x)-45)/31.)*G((p.y-h.lips.y+25)/17.);
    q=q+Col{13,4,4}*(flush*(.32+.39*cam.grin+.4*laughter()*vo.jaw));
    for(P b:{h.le,h.re}){
     if(n==1&&b.x<500)continue;
     double x=p.x-b.x-cam.gx*.89,y=p.y-b.y-cam.gy;
     double hot=G(x/23)*G(y/13)*(1.-cam.blink);
     double visible=(1.-cam.blink)*s(37.,102.,red);
     q=q+Col{42,4,5}*(hot*(.31+.41*shine));
     // A moving ruby iris, pupil and fixed softbox reflection. Preserve
     // the dark upper rim of the existing eye in each view.
     double r=hypot(x,y*1.10),rad=n==0?4.4:5.1;
     double pupil=s(rad+1.7,rad-.6,r)*visible;
     q=mix(q,{41,4,12},pupil*.82);
     q=q+Col{199,173,153}*(visible*G((x+3.4+.24*cam.gx)/1.55)*G((y+2.8+.31*cam.gy)/1.45));
     q=q+Col{51,16,10}*(visible*G((r-8)/3.5)*G((y-4)/4.)*(.53+shine));
    }
   }
   if(n==0&&!onHead&&p.x<478&&p.y<706&&p.y>40){
     q=q+Col{103,19,17}*(G((p.y-56-fmod(t*286,638))/14.)*s(470,407,p.x));
     q=q+Col{145,63,43}*(s(478,411,p.x)*beat(8.85,.111)*G((p.x-440)/119)*G((p.y-540)/121));
   }
   if(n==0&&!onHead)q=mix(original,q,max(seam,headLight));
   if(n==1)q=q+Col{109,15,2}*(G((p.x-191)/202)*G((p.y-545)/116)*mag);
   hero[j][i]={(byte8)lim(q.b*a),(byte8)lim(q.g*a),(byte8)lim(q.r*a),(byte8)lim(a*255)};
  }
 }
 animateHair(n);
}
// Two independent exposure samples inside each 24p output frame.
// The film timing is preserved. The camera and set stay on their own clocks.
void performActor(bool fixedCamera=false){
 if(cam.id<0)return;
 static Frame first;
 Pose ref=cam;
 auto one=[&](double phase){
   pose(phase);
   if(fixedCamera){
     cam.eye=ref.eye;cam.focus=ref.focus;cam.roll=ref.roll;cam.scale=ref.scale;
   }
   hero.clear();character();
 };
 // Use a shorter exposure for the fast sword strike and throw.
 double shutter=cam.id>=2?.105:.25;
 one(-shutter);first=hero;one(shutter);
 #pragma omp parallel for num_threads(6)
 for(int y=0;y<H;y++)for(int i=0;i<W;i++){
   auto a=first[y][i],&b=hero[y][i];
   b.b=(a.b+b.b+1)>>1;b.g=(a.g+b.g+1)>>1;
   b.r=(a.r+b.r+1)>>1;b.a=(a.a+b.a+1)>>1;
 }
 pose();cam=ref;head.setup(cam.id);throat.setup(cam.id);
}
