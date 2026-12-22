#pragma once
// Measured outer and inner corners in increasing screen x, then arc heights,
// iris centre and radius. The eyelid edge, liner and eyeball use one opening.
struct Orbit{
 P a,b; double up,down; P iris;double r;
};
constexpr Orbit orbitRig[4][2]={
 {{{497,309},{540,321},6.5,11,{519,315},11.6},
  {{581,312},{640,281},12.2,15.1,{605,296.5},15.6}},
 {{{448.1,383.8},{500.9,367.8},14.4,11.7,{473.,375.},15.4},
  {{550,349},{618,299},20.4,16,{585.3,320.4},19.2}},
 {{{459,406},{517,415},7.2,11,{494,406},16.6},
  {{567,395},{635,352},9.5,12.5,{604,366},18.0}},
 {{{517,288},{567,307},7,11.1,{549,296},15.0},
  {{619,307},{683,287},8.4,13.1,{653,295},16.5}}
};
// Both sides read the same closure at the exact same exposure time.
// No per-side delays, even when one eyelid is partly hidden by the hair.
double lidMotion(int n,int /*side*/){
 if(n==1)return s(157.,158.86,tick)*s(161.38,159.04,tick);
 if(n==2){
   // Shut on the anticipation. Keep watching the target on follow-through.
   return s(297.32,298.93,tick)*s(301.58,299.14,tick);
 }
 return cam.blink;
}
struct Lid{double upper,lower;};
Lid aperture(int n,int side,double u,double closing){
 auto h=orbitRig[n][side];double span=max(0.,4*u*(1.-u));
 double base=lerp(h.a.y,h.b.y,u);
 double sideU=side?u:1.-u;
 double arch=span*(1.17-.34*sideU);
 if(n==1&&!side)arch=pow(span,.83)*(.93+.14*u);
 double floor=span*(.66+.68*sideU);
 if(n==1&&!side)floor=pow(span,.93)*(1.17-.34*u);
 double joy=laughter()*(.66+.34*vo.jaw);
 double lower=h.down*floor*(1.-.216*joy);
 double upper=h.up*arch*(1.-.075*joy);
 // Both rims arrive on the same shallow arc. Both canthi stay put.
 double meeting=base+h.down*(n==1?.44:.60)*span;
 return {lerp(base-upper,meeting,closing),lerp(base+lower,meeting,closing)};
}
// The far socket uses a shaded, mirrored basis from the near one.
// Apply the fixation in *head* space before mapping back to that basis.
struct CornerFrame {
 P centre,dir,normal;double length;
 CornerFrame(int side){
   const auto &h=orbitRig[1][side];centre=(h.a+h.b)*.5;
   P q=h.b-h.a;length=hypot(q.x,q.y);dir=q*(1./length);
   normal={-dir.y,dir.x};
 }
 P map(P v)const{return centre+dir*v.x+normal*v.y;}
 P local(P p)const{
   P d=p-centre;return {d.x*dir.x+d.y*dir.y,d.x*normal.x+d.y*normal.y};
 }
};
const CornerFrame distant(0),closeEye(1);
double socketDepth(double y){return .825+.033*s(-30.,12.,y);}
P fellow(P v){
 return closeEye.map({-v.x*closeEye.length/distant.length,v.y/socketDepth(v.y)});
}
P fromFellow(P q){
 P v=closeEye.local(q);
 double y=v.y*.84;
 for(int i=0;i<9;i++)y=v.y*socketDepth(y);
 return distant.map({-v.x*distant.length/closeEye.length,y});
}
// Keep the V10 rest anchors, including the far eye's perspective offset.
const P restGaze[2]={fromFellow(orbitRig[1][1].iris+P{-.814*3.88-.493*.91,.84*3.88-.76*.91}),orbitRig[1][1].iris};
constexpr double perspective[2]={.788,1.};
P sharedGaze(){return {.72*cam.gx,.67*cam.gy-.09*cam.gx};}
P cubeCentre(int side){return restGaze[side]+sharedGaze()*perspective[side];}
P eyeCentre(int n,int side,bool far){
 if(n!=1)return orbitRig[n][side].iris+P{lerp(.79,1.,side)*cam.gx,cam.gy-.09*cam.gx};
 return far?fellow(distant.local(cubeCentre(0))):cubeCentre(1);
}
Col orbitalSurface(Col src,P p,int n,int side,double shine,bool far){
 const auto &h=orbitRig[n][side];
 double w=h.b.x-h.a.x;
 double u=(p.x-h.a.x)/w;
 if(u<-.20||u>1.20)return src;
 double c=lidMotion(n,far?0:side),v=clamp(u,0.,1.);
 auto rest=aperture(n,side,v,0.);
 if(p.y<rest.upper-20||p.y>rest.lower+22)return src;
 auto visible=aperture(n,side,v,c);
 double upper=visible.upper,lower=visible.lower;
 double volume=s(0.,1.,4*v*(1-v));
 double along=side?v:1.-v;
 double band=s(-.085,.075,u)*s(1.085,.925,u);
 double hot=(.21+.47*shine);
 double y=p.y;
 double dy=y-upper;

 double rift=lower-upper;
 // Soft tissue between the lash line and the crease replaces the old rim
 // while blinking. Retain the reference lashes at full aperture.
 double paint=s(.02,.33,c);
 const double upperMix=s(rest.upper-13.,rest.upper-3.,y)*s(upper+2.,upper-.7,y);
 double lowMix=s(rest.lower+10.,rest.lower+2.8,y)*s(lower-2.,lower+.4,y);
 double eyeWidth=s(-.032,.040,u)*s(1.032,.960,u);
 double socket=G((along-.42)/.55);
 double fade=clamp(.54+.37*volume+.14*socket-.31*along,.27,1.);
 if(paint>.0001){
   Col skin=mix({93,44,43},{173,101,81},.14+.67*socket);
   skin=skin*(fade*(.91+.09*G((dy+6)/4.)));
   skin=skin+Col{12,6,3}*G((dy+4.5)/3.3);
   if(n==1||n==2){
     double height=s(rest.upper-6.,rest.lower+3.,y);
     Col lidLight=mix({112,51,53},{188,111,92},.20+.74*socket);
     lidLight=lidLight*(.57+.36*volume+.09*height-.23*along);
     skin=mix(skin,lidLight,.51*height);
   }
   double fold=G((y-rest.upper+3.-4*c)/1.8);
   skin=mix(skin,{46,15,20},.21*fold);
   src=mix(src,skin,band*paint*upperMix);
   src=mix(src,skin*((n==1||n==2)?.955:.88),band*paint*lowMix);
 }
 // Ocular surface. The pupil moves inside the measured aperture. A
 // spherical iris, radial fibres and a reflection sit under both lids.
 double inside=s(-.65,.65,dy)*s(lower+.65,lower-.65,y)*eyeWidth*s(0.,1.35,rift);
 P pivot=eyeCentre(n,side,far);
 double ix=p.x-pivot.x,iy=p.y-pivot.y;
 if(far){
    // Keep the pupil circular in camera space even at the oblique temple.
    double a=-.806*ix+.592*iy,b=.592*ix+.806*iy;
    ix=(.958*a-.288*b)*.865;
    iy=(.288*a+.958*b)*1.05;
 }
 double rr=hypot(ix*(side?1.:1.042),iy*1.03)/h.r;
 if(inside>.0001){
   double fill=s(0.,9.,min(dy,lower-y+2.));
   double diffuse=(.48+.52*fill)*(.68+.32*volume)*(far?.975:1.);
   Col sclera=mix({121,65,66},{182,143,141},.64*volume+.27*along)*diffuse;
   double theta=atan2(iy,ix);
   double irisGlow=clamp(.56+.51*iy/h.r+.06*sin(theta*31+.2*sin(theta*7))+.05*sin(theta*61+rr),.12,1.);
   Col iris=mix({76,0,9},{255,13,37},irisGlow);
   iris=iris+Col{51,18,10}*(G((rr-.71)/.14)*hot);
   iris=mix(iris,{57,3,15},.91*s(.77,1.01,rr));
   iris=mix(iris,{28,1,9},s(.34,.227,rr));
   iris=iris*(.41+.59*s(.0,11.,dy));
   double glint=G((ix+(far?-2.7:3.2)+(n==1?0.:.16*cam.gx))/(h.r*.111))*G((iy+(far?3.1:2.6))/(h.r*.095));
   iris=iris+Col{242,223,198}*glint+Col{110,76,69}*(G((ix-1.3)/.71)*G((iy+4.0)/.82));
   Col globe=mix(sclera,iris,s(1.035,.90,rr));
   globe=globe+Col{24,5,4}*(G((rr-.94)/.69)*hot);
   // Keep the source socket shading in the already-open views.
   src=mix(src,globe,inside*(n==1?1.:max(.89,paint)));
 }
 double wing=.81+.41*along;
 double half=wing*(1.43+1.04*volume);
 double lash=G((y-upper+1.1)/half);
 double water=G((y-lower-.6)/1.06);
 double weight=(.29+.68*s(0,.3,c))*band;
 src=mix(src,{54,16,21},weight*water*(1.-c)*.89);
 src=mix(src,{24,7,12},weight*(.68*G((y-upper+1.5)/(half*1.8))+.32*lash));
 src=mix(src,{17,3,7},lash*band*(.36+.50*c));
 return src;
}

Col eyePaint(Col src,P p,int n,int side,double shine){
 if(n!=1||side)return orbitalSurface(src,p,n,side,shine,false);
 if(p.x<403||p.x>529||p.y>424||p.y<307)return src;
 P v=distant.local(p);
 // Preserve a strip of shaded temple between the lashes and the bob.
 double margin=p.x-.35*(p.y-384.);
 double flank=s(435.,444.,margin)*s(454.,446.,margin)*G((p.y-384.)/12.);
 src=mix(src,{102,51,46},flank*.68);
 double edge=s(35.2,27.2,abs(v.x))*s(-33.,-20.,v.y)*s(25.,15.,v.y);
 edge*=s(442.,448.4,margin)*s(429.,443.,p.x+.38*min(0.,v.y-5.)+.54*min(0.,4.-v.y));
 if(edge<.001)return src;
 P q=fellow(v);
 auto ref=sample(1,q.x,q.y);
 // Local falloff into the shadow of the fringe. Keep the far eyebrow
 // clear of the lashes, without lifting the hairline.
 double shadow=.72+.19*s(-35.,19.,v.x)+.04*s(-3.,29.,v.y);
 Col c=orbitalSurface(ref,q,1,1,shine,true);
 double cheek=s(11.,26.,v.y)*s(35.,23.,abs(v.x));
 c=mix(c,{128,76,67},.56*cheek);
 auto b=aperture(1,1,sat((q.x-550.)/68.),0.);
 double lateral=s(8.,-19.,v.x);
 c=mix(c,{115,60,53},.48*lateral*s(b.lower-1.7,b.lower+6.,q.y));
 double brow=G((v.y+22.7+.17*(32.-v.x)-.0045*sq(v.x+1.)+.67*cam.brow)/3.45);
 c=mix(c,{60,30,24},brow*.93*s(34.,19.,v.x));
 c=c*(shadow+.066*G(v.y/14.))+Col{8.,2.,2.}*s(-10.,32.,v.y);
 return mix(src,c,edge);
}
