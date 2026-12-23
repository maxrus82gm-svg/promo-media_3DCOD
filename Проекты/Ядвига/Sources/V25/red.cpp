#include <bits/stdc++.h>
#include <omp.h>
using namespace std;
namespace Red25 {
#include "world.hpp"
#include "character.hpp"
#include "interface.hpp"
#include "machines.hpp"
extern "C" void red_setup(){load();}
extern "C" void redActor(unsigned char *out,unsigned char *effects,int n){
 double u=n/24.,push=s(5.63,6.92,u),release=s(6.86,8.09,u);
 frame=393+int(20*push+6*release);pose();
 vo=keys[n];hero.clear();fg.clear();
 cam.scale=1.67+.065*push-.045*release;
 cam.focus={1318+42*G((u-4.56)/.22)-86*push+7*sin(u*1.9),399+14*sin(3*u)+9*release};
 cam.blink=0;
 for(double b:{4.23,5.1,6.65,8.46,9.77})cam.blink=max(cam.blink,s(b-.086,b,u)*s(b+.128,b+.02,u));
 cam.brow+=5*G((u-4.53)/.38)+4*G((u-5.55)/.31);
 cam.gx=-7*s(5.64,6.1,u)+5*s(7.82,8.37,u);
 cam.gy=2.5*sin(2*u);cam.nod=3*sin(u*3)+5*G((u-5.65)/.32);
 cam.roll=.034*cos(2.6*u);cam.wind=5*sin(u*5.5)+3*cos(2*u);
 cam.yaw=.042*sin(2*u)-.07*push;cam.tilt=-.05*push+.05*release;
 character();
 // Close the sphere in front of the fingertips before it fails.
 bind(fg);P p=projectile();
 double k=s(4.9,6.24,u)*s(7.71,6.54,u);
 if(k>.009){
   double r=(.65+.35*k)*178*k*(1.+.07*sin(13*u));
   t=u+10;
   ball(p,r);glow(p.x,p.y,2.18*r,Scarlet,.55);
 }
 for(int j=0;j<4;j++)burst(p,u-6.61-.15*j,37,j%2?Fire:Scarlet,460,440);
 done();
 #pragma omp parallel for
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
    auto copy=[&](Pix p,unsigned char *d){if(!p.a)return;
       d+=4*(j*W+i);d[0]=min(255,(p.r*255+p.a/2)/p.a);d[1]=min(255,(p.g*255+p.a/2)/p.a);
       d[2]=min(255,(p.b*255+p.a/2)/p.a);d[3]=p.a;};
    copy(hero[j][i],out);copy(fg[j][i],effects);
 }
}
}
