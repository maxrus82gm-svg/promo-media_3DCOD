#pragma once
#include "chase.hpp"
namespace Mission {
using namespace Render;
using Chase::beam;
struct Model {
 V o; M axes; float k;
 Model(float x,float y,float z,M m,float scale):o(unproject(x,y,z)),axes(m),k(scale*(fl-z)/fl){}
 void piece(V p,V r,int tag,M m={},float b=.2,int lod=44){
    part(o+axes*(p*k),axes*m,r*k,BOLT,b,b,tag,lod);
 }
 V pt(V p){return project(o+axes*(p*k));}
};
void orbit(Frame&dst,V ctr,float w,float h,float phase,V colour,float strength,float angle=0,float span=tau){
 if(strength<.01)return;
 float cr=cosf(angle),sr=sinf(angle);
 auto pt=[&](float v){float x=w*cosf(v),y=h*sinf(v);return V(ctr.x+cr*x-sr*y,ctr.y+sr*x+cr*y,0);};
 int steps=int(22*span);
 for(int i=0;i<steps;i++){
   V a=pt(phase+span*i/steps),b=pt(phase+span*(i+1)/steps);
   beam(dst,a,b,3,colour,.32*strength);beam(dst,a,b,1.42,mix(colour,white,.43f),strength);
 }
}
float vis(float u){return bump(.41f,1.14f,16.7f,17.72f,u);}
V locator(float u){return {1354+27*sinf(u*.97f),455+13*sinf(2.17f*u),0};}
void cone(Frame&dst,float u,V pad){
    blank(dst);float a=vis(u);if(a<.002)return;
    V c=locator(u),origin(pad.x,pad.y-10,0);
    V target(c.x,c.y+196,0);
    V ring=mix(origin,target,.9f);
    float tilt=.041f*sinf(u*2.5);
    float beamOn=bump(.49,1.08,12.79,13.43,u)+bump(14.3,14.95,16.31,16.98,u)*.58;
    glow(dst,c.x,c.y,415,336,V(0,24,57),.72*a);
    glow(dst,c.x,c.y,332,267,V(19,143,214),.36*a);
    glow(dst,target.x,target.y+41,225,26,cyan,.29*a);
    for(int k=0;k<3;k++)orbit(dst,target,(218+44*k)*a,(22+4*k)*a,u*(k==1?-2:2)+k,ice,a*(.88-.23*k),tilt,k==0?tau:4.89f);
    if(beamOn>0){
        for(int k=0;k<29;k++){
           float j=k/28.f-.5f; V dest=mix(target+V(j*451,23*sinf(k*.31),0),c,.21f);
           beam(dst,origin,dest,6,cyan,beamOn*(.049+.023*cosf(3*k+9*u)));
        }
        glow(dst,origin.x,origin.y,43,25,ice,beamOn*.9);
        beam(dst,origin,ring,2.6,ice,.25*beamOn);
    }
    for(int i=0;i<68;i++){
        float life=fmodf(u*.56f+rnd(i+101),1.f),x=(rnd(i*37)-.5)*749;
        float y=target.y-522*life;
        glow(dst,target.x+x,y,2,4,ice,a*.89f*bump(0,.16,.74,1,life));
    }
}
void props(Frame&dst,float u,int aa){
    blank(dst); if(u<.55||u>=17.54)return;
    init(1,0,0,aa);
    V c=locator(u); float x=c.x,y=c.y;
    float show=bump(.58,1.62,10.04,10.96,u);
    if(show>.006f){
        float lid=s(.87,1.92,u)*s(10.84,10.03,u);
        M m=ry(-.41f+.235f*s(1.3,3.44,u)+.10f*sinf(u*1.49f))*rx(.229f+.038f*sinf(2.5f*u))*rz(.017f*sinf(u*1.8f));
        Model pc(x,y+87+111*(1-show),-360,m,show*1.009f);
        M hinge=rx(1.51f-1.81f*lid-.075f*pulse(u,1.91,.16));
        pc.piece({0,-11,166},{334,13,193},26,{},.11);
        pc.piece({0,-12,168},{336,7,194},21,{},.081);
        pc.piece({0,1,166},{322,3,174},21,{},.13);
        pc.piece({0,-10,363},{63,3,2},22);
        for(int side:{-1,1})pc.piece({231.f*side,4,-4},{42,12,12},21);
        pc.piece(hinge*V(0,182,0),{326,187,13},26,hinge,.095,72);
        pc.piece(hinge*V(0,182,10),{318,181,9},30,hinge,.093,72);
        pc.piece(hinge*V(0,181,19),{303,165,3},20,hinge,.095,72);
        pc.piece(hinge*V(0,354,20),{4,4,4},22,hinge,.95);
        pc.piece(hinge*V(0,180,-13),{35,36,2},22,hinge,.51);
    }
    float map=bump(10.76,11.59,13.56,14.31,u);
    float paper=bump(9.64,10.61,13.16,13.62,u);
    float trip=mailProgress(u);
    M desk=ry(-.12f+.17f*sinf(u*2.1f))*rx(.085f+.39f*(1-map))*rz(.064f);
    Model panel(x,y,-220,desk,map*1.087);
    if(map>.008){
        panel.piece({0,0,0},{338,190,10},22,{},.09,68);
        panel.piece({0,0,8},{334,186,8},24,{},.09,68);
    }
    if(paper>.008){
        V pt=panel.pt(trailPoint(trip)+V(0,0,22));
        float fly=s(10.67,11.63,u);
        float z=paper*(1.13f-.814f*fly);
        float travel=mix(x,pt.x,fly),alt=mix(y-26,pt.y,fly)-62*pulse(u,10.94,.25f)-22*fly;
        Model mail(travel,alt,180,ry(-.36f*cos(4*u)+.12f)*rx(.13f*cos(5*u))*rz(-.11f+.21f*sinf(u*4)),z);
        mail.piece({0,0,0},{167,113,14},22,{},.1,68);
        mail.piece({0,0,8},{162,109,13},23,{},.1,72);
    }
    float earth=bump(13.68,14.94,16.94,17.54,u);
    if(earth>.005){
       Model orb(x,y-32,-270,rz(-.19f)*rx(.22f)*ry(1.15f-(u-13.7f)*.63f),earth);
       orb.piece({0,0,0},{213,213,213},25,{},1,88);
       for(int i:{-1,1,0}){
           float open=14.28f+(i+1)*.28f;
           float size=bump(open,open+.51f,16.7+.09*i,17.29+.06*i,u);
           if(size<.01)continue;
           float xpos=x+149*i*earth;
           float ypos=y+119+28*(1-abs(i))+7*sinf(u*4+i)-31*pulse(u,open+.49,.21);
           Model person(xpos,ypos,260-150*abs(i),ry(-.22f*i)*rz(-.066f*i),size*(i==0?1.05f:.85f));
           int coat=i<0?29:i?27:26;
           person.piece({0,-13,-8},{63,59,27},21,{},.51);
           person.piece({0,-5,4},{63,42,29},coat,{},.69);
           person.piece({0,4,8},{21,17,13},22,{},.7);
           person.piece({0,69,1},{44,44,44},coat,{},1,51);
       }
    }
    finish(dst);
}
void lights(Frame&dst,V lamp,V pad,float u,float scl,float voice){
    blank(dst);V c=locator(u);float a=vis(u);
    glow(dst,lamp.x,lamp.y,59*scl,59*scl,{56,199,255},.22+.08*sinf(5*(20+u))+.12*voice);
    glow(dst,lamp.x-5,lamp.y-9,77*scl,2.5f,{145,235,255},.32f*voice);
    if(a<.001)return;
    float spark=bump(.54,1.15,12.75,13.49,u);
    glow(dst,pad.x,pad.y,62,28,cyan,.52*spark);
    glow(dst,pad.x,pad.y-18,33,12,ice,.71*spark);
    for(float at:{1.11f,3.3f,10.46f,13.67f,14.89f,17.28f}){
       float g=pulse(u,at,.14);
       glow(dst,c.x,c.y-8,394,4,cyan,g*.72);
       glow(dst,c.x,c.y-8,122,58,ice,g*.28);
    }
}
void intrusion(Frame&dst,float u){
    blank(dst);V c=locator(u);
    // Small red fragments hit the outside of the hologram, then ricochet away.
    for(int k=0;k<9;k++){
       float time=u-7.59f-.066f*k;
       if(time<-.59||time>.84)continue;
       V hit(c.x+312,c.y-198+k*36,0);
       V p=hit+V(abs(time)*782,time*232+395*sq(max(0.f,time)),0);
       V col=time<0?V(255,31,65):ice;
       V tail=p+V((time<0?1:-1)*73,-28,0);
       beam(dst,tail,p,3,col,.91);
       float angle=time*8+k,z=6+4*rnd(k);
       glow(dst,p.x,p.y,23,21,col,.85);
       float co=cosf(angle),si=sinf(angle);
       for(int j=-17;j<=17;j++)for(int i=-17;i<=17;i++){
          if(max(abs(co*i-si*j),abs(si*i+co*j))>z)continue;
          int x=p.x+i,y=p.y+j;if(x<0||x>=W||y<0||y>=H)continue;
          over(dst[y*W+x],rgba(mix(col,white,sat(.14f-j*.03f))));
       }
       glow(dst,hit.x,hit.y,49,69,ice,pulse(time,0,.09)*.69);
    }
}
}
