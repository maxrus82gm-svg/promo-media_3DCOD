#pragma once
#include "city.hpp"
namespace Chase {
using namespace Render;
// Surface streak with an airy falloff, in camera coordinates.
void beam(Frame &dst,V a,V b,float width,V colour,float alpha){
 if(alpha<.008f)return;
 V d=b-a; float l=1.f/max(.1f,dot(d,d));
 float pad=width*2.6f;float inv=1/sq(width);
 for(int j=max(0,int(min(a.y,b.y)-pad));j<min(H,int(max(a.y,b.y)+pad)+1);j++){
   float u0=abs(d.y)>.001f?sat((j-a.y)/d.y):0;
   float x=a.x+u0*d.x,r=abs(d.y)>.001f?pad*(1+abs(d.x/d.y)):abs(d.x)+pad;
   for(int i=max(0,int(x-r));i<min(W,int(x+r)+1);i++){
      V off=V(i,j,0)-a;float u=sat(dot(off,d)*l);
      V dif=off-d*u;float dist=dot(dif,dif)*inv;
      if(dist<6.25f)over(dst[j*W+i],rgba(colour,alpha*expf(-dist)*(.16f+.84f*u)));
   }
 }
}
void tracers(Frame& f,float t){
    // Time the flashes to the distant salvos. They live behind all actors.
    int k=0;
    for(float hit:{9.76f,10.21f,11.64f,12.46f,14.84f,15.21f,16.77f,18.46f,18.86f,19.63f}){
      ++k; bool right=k%2==0;
      for(int n=0;n<2;n++){
        float u=(t-hit+.34f-n*.095f)/.34f;
        V target=right?V(1555,290+6*n,0):V(347,594-5*n,0);
        V start=right?V(2010,515-295*rnd(k+611)+24*n,0):V(-30,296+187*rnd(k*6)+23*n,0);
        if(u>0&&u<1){
           V p=mix(start,target,u),r=mix(start,target,u-.24f);
           V c=right?V(255,71,54):V(43,183,255);
           beam(f,r,p,7,c,.45);beam(f,r,p,1.6f,mix(c,white,.79f),.96);
           glow(f,p.x,p.y,8,8,c,.87f);
        }
        if(u>1&&u<1.6)glow(f,target.x,target.y,68,31,{255,111,37},.51f*s(1.6,1,u));
      }
    }
    // A piece of distant machinery falls below the parapet.
    for(int j=0;j<15;j++){
       float u=t-16.79f-.12*rnd(3*j+2);
       if(u<0||u>1.17)continue;
       float x=344+(240*rnd(j+132)-95)*u, y=588-(30+111*rnd(j*5))*u+355*u*u;
       beam(f,{x-5,y-5,0},{x,y,0},2.3f,{255,107,34},s(806,625,y));
       glow(f,x,y,5,4,{255,146,77},.66f*s(806,625,y));
    }
}
struct Rig{
    V origin; M axis; float scale;
    Rig(float x,float y,float z,M rot,float size):origin(unproject(x,y,z)),axis(rot),scale(size*(fl-z)/fl){}
    V local(V p){return origin+axis*(p*scale);}
    V film(V p){V v=project(local(p));return {v.x,v.y,0};}
    void add(V p,V r,int tag,M dir={},float e=.65f,float e2=.74f,int lod=28){
       part(local(p),axis*dir,r*scale,BOLT,e,e2,tag,lod);
    }
};
void scout(Frame& f,float t){
 if(t<9.7f||t>13.27f){blank(f);return;}
 // Ease out on arrival. Three independent head turns precede acceleration.
 float a=sat((t-9.7f)/.97f), in=1-powf(1-a,2.3f);
 float lookR=bump(10.19f,10.58f,10.82f,11.16f,t);
 float lookL=bump(10.84f,11.19f,11.43f,11.76f,t);
 float lookUp=bump(11.36f,11.78f,12.15f,12.54f,t);
 float dive=pulse(t,12.04,.16),bank=s(11.96,12.45,t);
 float u=max(0.f,t-12.06f),boost=s(12.03,12.4,t);
 float x=-210+795*in-66*lookL-28*lookUp+1795*u*u+9*sin(6*t);
 float y=745-243*in+28*lookL-58*lookUp+33*dive+11*sin(7*t)-355*s(12.06,12.70,t)-112*u;
 float k=(.48+.43*in+.08*lookR-.08*lookUp)*(1-.42*s(12.46,13.15,t));
 float yaw=1.11*(1-in)+.59f*lookR-.68f*lookL+.14f*lookUp+1.23*bank;
 float roll=.27f*(1-in)-.09f*sin(5*t)+.29f*lookL-.24f*lookR+.62f*bank-.5f*s(12.45,12.98,t);
 M turn=rz(roll)*ry(yaw)*rx(-.09f-.36f*lookUp-.18f*boost);
 init(); Rig body(x,y,540,turn,k);
 body.add({0,-10,-12},{64,53,54},7);
 body.add({0,-39,-12},{57,31,49},5);
 body.add({0,-54,-10},{40,19,37},9);
 body.add({0,-69,-12},{28,8,27},7);
 body.add({0,-74,-12},{21,7,23},8);
 // Head turns in a servo cradle. Clear, separate eyes shift before the turn.
 Rig h=body;h.origin=body.local({0,17,1});
 h.axis=turn*ry(.24*lookR-.19*lookL)*rx(-.14f*lookUp);
 h.add({0,0,0},{84,62,62},5,{},.76f,.73f,44);
 h.add({0,1,34},{73,50,38},9);
 h.add({0,1,37},{71,47,38},0);
 h.add({0,-22,73},{11,3,2},8);
 float blink=1-.94*pulse(t,10.97,.049)-.88*pulse(t,11.54,.042);
 float aim=10*(bump(10.09,10.28,10.8,10.97,t)-bump(10.82,10.97,11.37,11.59,t));
 for(float sign:{-1.f,1.f}){
   h.add({27*sign+aim,2+9*lookUp,74-aim*.18f*sign},{9,18*blink,5},8,{},.83);
   h.add({sign*76,1,-9},{13,29,30},7);
   h.add({sign*84,1,-9},{11,25,25},6);
   h.add({sign*95,1,-9},{5,14,14},8);
   h.add({37*sign,57,-12},{6,26,6},7,rz(-.44f*sign));
   h.add({47*sign,80,-12},{9,9,9},8);
   M wing=rz(sign*(.28+.26f*sin(t*19)+.22f*lookUp));
   body.add({87*sign,-24,-19},{46,13,23},5,wing);
   body.add({112*sign,-20,-19},{22,21,36},6,wing);
   body.add({112*sign,-22,-19},{23,11,37},7,wing);
   body.add({112*sign,-27,-18},{20,8,36},8,wing);
   body.add({116*sign,-11,-46},{12,15,34},5,wing*ry(-.31f*sign));
 }
 finish(f);
 for(float side:{-1.f,1.f}){
    V p=body.film({112*side,-30,-24});
    glow(f,p.x,p.y,18*k,18*k,{32,250,231},.53);
    V q=p-V(100*boost+12*in*side,-(30+54*boost),0)*k;
    beam(f,q,p,10*k,{27,242,233},.51);beam(f,q,p,3*k,{200,252,255},.86);
    if(boost>.1){
       V b=p-V(195,94,0)*(.48f+u);
       beam(f,b,p,4*k,{73,255,238},.55*boost);
    }
 }
}
struct Track {float x,y,k,angle;};
Track pass(float t,int n){
 // Both interceptors coast all the way across frame. dx/dt always positive.
 float u=(t-(n?13.50f:13.12f))/(n?1.59f:1.53f);
 float x=-380+2650*u;
 float y=(n?645:433)-(n?365:260)*u-61*sinf(pi*u)+18*sinf(5*u+n);
 float k=(n?.89f:1.05f)+.17f*sinf(pi*u);
 return {x,y,k,.105f+.128f*cosf(pi*u)+.06f*n};
}
void pursuit(Frame& f,float t){
 blank(f);
 if(t<13.08f||t>15.92f)return;
 init();
 struct Jet{V pilot,nozzle[2];float k;int n;};
 vector<Jet> lit;
 vector<V> motes;
 for(int n=0;n<2;n++){
    auto v=pass(t,n);float x=v.x,y=v.y,k=v.k;
    if(x< -315||x>3240)continue;
    M m=rz(v.angle)*ry(1.015f+.16f*sin(2*t+n))*rx(-.18f+.27f*n);
    Rig h(x,y,-385-210*n,m,k);
    h.add({0,0,0},{107,67,171},3,{},.49f,.56f);
    h.add({0,30,12},{106,49,164},1,{},.58f,.43f);
    h.add({0,10,154},{95,47,41},2,{},.49f);
    h.add({0,-1,161},{90,35,47},0,{},.53f);
    h.add({0,3,202},{76,8,9},4,{},.64);
    h.add({0,-42,68},{88,23,93},1);
    h.add({0,-63,40},{60,10,48},2);
    h.add({0,71,8},{36,16,104},2,{},.48);
    h.add({0,68,-100},{8,42,84},1,rx(-.65f),.27f);
    Jet jet;jet.k=k;jet.n=n;jet.pilot=h.film({0,1,210});
    int q=0;
    for(float side:{-1.f,1.f}){
       // Swept vanes, plated inlets and recessed engines.
       h.add({68*side,21,174},{46,13,20},1,rz(.34f*side),.37);
       h.add({106*side,4,-3},{22,47,107},2,{},.33);
       h.add({128*side,-8,-39},{69,14,87},1,ry(-side*.75f)*rz(-side*.22f),.26);
       h.add({153*side,-5,-73},{34,42,95},3,{},.54);
       h.add({157*side,11,-57},{36,33,97},1,{},.43);
       h.add({181*side,-2,-62},{7,14,69},2,{},.28);
       h.add({188*side,5,-62},{4,3,56},4,{},.21);
       h.add({164*side,22,-118},{10,46,71},1,rx(-.56)*rz(-side*.45),.29);
       h.add({153*side,-8,-161},{31,31,25},0,{},.42);
       h.add({153*side,-8,-183},{27,24,10},4,{},.44);
       h.add({150*side,6,36},{18,16,11},4);
       jet.nozzle[q++]=h.film({153*side,-8,-191});
       for(int i=0;i<4;i++)
           h.add({104*side,23,-41+27.f*i},{9,21,6},3,rx(.4f),.3f);
    }
    lit.push_back(jet);
    // Yadviga's red cubes are released from each engine and stay in world space.
    for(int j=0;j<89;j++){
      int id=900*n+j+41;
      float life=.31+.34f*rnd(id*211);
      float born=floorf((t+rnd(41*id)*life)/life)*life-rnd(41*id)*life;
      float age=t-born, u=age/life;
      auto old=pass(born,n);
      if(old.x< -180)continue;
      float a=old.x-151*old.k+(82+210*rnd(37*id))*age;
      float b=old.y+34+(rnd(9*id)-.50f)*(67+280*u)+88*age*age;
      float size=(2.6f+9.f*sq(rnd(id+6)))*s(1,.48,u);
      if(size<.68f||a<-22||a>W+24)continue;
      float l=age*5+id;
      V pos=unproject(a,b,-740.f+165*rnd(68*id));
      part(pos,rz(l)*rx(l*1.75f)*ry(l*.51f),V(1,1,1)*size,BOLT,.11,.11,10,12);
      motes.push_back({a,b,size});
    }
 }
 if(lit.empty())return;
 finish(f);
 for(auto v:motes)glow(f,v.x,v.y,2.8f*v.z,2.8f*v.z,{255,9,65},.23);
 for(auto &j:lit){
    for(V p:j.nozzle){
       V dir=V(1,-.19f,0)*j.k;
       float heat=.89f+.1f*cos(30*t);
       beam(f,p-dir*238,p,18*j.k,{255,12,44},.55*heat);
       beam(f,p-dir*176,p,5*j.k,{255,68,33},.86);
       beam(f,p-dir*81,p,2.1f*j.k,{255,218,167},.95);
       glow(f,p.x,p.y,55*j.k,36*j.k,{255,48,47},.67f);
    }
    glow(f,j.pilot.x,j.pilot.y,99*j.k,13*j.k,{255,21,24},.74f);
 }
}
}
