#pragma once
#include "interface.hpp"
#include "machines.hpp"
#include "globe.hpp"
#include "discharge.hpp"
void elements(){
 ionWake();
 switch(cut){
 case 1:invade();break;
 case 2:plasmaCube();break;
 case 4:toggles();break;
 case 5:displays();break;
 case 6:swordAura();break;
 case 7:awakening();break;
 case 8: if(t<17.33)ball(projectile(),sizeOrb());break;
 case 9:campus();break;
 case 10:case 11:globe();break;
 }
}
void optics(){
 if(cut==13)return;
 if(cut==1) {
  // Perspective rim sitting in front of the crossed legs.
  P p=cam.map({512,965});
  save(p.x,p.y,.017*sin(t));cairo_scale(cr,1,.144);
  arc({0,0},424+.16*p.y,7,0xff4463,.45,.36,2.76);restore();
 }
 if(cut==3||cut==1){
   P p=placeProp(tip);
   double first=cut==3?8.85:3.40;
   for(double tap:{first,first+(cut==3?.368:.88)}){
    double f=t-tap;
    if(f>-.16&&f<.66){
     double a=s(.66,0,f)*s(-.16,.025,f);
     flare(p,208,Fire,a);burst(p,f,56,Fire,548,412);
     if(f>0)for(int i=0;i<2;i++)arc(p,28+f*320+i*26,3-i,Ice,a*.91);
    }
   }
   if(cut==3){
     P p0=cam.map({225,483});
     save(p0.x,p0.y,-.12,.96);cairo_scale(cr,.71,1.);
     dial({0,0},218,0xff6e5b,.76,t);dial({0,0},242,Ice,.32,-t);
     for(int i=0;i<12;i++){
      double u=e(8.1+i*.065,8.28+i*.065);
      int c=blend(Aqua,0xff2850,u);
      rect(-138,-132+i*22,224+46*sin(i*8.),6,3,c,.89);
      dot({-164.,-129.+i*22},4,c,.91);
     }
     restore();
   }
 }
 if(cut==6){
   P a=swordPos({534,0}),b=swordPos({8,0});
   P tip=lerp(b,a,frac((t-12.125)*1.87));
   if(t>12.32&&t<13.89)flare(tip,100,0xff992d,.56);
   glow(lerp(a,b,.56).x,lerp(a,b,.56).y,402,0xff4717,.21);
   burst(b,t-13.11,112,Fire,852,414);
   glow(b.x,b.y,96,0xff2a17,.31+.12*sin(t*13.2));
 }
 if(cut==8){
  double w=e(17.2,18.24);P p=projectile();
  double r=sizeOrb();if(t>=17.33)ball(p,r);
  glow(p.x,p.y,r*1.68,Scarlet,.31+.47*w);
  if(w>0){flare(p,491*w,Fire,w);burst(p,t-17.139,161,Fire,1183,82);}
 }
 if(cut==12&&t>24.49){
  for(P p:{P{518,317},P{606,300}}){
    P a=cam.map(head.apply(p+P{cam.gx,cam.gy}));
    double x=beat(24.8,.09)+beat(25.095,.09)+beat(25.43,.116);
    glow(a.x,a.y,254,Scarlet,.19*x,.42);glow(a.x,a.y,363,Fire,.39*x,.035);
  }
 }
 // Foreground embers are allowed to cross the frame but never follow the jaw.
 if(t>.61)for(int j=0;j<38;j++){
   double x=frac(R(876+j)+.021*t+.015*cos(t*1.67+3*j))*2340-242;
   double y=1240.-frac(.068*t+R(571+j))*1420.;
   double a=(.20+.16*sin(t*4.67+j))*s(380,780,abs(937-x));
   if(a<.01)continue;
   glow(x,y,31+64*R(j),Fire,a*.6);save(x,y,t*.65+j);
   box(-7,-3,8+15*R(j),7,0xff8450,a);restore();
 }
 // Optical bridge into each fast cut.
 for(double a:{4.942,7.97,10.316,12.128,14.09,16.102,18.263,19.595,23.572}){
   double u=(t-a)*4.51;if(abs(u)>1.)continue;
   double x=980+1520*u;
   double y=560+220*sin(t*6.09);
   if(a>12&&a<14.1){
    save(x,y,-.72);glow(0,0,1516,Scarlet,.77,.064);neon({-1650,0},{1650,0},13,Fire);restore();
   }else{
    glow(x,y,594,a==10.316?Aqua:Fire,.62,.86);
    glow(x,y,522,White,.76,.028);
   }
 }
 double blink=beat(18.28,.074)+.35*beat(14.11,.07)+.31*beat(7.99,.05);
 box(0,0,W,H,0xffcbc7,.77*blink);
 if(t>25.48){
   double y=541*e(25.518,25.708);
   box(0,0,W,y,0x01020b);box(0,H-y,W,y,0x01020b);
   double k=e(25.49,25.68);
   glow(960,540,1178,Scarlet,.81*k,.038);
   neon({71,540},{1850,540},4.35,Ice,k);flare({960,540},386,Fire,k);
 }
}
