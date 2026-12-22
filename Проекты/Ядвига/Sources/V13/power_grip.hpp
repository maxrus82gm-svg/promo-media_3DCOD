#pragma once
// Right hand in the grip frame (v,u,z). The cylinder has radius 18.
// Each finger emerges from the back of the cylinder at the ulnar
// silhouette, turns in front of the handle, then curls away from camera.
// The thumb leaves the radial side of the wrist and opposes those rays.
namespace GuardHand {
struct Node {double x,y,z,r;};
constexpr Node path[5][6]={
 {{-17,46,-20,8.7},{-24.7,44,-2,9.2},{-22.2,46.3,15.7,9.4},{-9.7,54.5,25.7,8.7},{5.3,59.1,26,8.4},{14,60.0,21,7.7}},
 {{-16,62,-20,9.2},{-27,61,-2,9.7},{-22.9,63.3,15.7,9.7},{-9.8,70.8,25.8,9.3},{5.8,76.4,26.6,8.9},{15.6,76.8,21.4,8.1}},
 {{-15,79,-21,8.4},{-25.5,78.4,-2,9.2},{-20.9,81.1,17,9.2},{-8,88.2,26.2,8.6},{6.3,92,25.8,8.4},{14.5,91.9,21,7.7}},
 {{-13,96,-22,7.6},{-23.1,95.9,-1,7.9},{-18.7,98.4,16.9,7.9},{-8.2,103.3,24.8,7.3},{2.7,106.2,25.5,7.1},{9.5,106.6,23.1,6.6}},
 {{34,61,-10,13.7},{28.4,54.8,10.4,13.2},{19.2,52.9,29,11.8},{8.4,56.8,40.5,10.65},{.1,63,44.1,10.1},{-4.8,67.8,44.4,8.6}}
};
// Round the phalanges between landmarks. Cache the front envelope of
// variable radii along their 3D paths at subpixel pitch once per shot.
struct Hit{float z=-100.f;float t=0.f;};
constexpr int N=3,B=93*N,Ht=90*N;
Hit field[5][Ht][B];
void project(){
 for(int i=0;i<5;i++){
  auto a=path[i];
  for(int j=0;j<5;j++)for(int k=0;k<=100;k++){
   double q=k/100.;
   auto interp=[&](double Node::*f){
     double A=a[max(0,j-1)].*f,C=a[j].*f,D=a[j+1].*f,E=a[min(5,j+2)].*f;
     return C+.5*q*(D-A+q*(2*A-5*C+4*D-E+q*(3*(C-D)+E-A)));
   };
   double x=(interp(&Node::x)+43.)*N,y=(interp(&Node::y)-29.)*N;
   double r=interp(&Node::r)*N,z=interp(&Node::z);
   for(int iy=max(0,int(y-r));iy<=min(Ht-1,int(y+r));iy++){
    double zz=r*r-sq(iy-y);
    for(int ix=max(0,int(x-r));ix<=min(B-1,int(x+r));ix++){
     double h=zz-sq(ix-x);
     if(h<0.)continue;
     float front=z+sqrt(h)/N;
     Hit& hit=field[i][iy][ix];
     if(front>hit.z)hit={front,float(j+q)};
    }
   }
  }
 }
}
double heel(P p){
 Vol r;
 r.ell(p,{18.8,77.5},15.2,26.1,.11,5.);
 r.ell(p,{17.,61.},14.6,14.7,.01,3.6);
 r.sweep(p,{18.1,79.8},{32.,64.},14.4,15.5,4.);
 // Between the bent knuckles, retain a web of the proximal phalanges.
 r.sweep(p,{-19.,49.},{-21.3,63.},11.6,11.9,3.4);
 r.sweep(p,{-21.3,63.},{-19.,88.4},11.9,10.9,3.2);
 r.sweep(p,{-19.,88.4},{-16.,95.},10.9,9.7,3.1);
 r.ell(p,{-3.,76.},20.9,29.9,-.14,3.);
 return r.d;
}
double onNail(Col &c,P p,P origin,double angle,double rx,double ry,double opacity){
 P d=rot(p-origin,-angle);
 double q=pow(abs(d.x/rx),2.52)+pow(abs((d.y-.06*d.x)/ry),2.27);
 double m=s(1.29,.78,q);
 c=mix(c,c*1.023+Col{7.,-.6,2.}+Col{26,21,17}*(G((d.y-.56*ry)/1.23)*G(d.x/rx)),m*opacity);
 c=c*(1.-opacity*.145*G((q-1.18)/.45)*s(.55*rx,-.31*rx,d.x));
 return m;
}
}
void farFingers(Ink& out,P p){
 using namespace GuardHand;
 int x=lround((p.x+43.)*N),y=lround((p.y-29.)*N);
 if(x<4||x>=B-4||y<4||y>=Ht-4)return;
 double heelShade=.74-.26*s(70.,102.,p.y)-.15*s(18.,4.,p.x);
 dome(out,p,heel,heelShade,.21,16.);
 int best=-1;
 double z=-100.,z2=-100.;
 for(int i=0;i<5;i++){
   double h=field[i][y][x].z;
   if(h>z){z2=z;z=h;best=i;}
   else z2=max(z2,h);
 }
 if(best<0)return;
 auto &h=field[best];
 double t=h[y][x].t;
 auto clampZ=[&](double v){return max(v,z-4.);};
 auto slope=[&](int dx,int dy){
   return (clampZ(h[y+dy][x+dx].z)-clampZ(h[y-dy][x-dx].z))*(N*.5/hypot(dx,dy));
 };
 double dx=.35*slope(1,0)+.65*slope(3,0),dy=.35*slope(0,1)+.65*slope(0,3);
 auto n=V{-dx,-dy,1.}.norm();
 // Occlusion between the fingers, and under the opposing thumb.
 double occl=1.-.29*G((z-z2)/6.4);
 if(best!=4){
   double sh=0.;
   if(x>18&&y>20)for(int a=1;a<=9;a++)sh+=s(z,z+8.,field[4][y-2*a][x-1-a].z);
   occl*=(1.-.044*sh);
   double groove=s(.23,.96,abs(n.y-.36*n.x));
   occl*=.88-.16*s(91.,114.,p.y)-.21*s(3.,19.,p.x)-.16*groove;
   occl*=.82+.18*s(1.68,2.72,t);
 }else{
   occl*=.9-.35*s(15.,35.,p.x)-.12*s(51.,39.,p.y);
   // Widen the transition where the thumb rises from the thenar pad.
   occl*=1.-.15*G((t-1.57)/.32);
 }
 Col c=lit(p,n.x*.90,n.y*.90,occl,.61);
 if(best<4){
   // Pressure flattening over the two joints, fine transverse creases,
   // short nails receding on the far side of the cylinder.
   double joint=G((t-2.13)/.32)+.58*G((t-3.53)/.21);
   double creases=G((t-2.31)/.046)+.52*G((t-2.41)/.037)+.9*G((t-3.66)/.054);
   c=c*(1.-.113*creases*G(n.y/.53));
   c=c+Col{11,3,1}*(joint*n.z)+Col{7.,3.,1.}*G((t-1.61)/.36);
   const auto &tip=path[best][4];
   onNail(c,p,{tip.x+2.7,tip.y-.25},.137,4.1,tip.r*.62,.4);
 }else{
   P bend=rot(p-P{7.6,55.9},2.45);
   double crease=bend.x-.044*sq(bend.y);
   c=c*(1.-(.11*G(crease/.63)+.075*G((crease+1.56)/.51))*G(bend.y/5.6));
   onNail(c,p,{-2.4,65.5},2.39,6.9,5.2,1.);
 }
 double fade=best==4?s(1.04,2.79,t):s(.74,1.70,t);
 out.over(c,lerp(1.,fade,out.a));
}
