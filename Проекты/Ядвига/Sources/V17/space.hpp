#pragma once
#include <bits/stdc++.h>
#include <omp.h>
using namespace std;
constexpr float pi=M_PI, tau=2*M_PI;
inline float sat(float x){return clamp(x,0.f,1.f);}
inline float sq(float x){return x*x;}
inline float s(float a,float b,float x){x=sat((x-a)/(b-a));return x*x*(3-2*x);}
inline float bell(float x){return expf(-x*x);}
inline float ramp(float x,float a,float b){return s(a,b,x);}
inline float bump(float a,float b,float c,float d,float x){return s(a,b,x)*s(d,c,x);}
inline float ss(float x,float e){return copysignf(powf(abs(x),e),x);}
inline float rnd(unsigned n){n^=n>>16;n*=0x7feb352du;n^=n>>15;n*=0x846ca68bu;n^=n>>16;return (n&65535)/65535.f;}
struct V {
 float x=0,y=0,z=0;
 V()=default;
 V(float a,float b,float c):x(a),y(b),z(c){}
 V operator+(V p)const{return {x+p.x,y+p.y,z+p.z};}
 V operator-(V p)const{return {x-p.x,y-p.y,z-p.z};}
 V operator-()const{return {-x,-y,-z};}
 V operator*(float a)const{return {x*a,y*a,z*a};}
 V operator*(V p)const{return {x*p.x,y*p.y,z*p.z};}
 V operator/(float a)const{return *this*(1/a);}
 void operator+=(V a){x+=a.x;y+=a.y;z+=a.z;}
};
inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline float len(V a){return sqrtf(dot(a,a));}
inline V unit(V a){return a*(1.f/sqrtf(dot(a,a)+1.e-14f));}
inline V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
const V X(1,0,0),Y(0,1,0),Z(0,0,1),white(255,255,255);
template<class T> T mix(T a,T b,float f){return a+(b-a)*f;}
inline float fmax3(V a){return max(a.x,max(a.y,a.z));}
struct M {
 V a=X,b=Y,c=Z;
 V operator*(V p)const{return a*p.x+b*p.y+c*p.z;}
 M operator*(M q)const{return {*this*q.a,*this*q.b,*this*q.c};}
 V inv(V p)const{return {dot(a,p),dot(b,p),dot(c,p)};}
};
M rx(float a){float c=cosf(a),s=sinf(a);return {X,{0,c,s},{0,-s,c}};}
M ry(float a){float c=cosf(a),s=sinf(a);return {{c,0,-s},Y,{s,0,c}};}
M rz(float a){float c=cosf(a),s=sinf(a);return {{c,s,0},{-s,c,0},Z};}
M orient(V dir,V up=Z){V b=unit(dir),a=unit(cross(b,up));return {a,b,cross(a,b)};}
struct RGBA{uint8_t r,g,b,a;};
inline uint8_t bt(float v){return (uint8_t)clamp(v+.5f,0.f,255.f);}
inline RGBA rgba(V v,float a=1){return {bt(v.x),bt(v.y),bt(v.z),bt(a*255)};}
inline V rgb(RGBA c){return V(c.r,c.g,c.b);}
constexpr int W=1920,H=1080,N=W*H;
using Frame=vector<RGBA>;
float timeSec;int frame;
float pulse(float t,float at,float w){return bell((t-at)/w);}
float flash(float t){return pulse(t,.47,.12)+pulse(t,3.31,.085)+pulse(t,3.55,.13)+pulse(t,5.34,.13)+.48f*pulse(t,6.84,.11);}
struct Speech{float open=0,round=0,wide=0,smile=0;};
Speech words[180];
namespace Render {
enum Mat {SHELL,HEAD,BODY,PALM,STEEL,DARK,BLUE,TRIM,BULB,LENS,CORE,MASK,EYE,ENGINE,RUBBER,BOLT};
struct Object{
 V p,r;
 M m;
 Mat mat;
 float tag;
};
struct Node {V screen,n;};
struct Tri {int a,b,c,id;float inv;};
struct Sample {float depth=-1.e6;int id=-1;V n;};
vector<Object> obj;
vector<Node> v;
vector<Tri> tri;
vector<Sample> zbuf;
int res=1,w,h;
float zoom=1,offsetx=0,offsety=0,fl=2500;
V project(V p){float k=zoom*fl/(fl-p.z);return {W*.5f+offsetx+k*p.x,H*.5f+offsety-k*p.y,p.z};}
V unproject(float x,float y,float z){float k=(fl-z)/(zoom*fl);return {(x-W*.5f-offsetx)*k,(H*.5f+offsety-y)*k,z};}
void init(float k=1,float u=0,float d=0,int r=1){
 zoom=k;offsetx=u;offsety=d;res=r;w=W*r;h=H*r;
 obj.clear();tri.clear();v.clear();zbuf.assign(w*h,Sample{});
}
void face(int i,int j,int k){
 V a=v[i].screen,b=v[j].screen,c=v[k].screen;
 float det=(b.x-a.x)*(c.y-a.y)-(b.y-a.y)*(c.x-a.x);
 if(fabsf(det)<1e-6f)return;
 if(max({a.x,b.x,c.x})<0||min({a.x,b.x,c.x})>=w||max({a.y,b.y,c.y})<0||min({a.y,b.y,c.y})>=h)return;
 tri.push_back({i,j,k,int(obj.size())-1,1/det});
}
// Smooth parametric superellipsoids. Exponent 1 gives a sphere, lower
// values tighten the bevel. Rings and limb shells have local Y axes.
void part(V p,M m,V r,Mat mat,float e=1,float e2=1,float tag=0,int lod=0){
 int seg=lod?lod:int(clamp(fmax3(r)*.25f+12.f,16.f,72.f));seg=(seg+3)/4*4;
 obj.push_back({p,r,m,mat,tag});
 int k0=v.size(),rows=seg/2;
 vector<float> ax(seg+1),az(ax),nx(ax),nz(ax);
 auto snap=[](float a){return fabsf(a)<1.e-6f?0.f:a;};
 for(int i=0;i<=seg;i++){
   float a=2*pi*i/seg,cs=snap(cosf(a)),sn=snap(sinf(a));
   ax[i]=ss(cs,e2);az[i]=ss(sn,e2);nx[i]=ss(cs,2-e2);nz[i]=ss(sn,2-e2);
 }
 for(int j=0;j<=rows;++j){
   float t=pi*(j/float(rows)-.5f),c=snap(cosf(t)),sn=snap(sinf(t));
   float rr=ss(c,e),nr=ss(c,2-e),y=ss(sn,e),ny=ss(sn,2-e);
   for(int i=0;i<=seg;i++){
    V q=V(ax[i]*rr,y,az[i]*rr)*r;
    V n=unit(V(nx[i]*nr/r.x,ny/r.y,nz[i]*nr/r.z));
    V b=project(p+m*q);
    v.push_back({{(b.x*res-.5f),(b.y*res-.5f),b.z},m*n});
    if(i>0&&j>0){
      int k=k0+j*(seg+1)+i;
      face(k-1,k-seg-2,k);face(k,k-seg-2,k-seg-1);
    }
   }
 }
}
void orb(V p,float r,Mat mat){part(p,{},V(r,r,r),mat);}
void bone(V a,V b,float radius,Mat mat,float e=.45f){part((a+b)*.5f,orient(b-a),{radius,len(b-a)*.5f,radius},mat,e);}
void raster(){
 // Disjoint horizontal bands give repeatable depth tests without locks.
 const int band=32;int B=(h+band-1)/band;vector<vector<int>> rows(B);
 for(int j=0;j<int(tri.size());j++){
  auto &f=tri[j];float a=v[f.a].screen.y,b=v[f.b].screen.y,c=v[f.c].screen.y;
  int lo=max(0,int(min({a,b,c}))/band),hi=min(B-1,int(max({a,b,c}))/band);
  for(int n=lo;n<=hi;n++)rows[n].push_back(j);
 }
 #pragma omp parallel for schedule(dynamic,1)
 for(int strip=0;strip<B;strip++)for(int j:rows[strip]){
   Tri f=tri[j];auto &a=v[f.a],&b=v[f.b],&c=v[f.c];
   V p=a.screen,q=b.screen,t=c.screen,u=q-p,d=t-p;
   int ya=max(strip*band,int(min({p.y,q.y,t.y}))),yb=min(min(h,(strip+1)*band)-1,int(max({p.y,q.y,t.y})));
   int xa=max(0,int(min({p.x,q.x,t.x}))),xb=min(w-1,int(max({p.x,q.x,t.x})));
   float hx=f.inv*d.y,hy=-f.inv*u.y;
   for(int y=ya;y<=yb;y++){
     float sx=(y-p.y)*(-d.x*f.inv),sy=(y-p.y)*(u.x*f.inv);
     for(int x=xa;x<=xb;++x){
       float f1=(x-p.x)*hx+sx,f2=(x-p.x)*hy+sy,f0=1-f1-f2;
       if(min(f0,min(f1,f2))<-.000009f)continue;
       float dep=p.z+u.z*f1+d.z*f2; Sample &a0=zbuf[y*w+x];
       if(a0.depth>=dep)continue;
       a0={dep,f.id,a.n*f0+b.n*f1+c.n*f2};
     }
   }
 }
}
}
