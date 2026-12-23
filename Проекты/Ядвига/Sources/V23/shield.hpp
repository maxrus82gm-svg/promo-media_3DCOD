#pragma once
// Shield cells are attached to a fixed convex surface. Both hits excite the same grid.
namespace Guard {
using namespace Render;
const V frost(143,250,255),blue(26,157,255),fire(255,22,28),hot(255,228,183);
void shot(Frame&f,V from,V impact,float a){
 if(a<-.41f||a>.13f)return;
 float p=sat(1+a/.365f);
 V head=mix(from,impact,p),dir=unit(impact-from);
 float k=s(.128,0,a);
 V tail=head-dir*(532*k);
 Chase::beam(f,tail,head,35,fire,.46*k);
 Chase::beam(f,tail,head,14,fire,.92*k);
 Chase::beam(f,tail+dir*(112*k),head,7,{255,92,50},k);
 Chase::beam(f,tail+dir*(167*k),head,3,hot,k);
 for(int i:{-1,1}){
    V shift=V(dir.y,-dir.x,0)*(i*22);
    Chase::beam(f,tail+shift,head+shift-dir*75,1.3f,hot,k*.61f);
 }
 glow(f,head.x,head.y,76,51,fire,k*.73f);
 glow(f,head.x,head.y,23,21,hot,k);
}
V warp(float x,float y){
 x-=950;y-=655;
 return V(x,y,0)*(1.f+3.17e-7f*(x*x+y*y));
}
void impactFX(Frame&f,V hit,float a,int n){
 if(a<-.0001f||a>1.77)return;
 a=max(a,0.f); V h=warp(hit.x,hit.y);
 float life=s(1.75f,.14f,a),r0=44+1178*a,r1=740*a-50,r2=523*a-115;
 float energy=n==1?.85f:1.f;
 float strength=life*energy,shock=pulse(a,.042,.096);
 #pragma omp parallel for schedule(static,8)
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
    V p=warp(x,y);float r=len(p-h);
    if(r>r0+226)continue;
    float ph=r-r0;
    float wide=bell(ph/115.f);
    float inner=bell((r-r1)/67.f)*s(0,160,r1);
    float wake=bell((r-r2)/31.f)*s(0,90,r2);
    float spread=s(185,-24,ph)*s(1520.f,305.f,r);
    float arc=bell(ph/8.f)+.42f*bell((ph+28)/3.f)+.57f*bell((r-r1)/5.f)+.37f*wake;
    float dx=92,dy=159.34867f;
    auto neighbor=[&](float k){
       float cx=(nearbyintf(p.x/dx-k)+k)*dx,cy=(nearbyintf(p.y/dy-k)+k)*dy;
       return p-V(cx,cy,0);
    };
    V q=neighbor(0),alt=neighbor(.5);
    if(dot(q,q)>dot(alt,alt))q=alt;
    float d=46-max(abs(q.x),abs(q.x)*.5f+.8660254f*abs(q.y));
    V center=p-q;
    float id=rnd(unsigned(lroundf(center.x/46)+501*(int)lroundf(center.y/79.67f)));
    float v=bell((len(center-h)-r0+106+170*id)/164.f);
    float edge=bell(d/1.55f)+.47f*bell(d/6.f)+.12f*bell((d-7)/.85f);
    float facets=(.32f+.68f*id)*(.12f+.76f*v+.24f*wide+.31f*inner+.36f*wake);
    float rim=edge*(.98f*wide+.84f*inner+.3f*wake+(.3f+.58f*id)*spread);
    float bright=arc+.74f*rim+.23f*wide+.32f*inner+.38f*v*id;
    V colour=mix(V(27,88+41*id,215),frost,sat(bright));
    float opacity=sat((.16f*spread+facets*spread+.29f*wide+.32f*inner+.2f*wake+rim+.76f*arc)*strength);
    f[y*W+x]=rgba(colour,opacity);
 }
 float x=hit.x,y=hit.y;
 glow(f,x,y,341,261,{12,146,251},.54f*life);
 glow(f,x,y,330,136,{255,91,58},.86f*shock);
 glow(f,x,y,773,8,frost,.78f*shock);
 glow(f,x,y,413,2,white,.99f*shock);
 // Secondary electric filaments travel along the membrane, followed by ballistic sparks.
 for(unsigned i=0;i<10;i++){
    float k=rnd(621*i+17*n);
    float theta=tau*(i+.54f*k)/10;
    V D(cosf(theta),sinf(theta),0),T(-D.y,D.x,0);
    V pt=hit;
    for(unsigned j=1;j<=16;j++){
       float reach=(14+26*k)*j;
       V q=hit+D*reach+T*((rnd(i*802+j*31+13*n)-.5f)*53+16*sinf(2*j+9*a));
       float u=bell((a-.069f-reach*.00049f)/.142f)*(.7f+.3f*sinf(54*a+i))*s(17,9,j);
       Chase::beam(f,pt,q,7,blue,u*.52f);
       Chase::beam(f,pt,q,1.65f,frost,u);
       Chase::beam(f,q,pt,1.3f,white,u*.86f);
       pt=q;
    }
 }
 for(unsigned i=0;i<123;i++){
    unsigned m=i*17+n*1111;
    float age=a-.095f*rnd(m+8),speed=225+1340*rnd(m);
    if(age<0)continue;
    float theta=rnd(m+1)*tau;
    V v(cosf(theta)*speed,sinf(theta)*speed-190,0);
    auto flight=[&](float u){return hit+v*(u/(1+.63f*u))+V(0,552*sq(u),0);};
    V p=flight(age),tail=flight(max(0.f,age-.025f-.049f*rnd(m+3)));
    float k=s(.54f+.79f*rnd(m+5),.10f,age),sz=.96f+2.41f*rnd(m+9);
    V glowCol=i%3?V(255,92,42):blue;
    Chase::beam(f,tail,p,sz*3.4f,glowCol,k*.63f);
    Chase::beam(f,tail,p,sz,i%3?hot:frost,k);
    glow(f,p.x,p.y,sz*1.22f,sz*1.22f,white,k);
 }
 float size=15+83*shock;
 glow(f,x,y,size*1.42f,size,white,.95f*shock);
 glow(f,x,y,117,87,frost,.32f*life);
}
void hits(Frame&shots,Frame&shield,float u){
 blank(shots);blank(shield);
 V a(1016,238,0),b(959,467,0);
 shot(shots,{2000,4,0},a,u-11/24.f);
 impactFX(shield,a,u-11/24.f,1);
 shot(shots,{-80,44,0},b,u-99/24.f);
 impactFX(shield,b,u-99/24.f,2);
}
void erase(Frame&route,float t,bool sweep=true){
 if(t<.43f)return;
 float v=s(.43f,.875f,t),line=mix(0,1082,v);
 #pragma omp parallel for
 for(int j=0;j<H;j++){
    float y=j+(rnd(j/12+265*frame)-.5f)*31;
    float m=s(line-21,line+24,y)*s(1,.21,v);
    for(int i=0;i<W;i++){
       auto& c=route[j*W+i];c.a=bt(c.a*m);
    }
 }
 if(sweep)glow(route,1372,line,321,6,frost,.93f*bump(0,.18,.50,.72,v));
}
}
