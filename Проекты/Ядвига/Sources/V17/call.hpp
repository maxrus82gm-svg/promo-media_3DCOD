#pragma once
#include "material.hpp"
// Small subset of the stable libcairo ABI, ARGB32 byte order on little-endian Linux.
extern "C" {
struct cairo; struct surf;
struct Ext {double x,y,w,h,xa,ya;};
surf* cairo_image_surface_create_for_data(unsigned char*,int,int,int,int);
cairo* cairo_create(surf*); void cairo_destroy(cairo*);
void cairo_surface_flush(surf*);void cairo_surface_destroy(surf*);
void cairo_set_source_rgba(cairo*,double,double,double,double);
void cairo_move_to(cairo*,double,double);void cairo_line_to(cairo*,double,double);
void cairo_curve_to(cairo*,double,double,double,double,double,double);
void cairo_arc(cairo*,double,double,double,double,double);
void cairo_new_path(cairo*);void cairo_close_path(cairo*);void cairo_set_line_width(cairo*,double);
void cairo_stroke(cairo*);void cairo_fill(cairo*);void cairo_set_line_cap(cairo*,int);
void cairo_save(cairo*);void cairo_restore(cairo*);void cairo_translate(cairo*,double,double);
void cairo_rotate(cairo*,double);void cairo_scale(cairo*,double,double);
void cairo_show_text(cairo*,const char*);void cairo_text_extents(cairo*,const char*,Ext*);
void cairo_select_font_face(cairo*,const char*,int,int);void cairo_set_font_size(cairo*,double);
}
inline void over(RGBA& d,RGBA c){
 if(!c.a)return;
 if(c.a==255||!d.a){d=c;return;}
 float f=c.a/255.f,b=d.a/255.f*(1-f);
 d=rgba((rgb(c)*f+rgb(d)*b)/(b+f),b+f);
}
void over(Frame& d,const Frame& a){
 #pragma omp parallel for
 for(int i=0;i<N;i++)over(d[i],a[i]);
}
void glow(Frame& dst,float x,float y,float u,float v,V c,float a){
 if(a<.002)return;
 for(int j=max(0,int(y-2.5f*v));j<min(H,int(y+2.5f*v+1));j++){
   float b=bell((y-j)/v)*a;
   for(int i=max(0,int(x-2.5f*u));i<min(W,int(x+2.5f*u+1));i++)
     over(dst[j*W+i],rgba(c,b*bell((i-x)/u)));
 }
}
struct Draw {
 Frame& f;
 cairo* cr;surf* buf;
 Draw(Frame& pic):f(pic){
    buf=cairo_image_surface_create_for_data((unsigned char*)f.data(),0,W,H,W*4);
    cr=cairo_create(buf);cairo_set_line_cap(cr,1);
 }
 ~Draw(){
    cairo_surface_flush(buf);cairo_destroy(cr);cairo_surface_destroy(buf);
    #pragma omp parallel for
    for(int i=0;i<N;i++)if(f[i].a>0&&f[i].a<255)f[i]=rgba(rgb(f[i])*(255.f/f[i].a),f[i].a/255.f);
 }
 void color(V p,float a){cairo_set_source_rgba(cr,p.z/255,p.y/255,p.x/255,sat(a));}
 void arc(float x,float y,float r,float w,V col,float alpha=1,float a=0,float b=tau){
    color(col,alpha);cairo_new_path(cr);cairo_arc(cr,x,y,r,a,b);
    if(w){cairo_set_line_width(cr,w);cairo_stroke(cr);}else cairo_fill(cr);
 }
 void line(float x,float y,float x2,float y2,float w,V c,float a){
   color(c,a);cairo_move_to(cr,x,y);cairo_line_to(cr,x2,y2);
   cairo_set_line_width(cr,w);cairo_stroke(cr);
 }
 void title(const char* str,float y,int size,V col,int bold){
   cairo_select_font_face(cr,"DejaVu Sans",0,bold);cairo_set_font_size(cr,size);
   Ext e;cairo_text_extents(cr,str,&e);color(col,1);
   cairo_move_to(cr,round(960-e.x-.5*e.w),y);cairo_show_text(cr,str);
 }
 void receiver(int x,int y,bool pick,float ring,float scale){
   V fill=pick?V(20,198,133):V(237,64,88);
   arc(x,y,71+ring*19,2,fill,.23+.47*ring);
   arc(x,y,65*scale,0,fill);
   arc(x,y,64*scale,1.5,white,.4,pi+.26,2*pi-.25);
   cairo_save(cr); cairo_translate(cr,x,y);cairo_rotate(cr,pick?2.32:0);
   cairo_scale(cr,scale,scale);color(white,1);
   cairo_move_to(cr,-35,8);
   cairo_curve_to(cr,-35,-23,35,-23,35,8);
   cairo_curve_to(cr,35,17,27,12,19,9);
   cairo_curve_to(cr,14,7,21,1,14,-2);
   cairo_curve_to(cr,7,-5,-7,-5,-14,-2);
   cairo_curve_to(cr,-21,1,-14,7,-19,9);
   cairo_curve_to(cr,-27,12,-35,17,-35,8);
   cairo_close_path(cr);cairo_fill(cr);cairo_restore(cr);
 }
};
void field(Frame& bg){
 #pragma omp parallel for
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
   float x=(i-960)/960.f,y=j/1080.f,k=sq(x)+sq((y-.28f)*1.72f);
   V c=V(4,9,27)+V(13,58,98)*bell(k*2.f)+V(6,17,32)*bell((y-.41f)/.48f);
   c+=V(7,32,44)*bell((x+1.1f)/.54f)*bell((y-.9f)/.41f);
   c+=V(32,15,56)*bell((x-1.15f)/.64f)*bell((y-.18f)/.55f);
   c+=white*((rnd(j*W+i)-.5f)*.006f);bg[j*W+i]=rgba(c);
 }
 for(int i=0;i<170;i++){
    float x=W*rnd(2+i*5),y=H*rnd(1+i*5),r=.62+1.7*sq(rnd(4+i*5));
    if(abs(x-960)>335)glow(bg,x,y,r,r,{163,220,255},.11+.52*rnd(i*5+3));
 }
}
void call(Frame& ui,const Frame& icon,float t){
 t=min(3.f,t);
 float ring=0;
 V cyan(87,226,255),aqua(188,239,255);
 constexpr int cy=336;
 {
  Draw d(ui);
  for(float at:{.42f,1.95f}){
    float q=t-at;
    ring+=pulse(q,.11,.109)+.63f*pulse(q,.33,.109);
    for(float shift:{0.f,.18f}){
      float r=s(0,.84,q-shift);
      d.arc(960,cy,209+104*r,2.9f-r,cyan,.68f*(1-r)*s(0,.11,q-shift));
    }
  }
  for(float side:{-1.f,1.f}){
    for(int j=0;j<52;j++){
      float x=960+side*(364+12*j);
      float env=s(0,8,j)*s(52,39,j);
      float h=2+env*(3+.5f*(1+sinf(j*.32f+t*1.6f))*(8+50*ring)*(.56f+.44f*sinf(j*3.83f+.4f*t)));
      d.line(x,cy-h,x,cy+h,3,cyan,.56f*env);
    }
  }
  d.arc(960,cy,213,1,cyan,.5);
  d.arc(960,cy,197,0,{10,36,72});
  d.arc(960,cy,196,3,cyan,.85);
  for(int i=0;i<2;i++){
     float a=.49*t+pi*i+.29;
     d.arc(960,cy,213,4,cyan,1,a,a+.72f);d.arc(960+213*cosf(a+.72),cy+213*sinf(a+.72),5,0,aqua);
  }
  d.title("Квант",683,103,white,1);
  d.title("Входящий вызов",757,46,aqua,0);
  d.receiver(804,901,false,0,1);
  d.receiver(1116,901,true,ring,1+.055*ring);
 }
 glow(ui,960,cy,137,137,V(28,132,243),.33+.13*ring);
 glow(ui,1116,901,91,91,V(71,255,212),.11*ring);
 // The avatar is the same 3D model as the live shot, at half resolution.
 for(int j=0;j<H/2;j++)for(int i=0;i<W/2;i++){
   int x=480+i,y=cy-259+j; if(y<0||y>=H)continue;
   V color;int count=0;
   for(int n:{0,1,W,W+1}){auto c=icon[2*(j*W+i)+n];count+=c.a;color+=rgb(c)*float(c.a);}
   if(count)over(ui[y*W+x],rgba(color/float(count),count/1020.f));
 }
}
