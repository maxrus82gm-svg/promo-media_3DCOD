#pragma once
// Measured outer and inner corners in increasing screen x, then arc heights,
// iris centre and radius. The eyelid edge, liner and eyeball use one opening.
struct Orbit{
 P a,b; double up,down; P iris;double r;
};
constexpr Orbit orbitRig[4][2]={
 {{{497,309},{540,321},6.5,11,{519,315},11.6},
  {{581,312},{640,281},12.2,15.1,{605,296.5},15.6}},
 {{{443,396},{494,379},14.4,12.1,{469,386},16.4},
  {{550,349},{618,299},20.4,16,{586,319.6},19.2}},
 {{{459,406},{517,415},7.2,11,{494,406},16.6},
  {{567,395},{635,352},9.5,12.5,{604,366},18.0}},
 {{{517,288},{567,307},7,11.1,{549,296},15.0},
  {{619,307},{683,287},8.4,13.1,{653,295},16.5}}
};
double lidMotion(int n,int side){
 // A single deliberate wink. The camera sees both eyes for the rest of
 // the shot. No second blink underneath it.
 if(n==1)return side?0.:s(6.50,6.602,t)*s(6.804,6.66,t);
 return cam.blink;
}
struct Lid{double upper,lower;};
Lid aperture(int n,int side,double u,double closing){
 auto h=orbitRig[n][side];double span=max(0.,4*u*(1.-u));
 double base=lerp(h.a.y,h.b.y,u);
 double sideU=side?u:1.-u;
 double arch=span*(1.17-.34*sideU);
 double floor=span*(.66+.68*sideU);
 double joy=laughter()*(.66+.34*vo.jaw);
 double lower=h.down*floor*(1.-.216*joy);
 double upper=h.up*arch*(1.-.075*joy);
 // Both rims arrive on the same shallow arc. Both canthi stay put.
 double meeting=base+h.down*(n==1?.44:.60)*span;
 return {lerp(base-upper,meeting,closing),lerp(base+lower,meeting,closing)};
}
Col eyePaint(Col src,P p,int n,int side,double shine){
 const auto &h=orbitRig[n][side];
 double w=h.b.x-h.a.x;
 double u=(p.x-h.a.x)/w;
 if(u<-.17||u>1.17)return src;
 double c=lidMotion(n,side),v=clamp(u,0.,1.);
 auto rest=aperture(n,side,v,0.);
 if(p.y<rest.upper-15||p.y>rest.lower+11)return src;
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
 bool newEye=n==1&&side==0;
 double paint=newEye?1.:s(.02,.33,c);
 double upperMix=s(rest.upper-13.,rest.upper-3.,y)*s(upper+2.,upper-.7,y);
 double lowMix=s(rest.lower+10.,rest.lower+2.8,y)*s(lower-2.,lower+.4,y);
 double eyeWidth=s(-.032,.040,u)*s(1.032,.960,u);
 double socket=G((along-.42)/.55);
 double fade=clamp(.54+.37*volume+.14*socket-.31*along,.27,1.);
 if(paint>.0001){
   Col skin=mix({93,44,43},{173,101,81},.14+.67*socket);
   skin=skin*(fade*(.91+.09*G((dy+6)/4.)));
   skin=skin+Col{12,6,3}*G((dy+4.5)/3.3);
   double fold=G((y-rest.upper+3.-4*c)/1.8);
   skin=mix(skin,{46,15,20},.21*fold);
   src=mix(src,skin,band*paint*upperMix);
   src=mix(src,skin*.88,band*paint*lowMix);
 }
 // Ocular surface. The pupil moves inside the measured aperture. A
 // spherical iris, radial fibres and a reflection sit under both lids.
 double inside=s(-.65,.65,dy)*s(lower+.65,lower-.65,y)*eyeWidth*s(0.,1.35,rift);
 double rimGaze=lerp(.79,1.,side);
 double ix=p.x-h.iris.x-rimGaze*cam.gx;
 double iy=p.y-h.iris.y-cam.gy+.09*cam.gx;
 double rr=hypot(ix*(side?1.:1.10),iy*1.075)/h.r;
 if(inside>.0001){
   double fill=s(0.,9.,min(dy,lower-y+2.));
   double diffuse=(.48+.52*fill)*(.68+.32*volume)*(newEye?.78:1.);
   Col sclera=mix({121,65,66},{182,143,141},.64*volume+.27*along)*diffuse;
   double theta=atan2(iy,ix);
   double irisGlow=clamp(.56+.51*iy/h.r+.06*sin(theta*31+.2*sin(theta*7))+.05*sin(theta*61+rr),.12,1.);
   Col iris=mix({76,0,9},{255,13,37},irisGlow);
   iris=iris+Col{51,18,10}*(G((rr-.71)/.14)*hot);
   iris=mix(iris,{57,3,15},.91*s(.77,1.01,rr));
   iris=mix(iris,{28,1,9},s(.35,.22,rr));
   iris=iris*(.41+.59*s(.0,11.,dy));
   double glint=G((ix+3.2+.17*cam.gx)/(h.r*.111))*G((iy+2.6)/(h.r*.095));
   iris=iris+Col{242,223,198}*glint+Col{110,76,69}*(G((ix-1.3)/.71)*G((iy+4.0)/.82));
   Col globe=mix(sclera,iris,s(1.035,.90,rr));
   globe=globe+Col{24,5,4}*(G((rr-.94)/.69)*hot);
   // Keep the source socket shading in the already-open views.
   src=mix(src,globe,inside*(newEye?1.:max(.89,paint)));
 }
 double wing=.81+.41*along;
 double half=wing*(1.43+1.04*volume);
 double lash=G((y-upper+1.1)/half);
 double water=G((y-lower-.6)/1.06);
 double weight=(newEye?.97:.29+.68*s(0,.3,c))*band;
 src=mix(src,{54,16,21},weight*water*(1.-c)*.89);
 src=mix(src,{24,7,12},weight*(.68*G((y-upper+1.5)/(half*1.8))+.32*lash));
 src=mix(src,{17,3,7},lash*band*(newEye?.79:.36+.50*c));
 return src;
}
