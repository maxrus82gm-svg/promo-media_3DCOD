#pragma once
// Hand surfaces in the rigid sword frame, +u down the grip, +v towards
// the two sleeves. The bevels of the handle remain in a separate depth pass.
namespace Knuckles {
struct Ink {
 Col c;double a=0.;
 void over(Col paint,double weight){ if(weight>0){ c=mix(c,paint,weight);a+=weight*(1.-a); } }
};
struct Vol {
 double d=1000;
 void join(double b,double k){
   double h=sat(.5+.5*(b-d)/k);d=lerp(b,d,h)-k*h*(1.-h);
 }
 void ell(P p,P c,double rx,double ry,double roll,double k){
   P z=rot(p-c,-roll);
   join((hypot(z.x/rx,z.y/ry)-1.)*min(rx,ry),k);
 }
 void sweep(P p,P a,P b,double r0,double r1,double k){
   P d=b-a,q=p-a;
   double t=sat((q.x*d.x+q.y*d.y)/(d.x*d.x+d.y*d.y));
   q=q-d*t;join(hypot(q.x,q.y)-lerp(r0,r1,t),k);
 }
};
// Dome shader. Warm key above the blade, soft cool return at the wrist,
// a narrow subsurface bounce around the knuckles and contact occlusion.
Col lit(P p,double nx,double ny,double exposure,double spec=1.){
 double nz=sqrt(max(.0,1.-nx*nx-ny*ny));
 double blade=s(190.,38.,p.y);
 double diffuse=sat(.39+.61*(.42*nz-.48*nx-.76*ny));
 double edge=pow(1.-nz,2.);
 double lobe=G((nx+.31)/.25)*G((ny+.43)/.23);
 auto c=mix({102,55,55},{218,160,139},diffuse);
 c=c+Col{34.,7.,1.}*((.24+.76*blade)*sat(.35-.71*nx-.81*ny));
 c=c+Col{14,15,23}*(sat(.6*nx+.57*ny)*(.52+.48*edge));
 c=c+Col{24.,20.,17.}*(lobe*spec)+Col{19.,7.,8.}*edge;
 double grain=.46*sin(p.x*2.+p.y*.91)+.36*sin(3.*p.y-.63*p.x);
 return (c+Col{grain,grain,grain})*exposure;
}
template<class F>void dome(Ink& out,P p,F field,double exposure,double spec=1.,double width=11.){
 double d=field(p);if(d>.80)return;
 double nx=field(p+P{.50,0.})-field(p-P{.50,0.});
 double ny=field(p+P{0.,.50})-field(p-P{0.,.50});
 // Smooth the dome at the core, where multiple phalanges meet.
 double z=sat(1.+d/width)*s(-.98,-.30,d/width);
 auto colour=lit(p,nx*z,ny*z,exposure,spec);
 out.over(colour,s(.80,-.72,d));
}
#include "power_grip.hpp"
// The other hand is seen from the back. The four proximal joints form
// an arc, with the little finger set lower. The thumb passes behind the hilt.
constexpr P jointsL[]={{-22.,128.},{-25.5,143.9},{-20.7,160.},{-12.3,173.}};
constexpr double widthL[]={10.5,10.9,10.3,8.9};
double dorsal(P p){
 Vol r;
 r.ell(p,{5.0,149.2},32.2,36.2,-.43,5.);
 r.ell(p,{17.,155.},20.,32.0,-.35,5.);
 for(int i=0;i<4;i++){
   auto a=jointsL[i];P b={7.8,123.8+i*17.2};
   r.sweep(p,a,b,widthL[i],10.0,4.4);
 }
 return r.d;
}
double nearThumb(P p){
 Vol r;
 r.sweep(p,{-20.,119.3},{-14.3,116.},8.1,8.7,2.);
 r.sweep(p,{-14.3,116.},{1.,117.7},8.6,7.9,2.);
 return r.d;
}
void nearFingers(Ink& out,P p){
 if(p.y<104.||p.y>200.||p.x< -41.||p.x>54.)return;
 double d=dorsal(p),join=p.x-36.;
 double shadow=.96-.19*s(145.,187.,p.y)-.10*s(-16.,1.,join)-.13*s(135.,113.,p.y);
 out.c=out.c*(1.-.36*s(5.,-.5,nearThumb(p))-.19*s(4.,-.1,d));
 dome(out,p,nearThumb,.74,.34,10.);
 if(d>.85)return;
 Ink hand;
 // Light the metacarpals as one continuous plane. Silhouette normals
 // contribute only near the outside of the hand.
 double edgeBlend=s(-8.,0.,d);
 double nx=lerp((p.x-4.)/50.,dorsal(p+P{.5,0.})-dorsal(p-P{.5,0.}),edgeBlend);
 double ny=lerp((p.y-147.)/50.,dorsal(p+P{0.,.5})-dorsal(p-P{0.,.5}),edgeBlend);
 hand.over(lit(p,nx,ny,shadow,.32),s(.80,-.72,d));
 // Gentle surface relief, knuckles and tendons converging at the wrist.
 double kn=0,fold=0,vein=0;
 for(int j=0;j<4;j++){
   P a=jointsL[j],b={27.,135.+j*14.};
   P q=rot(p-a,-atan2(b.y-a.y,b.x-a.x));
   kn+=1.12*G((q.x-3.)/7.2)*G((q.y+1.7)/5.3)+.32*G((q.x-20.)/18.)*G((q.y+1.)/3.6);
   if(j<3){
     double h=q.y-7.8+.036*q.x+.002*sq(q.x-2.);
     fold+=G(h/1.30)*s(14.,-.3,q.x)+.68*G((h-.1)/3.7)*G((q.x-2.)/12.);
   }
   vein+=G((q.y-2.)/3.)*G((q.x-26.)/16.)+.68*G((q.x+3.2+.095*q.y)/1.0)*G(q.y/3.1);
 }
 double bevel=s(-9.,-26.,p.x);
 double ridges=G((p.y-136.+.18*(p.x+17.))/1.8)*G((p.x+19.)/10.);
 hand.c=hand.c*(1.-.13*ridges);
 hand.c=hand.c*(1.-.334*fold-.107*bevel-.109*vein)+Col{37,23,20}*(kn*hand.a);
 hand.c=hand.c*(1.-.17*G((p.y-119.+.14*p.x)/4.)*s(12.,-14.,p.x));
 hand.c=hand.c*(1.-.079*G((p.y-149.6-.28*p.x)/4.7)*G((p.x-6.)/15.));
 hand.c=hand.c+Col{11.,3.5,2.0}*(G((p.x+21.)/4.1)*G((p.y-139.)/13.)*hand.a);
 // Heel rolls down into the anatomically aligned moving wrist.
 out.c=hand.c+out.c*(1.-hand.a);out.a=hand.a+(1.-hand.a)*out.a;
}
// Keep the local hand textures independent of scene exposure and camera.
constexpr int scale=3,NX=336,NY=609;
Matted surfaceMap[NY][NX];
void bake(){
 GuardHand::project();
 for(int j=0;j<NY;j++)for(int i=0;i<NX;i++){
   P p={i/double(scale)-48.,j/double(scale)+27.};
   Ink a;farFingers(a,p);nearFingers(a,p-P{0.,15.});
   double near=s(114.,126.,p.y);
   double guard=G((p.y-47.)/15.)*G(p.x/24.);
   double light=.83-.115*near-.14*guard-.055*s(10.,31.,p.x);
   double redEdge=G((p.x+28.)/8.)*(.75+.25*near);
   double grain=R(173*j+14711*i)-.5+.42*(R((j/2)*11777+(i/2)*913)-.5);
   Col base={.98*a.c.r,1.035*a.c.g,1.075*a.c.b};
   base=base*light+Col{24,3,1}*(redEdge*a.a)+Col{6.,5.,5.}*(grain*a.a);
   surfaceMap[j][i]={base,a.a};
 }
 // Same optical edge transition at the wrist and the knuckles. Filter
 // premultiplied colours and coverage together, only for the guard hand.
 static Matted tmp[NY/2][NX];
 for(int pass=0;pass<2;pass++)for(int j=2;j<90*scale;j++)for(int i=2;i<NX-2;i++){
   Matted q{};
   for(int k=-2;k<=2;k++){
     auto v=pass?tmp[j+k][i]:surfaceMap[j][i+k];
     q=q+v*((k==0?6.:abs(k)==1?4.:1.)/16.);
   }
   if(!pass)tmp[j][i]=q;
   else if(j>=5&&j<88*scale)surfaceMap[j][i]=q;
 }
}
Matted at(P p,Matted prior){
 P rel=p-axis;
 double v=.8*rel.x-.6*rel.y,u=.6*rel.x+.8*rel.y;
 double x=(v+48.)*scale,y=(u-27.)*scale;
 if(x<0||y<0||x>=NX-1||y>=NY-1)return prior;
 int i=x,j=y;
 auto *a=surfaceMap[j],*b=surfaceMap[j+1];
 auto z=(a[i]*(i+1-x)+a[i+1]*(x-i))*(j+1-y)+(b[i]*(i+1-x)+b[i+1]*(x-i))*(y-j);
 // At the web, follow the forearm's actual contour rather than trimming
 // the hand with a static alpha cutout. Only the wrist can be behind it.
 int jnt=u>116.;
 const auto &chain=arms[jnt];
 P relw=moveWithGrip(p)-flat(chain.held);
 double l=relw.x*chain.along.x+relw.y*chain.along.y;
 double yArm=relw.x*chain.across.x+relw.y*chain.across.y;
 if(z.alpha>0&&v>8.){
    double blend=(jnt?s(8.,23.,v):s(22.,41.,v))*s(-.76*chain.handSpan,-.25*chain.handSpan,l);
    auto shade=wristShade(jnt,l,yArm-(jnt?0.:chain.offset(l)),chain.handSpan);
    z.col=mix(z.col,shade*z.alpha,blend);
    // The near rim of the gauntlet occludes the end of the wrist.
    // Match the same depth boundary used for the underlying metal.
    double rim=l+sqrt(sat(1.-sq(yArm/(jnt?33.:29.))))*(jnt?8.:12.);
    double cover=s(-1.,.35,rim)*s(13.,18.,v)*s(.98,1.,prior.alpha);
    z=z*(1.-cover);
 }
 return z.over(prior);
}
}
