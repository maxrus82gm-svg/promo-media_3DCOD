#pragma once
struct Texel{byte8 r,g,b;};
Texel skin[4][1024][1024],sheet[2048][2048];
void load(){
 FILE*f=fopen("all.rgb","rb");if(!f||fread(sheet,1,sizeof sheet,f)!=sizeof sheet)exit(20);fclose(f);
 f=fopen("a.rgb","rb");if(!f)exit(21);
 for(int j=0;j<1024;j++){
   if(j<998&&fread(skin[0][j],3,998,f)!=998)exit(22);
   for(int k=1;k<4;k++)memcpy(skin[k][j],sheet[j+(k!=2)*1024]+(k==1)*1024,3072);
 }
 fclose(f);f=fopen("controls.dat","r");if(!f)exit(23);
 for(auto& v:keys)if(fscanf(f,"%lf %lf %lf %lf %lf %lf",&v.jaw,&v.width,&v.round,&v.tuck,&v.smile,&v.amp)!=6)exit(24);
 fclose(f);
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
P handCenter(int id){
 return id==0?P{626,630}:id==1?P{374,812}:id==2?P{587,730}:P{494,440};
}
P placeProp(P pt){
 if(cam.id<0)return {};
 P k=handCenter(cam.id);return cam.map(k+rot(pt-k,cam.swing));
}
P wedge(int n,P p){
 P k=handCenter(n);
 if(n==0&&p.y>456&&p.y<717&&p.x>455&&p.x<800){
   double a=s(776,516,p.x)*s(461,548,p.y)*s(709,633,p.y)*s(455,483,p.x);
   p=k+rot(p-k,-cam.swing*a);
 }else if(n==1&&p.x<465&&p.y>395){
   double a=s(431,273,p.x)*s(395,535,p.y);
   p=k+rot(p-k,-cam.swing*a);
 }else if(n==2&&p.x<599){
   double a=s(536,287,p.x)*s(995,780,p.y);
   if(p.x>284&&p.y<560)a*=s(419,544,p.y);
   p=k+rot(p-k,-cam.swing*a);
 }else if(n==3&&p.x<559){
   double a=s(561,334,p.x)*s(50,198,p.y)*s(647,499,p.y);
   p=k+rot(p-k,-cam.swing*a);
 }
 return p;
}
bool fixedSuit(int n,P p){
 if(n==0)return p.y>=min(418.,405.-clamp((p.x-603)*.357,-13.,32.));
 if(n==1)return p.y>=min(482.,472.-clamp((p.x-603)*.301,-10.,33.));
 if(n==2)return p.y>=min(515.,505.-clamp((p.x-608)*.56,-10.,50.));
 return p.y>=min(445.,435.-clamp((601-p.x)*.5,-10.,71.));
}
double headWeight(int n,P p){
 const auto &h=faces[n];
 double chin=h.low;
 if(n==0)chin=419.+clamp((570-p.x)*.31,-46.,8.);
 if(n==1)chin+=clamp((571-p.x)*.27,-35.,74.);
 if(n==2)chin-=clamp((p.x-592)*.47,0.,48.);
 if(n==3)chin-=clamp((608-p.x)*.49,0.,72.);
 if(fixedSuit(n,p))return 0;
 double a=s(chin,chin-(n==0?60:61),p.y);
 if(n==0)a*=s(327,427,p.x);
 if(n==1)a*=s(298,392,p.x);
 if(n==2)a*=s(260,426,p.x);
 if(n==3)a*=s(312,430,p.x);
 return a;
}
P skull(int n,P p){
 const auto &h=faces[n];
 double f=headWeight(n,p);if(f<=0)return p;
 P q=p-h.pivot;
 double x=q.x,y=q.y;
 double k=s(75,210,abs(x))+.18*s(-179,-270,y);
 double lag=.24*k*sin(.7+6*t)*e(0,.65);
 double angle=cam.tilt*f*(1-.17*k)+lag*.072*f;
 q=rot(q,-angle);
 double u=sat(1.-sq(x/206.)-sq((y+86)/206.));
 q.x-=f*(cam.yaw*u+cam.wind*k*(.8+.50*sin(.034*p.y+t*3.61)));
 q.y-=f*(cam.nod*(.77+.23*u)+k*cam.wind*.46*cos(t*7+p.x*.03));
 // Bound the displacement gradient at the base of the skull. No fold at the jaw.
 double v=q.y-y;
 q.y=y+v*(.85/(1.+.0009*v*v));
 return q+h.pivot;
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
 bool right=p.x>(h.le.x+h.re.x)*.5;P center=right?h.re:h.le;
 P z=rot(p-center,-h.eyeangle);
 double w=right?(n==1?35:32):n==1?30:24;
 if(abs(z.x)<w+28&&abs(z.y)<83){
  double mask=s(w+22,w*.60,abs(z.x));
  double lift=cam.brow*(right?1.:-.43)+2.2*vo.amp;
  m.uv.y-=mask*G((z.y+30)/15.)*lift*e(.05,.38);
  if(n!=1||right){
    double b=cam.blink*s(1.12,.8,abs(z.x)/w);
    double wt=G(z.x/(w*.86))*G(z.y/14.)*(1.-b);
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
 double m=n==0?.81:1.06;
 double width=h.lipwidth*(.81+.21*vo.width-.21*vo.round+.136*smile+.112*open);
 double x=d.x,y=d.y,u=x/width,curv=max(0.,1.-u*u);
 double seam=n==0?-1.35+1.5*u*u:-.8-1.6*u*u;
 seam-=smile*(n==0?3.75:1.55)*u*u;
 double gap=(n==0?10.2:13.7)*open*pow(curv,.76);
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
   Col inside={44,10,22};double j=(y-top)/max(.2,gap);
   inside=mix(inside,{155,52,67},.88*G((j-1.04)/.41)*G((u-.09)/.69));
   double teeth=s(.20,.42,gap)*s(.39+.093*smile+.40*tuck,.18+.05*smile,j)*s(.97,.52,abs(u));
   Col enamel=mix({173,128,113},{245,206,184},s(.0,.25,j));
   enamel=enamel*(.93-.18*abs(u)-.14*G((frac(x*.173+.5)-.5)/.062));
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
 auto h=faces[n];
 double shine=beat(1.22,.27)+beat(3.46,.18)+beat(8.85,.16)+beat(13.25,.17)+beat(17.19,.45)+beat(24.94,.9);
 double mag=.54+.12*cos(t*6.2)+.22*shine;
 double ratio=1./cam.scale,c=cos(cam.roll),sn=sin(cam.roll);
 #pragma omp parallel for num_threads(7) schedule(dynamic,16)
 for(int j=0;j<H;j++){
  for(int i=0;i<W;i++){
   double dx=(i-cam.focus.x)*ratio,dy=(j-cam.focus.y)*ratio;
   P base={cam.eye.x+c*dx+sn*dy,cam.eye.y+c*dy-sn*dx};
   if(base.x< -170||base.x>1140||base.y< -175||base.y>1110)continue;
   P p=skull(n,wedge(n,base));
   if(p.x<1||p.x>(n==0?995:1019)||p.y<1||p.y>(n==0?995:1010))continue;
   if(n==1&&p.y<565&&p.x<(p.y<269?193:290))continue;
   if(n==1&&p.x<316&&p.y>=565&&p.y<580&&p.x>154)continue;
   if(n==3&&p.x<270&&p.y<442){
     double b=263.-.96*max(0.,p.y-338.);
     if(p.y<285 || (p.y<401&&p.x<b&&sq((p.x-211)/25)+sq((p.y-416)/18)>1) || p.x<185)continue;
   }
   Morph mo{p};bool face=!fixedSuit(n,base)&&abs(p.x-h.lips.x)<188&&p.y>h.lips.y-205&&p.y<h.lips.y+60;
   if(face)mo=expression(p,n);
   Col q=sample(n,mo.uv.x,mo.uv.y);
   double lo=min({q.r,q.g,q.b}),a=s(247.,167.,lo);
   if(a<.003)continue;
   if(n==1&&p.x<353&&p.y<565&&q.r>q.g*1.63&&q.g<127)continue;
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
     if(p.x<470&&p.y>80&&p.y<667)seamcol=seamcol+Col{100,18,18}*G((j-232-fmod((479/24.+t)*552,718))/14.);
     for(P b:{P{518,317},P{606,301}})seamcol=seamcol+Col{114,6,15}*exp(-.67*(sq((p.x-b.x)/22)+sq((p.y-b.y)/12)));
     original=seamcol;
   }
   double em=s(20,120,red);
   double warm=G((p.x-(n==0?395.:262.))/277);
   double hair=s(h.lips.y+21,h.lips.y-96,p.y);
   double vign=s(.06,.91,a);
   q=q*(.91+.15*warm);
   q=q+Col{67,7,3}*(em*(.77+.24*sin(6*t+p.y*.044))*(face?.24+.61*s(61,88,red):1.))+Col{59,2,11}*(warm*(.37+.65*shine)*(.35+lo/180.));
   double edge=max(1.-vign,s(92.,205.,lo)*(.21+.79*hair));
   Col tint=mix({255,56,53},{77,202,253},s(h.lips.x-114,h.lips.x+248,p.x));
   q=mix(q,tint,.65*edge);
   q=q+Col{2.,17.,36.}*(s(h.lips.x+10,h.lips.x+340,p.x)*(.5+lo/155.));
   if(face){
    for(P b:{h.le,h.re}){
     if(n==1&&b.x<500)continue;
     double x=p.x-b.x-cam.gx*.89,y=p.y-b.y-cam.gy;
     double hot=G(x/23)*G(y/13)*(1.-cam.blink);
     q=q+Col{57,4,5}*(hot*(.34+.75*shine))+Col{127,59,21}*(G(x/8.7)*G(y/5.)*shine*(1.-cam.blink));
    }
   }
   if(n==0&&p.x<478&&p.y<706&&p.y>40){
     q=q+Col{103,19,17}*G((p.y-56-fmod(t*286,638))/14.);
     q=q+Col{145,63,43}*(beat(8.85,.111)*G((p.x-440)/119)*G((p.y-540)/121));
   }
   if(n==0)q=mix(original,q,seam);
   if(n==1)q=q+Col{109,15,2}*(G((p.x-191)/202)*G((p.y-545)/116)*mag);
   hero[j][i]={(byte8)lim(q.b*a),(byte8)lim(q.g*a),(byte8)lim(q.r*a),(byte8)lim(a*255)};
  }
 }
}
