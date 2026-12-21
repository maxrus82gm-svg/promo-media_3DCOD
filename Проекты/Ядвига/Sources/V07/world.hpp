#pragma once
#include <bits/stdc++.h>
#include <omp.h>
using namespace std;
using byte8=unsigned char;
using ptr=void*;
extern "C" {
 ptr cairo_image_surface_create_for_data(byte8*,int,int,int,int);ptr cairo_create(ptr);
 void cairo_surface_destroy(ptr);void cairo_destroy(ptr);void cairo_surface_flush(ptr);
 void cairo_set_source_rgba(ptr,double,double,double,double);void cairo_set_source(ptr,ptr);
 void cairo_set_line_width(ptr,double);void cairo_set_line_cap(ptr,int);void cairo_set_line_join(ptr,int);
 void cairo_save(ptr);void cairo_restore(ptr);void cairo_translate(ptr,double,double);void cairo_rotate(ptr,double);void cairo_scale(ptr,double,double);
 void cairo_move_to(ptr,double,double);void cairo_line_to(ptr,double,double);void cairo_close_path(ptr);void cairo_fill(ptr);void cairo_stroke(ptr);void cairo_new_path(ptr);
 void cairo_curve_to(ptr,double,double,double,double,double,double);
 void cairo_arc(ptr,double,double,double,double,double);void cairo_rectangle(ptr,double,double,double,double);
 void cairo_paint(ptr);void cairo_clip(ptr);
 ptr cairo_pattern_create_radial(double,double,double,double,double,double);ptr cairo_pattern_create_linear(double,double,double,double);
 void cairo_pattern_add_color_stop_rgba(ptr,double,double,double,double,double);void cairo_pattern_destroy(ptr);
}
constexpr int W=1920,H=1080,L=1024;
constexpr double pi=M_PI,TAU=pi*2;
constexpr int Scarlet=0xff163e, Fire=0xff573d, Aqua=0x35eaff, Ice=0xc3faff, White=0xfff1dc, Dark=0x060b1c;
int frame;double t;
inline double sat(double x){return clamp(x,0.,1.);}
inline double sq(double x){return x*x;}
inline double G(double x){return abs(x)>3.6?0:exp(-x*x);}
inline double s(double a,double b,double x){x=sat((x-a)/(b-a));return x*x*(3-2*x);}
inline double e(double a,double b){return s(a,b,t);}
inline double beat(double a,double w){return G((t-a)/w);}
inline double frac(double x){return x-floor(x);}
inline double R(unsigned x){x+=124871;x^=x>>16;x*=0x7feb352d;x^=x>>15;x*=0x846ca68b;x^=x>>16;return x/4294967296.;}
inline double lerp(double a,double b,double u){return a+(b-a)*u;}
struct P{
 double x=0,y=0;
 P operator+(P q)const{return{x+q.x,y+q.y};}P operator-(P q)const{return{x-q.x,y-q.y};}
 P operator*(double a)const{return{x*a,y*a};}
};
P rot(P a,double r){return {a.x*cos(r)-a.y*sin(r),a.y*cos(r)+a.x*sin(r)};}
P lerp(P a,P b,double u){return a+(b-a)*u;}
struct V{
 double x,y,z;
 V operator+(V q)const{return{x+q.x,y+q.y,z+q.z};}
 V operator*(double a)const{return{x*a,y*a,z*a};}
 V rx(double a)const{return{x,y*cos(a)-z*sin(a),z*cos(a)+y*sin(a)};}
 V ry(double a)const{return{x*cos(a)+z*sin(a),y,z*cos(a)-x*sin(a)};}
 V rz(double a)const{return{x*cos(a)-y*sin(a),x*sin(a)+y*cos(a),z};}
 V norm()const{return *this*(1./sqrt(x*x+y*y+z*z));}
 P project(P p,double sc,double focus=1500)const{return p+P{x,y}*(sc*focus/(focus-z));}
};
struct Col{
 double r=0,g=0,b=0;
 Col operator+(Col a)const{return{r+a.r,g+a.g,b+a.b};}
 Col operator-(Col a)const{return{r-a.r,g-a.g,b-a.b};}
 Col operator*(double a)const{return{r*a,g*a,b*a};}
};
Col clr(int x){return {double(x>>16&255),double(x>>8&255),double(x&255)};}
Col mix(Col a,Col b,double t){return a+(b-a)*t;}
inline int lim(double a){return a<=0?0:(a>=255?255:int(a+.5));}
int rgb(Col a){return lim(a.r)*65536+lim(a.g)*256+lim(a.b);}
int blend(int a,int b,double t){return rgb(mix(clr(a),clr(b),sat(t)));}
struct Pix{byte8 b,g,r,a;};
struct Frame{Pix data[H][W];Pix*operator[](int i){return data[i];}void clear(){memset(data,0,sizeof(data));}};
Frame bg,fx,hero,fg,master;
ptr cr,sf;
void bind(Frame& f){sf=cairo_image_surface_create_for_data((byte8*)&f,0,W,H,4*W);cr=cairo_create(sf);cairo_set_line_cap(cr,1);cairo_set_line_join(cr,1);}
void done(){cairo_surface_flush(sf);cairo_destroy(cr);cairo_surface_destroy(sf);}
void save(double x=0,double y=0,double a=0,double z=1){cairo_save(cr);cairo_translate(cr,x,y);if(a)cairo_rotate(cr,a);if(z!=1)cairo_scale(cr,z,z);}
void restore(){cairo_restore(cr);}
void ink(int c,double a=1){Col q=clr(c);cairo_set_source_rgba(cr,q.r/255.,q.g/255.,q.b/255.,sat(a));}
void stop(ptr p,double u,int c,double a){auto z=clr(c);cairo_pattern_add_color_stop_rgba(p,u,z.r/255.,z.g/255.,z.b/255.,sat(a));}
void gradient(P a,P b,int c,int d,double f=1){
 ptr p=cairo_pattern_create_linear(a.x,a.y,b.x,b.y);stop(p,0,c,f);stop(p,1,d,f);cairo_set_source(cr,p);cairo_pattern_destroy(p);
}
void glow(double x,double y,double r,int c,double a,double aspect=1){
 if(a<.001||r<.3)return;
 save(x,y);cairo_scale(cr,1,aspect);ptr p=cairo_pattern_create_radial(0,0,0,0,0,r);
 stop(p,0,c,a);stop(p,.21,c,.66*a);stop(p,.51,c,.20*a);stop(p,.8,c,.036*a);stop(p,1,c,0);
 cairo_set_source(cr,p);cairo_pattern_destroy(p);cairo_rectangle(cr,-r,-r,2*r,2*r);cairo_fill(cr);restore();
}
void move(P p){cairo_move_to(cr,p.x,p.y);}void seg(P p){cairo_line_to(cr,p.x,p.y);}
void stroke(double w,int c,double a){cairo_set_line_width(cr,w);ink(c,a);cairo_stroke(cr);}
void line(P a,P b,double w,int c,double alpha=1.){if(alpha<.002||w<=0)return;move(a);seg(b);stroke(w,c,alpha);}
void dot(P p,double r,int c,double a=1){if(a<=.001||r<=0)return;ink(c,a);cairo_arc(cr,p.x,p.y,r,0,TAU);cairo_fill(cr);}
void arc(P p,double r,double w,int c,double a=1,double start=0,double end=TAU){
 if(a<=.002||r<=0||end-start<.0001)return;cairo_arc(cr,p.x,p.y,r,start,end);stroke(w,c,a);
}
void box(double x,double y,double w,double h,int c,double a=1){ink(c,a);cairo_rectangle(cr,x,y,w,h);cairo_fill(cr);}
void path(double x,double y,double w,double h,double r){
 r=min(r,.499*min(w,h));cairo_arc(cr,x+w-r,y+r,r,-pi/2,0);cairo_arc(cr,x+w-r,y+h-r,r,0,pi/2);
 cairo_arc(cr,x+r,y+h-r,r,pi/2,pi);cairo_arc(cr,x+r,y+r,r,pi,1.5*pi);cairo_close_path(cr);
}
void rect(double x,double y,double w,double h,double r,int c,double a=1,double pen=0){
 path(x,y,w,h,r);if(pen>0)stroke(pen,c,a);else{ink(c,a);cairo_fill(cr);}
}
void shiny(double x,double y,double w,double h,double r,int a,int b,double alpha=1){
 path(x,y,w,h,r);gradient({x,y},{x+.09*w,y+h},a,b,alpha);cairo_fill(cr);
}
void poly(initializer_list<P> q,int c,double a=1,double w=0){
 move(*q.begin());for(auto p:q)seg(p);cairo_close_path(cr);
 if(w>0)stroke(w,c,a);else{ink(c,a);cairo_fill(cr);}
}
void neon(P a,P b,double w,int c,double f=1){
 line(a,b,13*w,c,.04*f);line(a,b,5*w,c,.11*f);
 line(a,b,1.9*w,c,.67*f);line(a,b,.68*w,blend(c,0xffffff,.69),.96*f);
}
void flare(P p,double r,int c,double a=1){
 glow(p.x,p.y,r,c,a);glow(p.x,p.y,r*1.85,c,.83*a,.066);glow(p.x,p.y,r*.33,White,a,.12);dot(p,max(1.,r*.022),White,a);
}
void burst(P p,double life,int count,int c,double speed=490,double gravity=160){
 if(life<0||life>2)return;
 for(int i=0;i<count;i++){
  double a=R(i*17)*TAU,v=speed*(.16+R(i+644)*1.4),age=life*(.6+1.15*R(i+231)),f=s(1,.09,age);
  if(f==0)continue;
  P d={cos(a)*v,sin(a)*v};
  P q=p+d*(age*(1.-.27*age))+P{0.,gravity*age*age};
  P tail=q-d*(.006+.058*R(i+1234)*f);
  line(q,tail,1.1+7*pow(R(i+45),5),c,.38*f);
  line(q,tail,.6+1.9*R(i*5+80),blend(c,White,.64*R(73+i)),f);
 }
}
struct Control{double jaw,width,round,tuck,smile,amp;};
Control keys[624],vo;
struct Pose{
 int id=-1;
 P eye,focus;double scale=1,roll=0,tilt=0,pitch=0,nod=0,yaw=0,swing=0,wind=0,brow=0,blink=0,gx=0,gy=0,grin=0;
 P map(P p)const{return focus+rot(p-eye,roll)*scale;}
 P unmap(P p)const{return eye+rot((p-focus)*(1/scale),-roll);}
} cam;
int cut;
constexpr int cuts[]={0,48,119,192,224,248,291,339,387,439,471,529,566,617,624};
double local,progress;
constexpr P refs[]={{561.5,308},{546,352},{550,386},{597,299}};
double tick;
void pose(double offset=0){
 cut=upper_bound(begin(cuts),end(cuts),frame)-cuts-1;
 tick=clamp(frame+offset,double(cuts[cut]),double(cuts[cut+1]-1));
 t=tick/24.;
 local=(tick-cuts[cut])/24.;progress=(tick-cuts[cut])/(cuts[cut+1]-cuts[cut]);
 int i=int(tick);auto a=keys[i],b=keys[min(i+1,623)];double w=tick-i;
 vo={lerp(a.jaw,b.jaw,w),lerp(a.width,b.width,w),lerp(a.round,b.round,w),
     lerp(a.tuck,b.tuck,w),lerp(a.smile,b.smile,w),lerp(a.amp,b.amp,w)};
 cam={};double u=progress,k=s(0,1,u),f=e(0,.52);
 auto setup=[](int id,double x,double y,double z,double roll){cam.id=id;cam.eye=refs[id];cam.focus={x,y};cam.scale=z;cam.roll=roll;};
 double tap=beat(3.4,.19)+beat(4.29,.13)+beat(8.86,.109)+beat(9.24,.09);
 double laugh=beat(24.8,.088)+beat(25.102,.096)+beat(25.43,.125);
 double nod=beat(.82,.17)-beat(1.32,.27)+beat(2.42,.18)+beat(4.06,.17)-beat(4.42,.22)+beat(6.14,.26)-beat(7.16,.31)+beat(13.47,.2)-beat(14.02,.3)+beat(16.46,.24)-beat(17.19,.3)+beat(22.68,.26)-beat(23.29,.2);

 cam.nod=(1.1*sin(3.55*t)+7*nod-3)*f;

 cam.wind=(2.7*sin(4.21*t)+2.2*cos(6.1*t))*f;
 cam.blink=0;for(double a:{.36,1.87,3.28,4.76,6.67,8.16,12.47,13.72,16.68,18.06,22.42,23.92})cam.blink=max(cam.blink,s(a-.095,a,t)*s(a+.134,a+.02,t));
 cam.brow=1.45*sin(4.14*t)+3.6*nod-1.75*vo.amp;
 cam.gx=1.2*sin(3*t);cam.gy=.7*cos(t*3);
 cam.grin=.15+.2*vo.smile+.95*beat(1.57,.62)+.61*beat(4.59,.55)+.9*beat(7.47,.55)+.9*e(23,24.45);
 switch(cut){
 case 0:{
   double z=19.9583333,r=1-exp(-5.7*(z-19.37));
   setup(0,lerp(1348+7*sin(15*z)-20*r,1060,k),lerp(457+22*r,393,k),lerp(2.03-.32*r,2.69,k),-.043*k);
   cam.gx=-6*f+12*e(.3,.55)-4*e(1.12,1.23);cam.gy=3*f-5*e(.36,.61);
   cam.nod-=7*e(.23,.92);cam.brow-=8*beat(1.31,.43);break;}
 case 1:
   setup(0,1252-97*k,349-40*k+9*beat(3.5,.55),.989+.182*u+.086*k,-.038+.075*k);
   cam.swing=.83*(1-tap)+.14*beat(3.72,.12);cam.gx-=6*e(2.1,2.3)*e(4.45,4.25);cam.gy+=4*e(2.2,2.45)*e(4.41,4.22);
   break;
 case 2:{
   double jump=beat(5.13,.28);
   setup(1,1346-76*k+30*jump,388-59*k+6*jump,1.57+.19*k,.066*cos(3*u));
   cam.swing=-.055+.132*e(5.38,6.10)-.144*e(6.38,6.94)+.123*beat(7.42,.28);cam.gx-=5*e(5.81,6.01)*e(6.75,6.46);cam.gy+=4*beat(6.21,.49);cam.wind+=3;break;}
 case 3:
   setup(0,1424-257*k,33-203*k,2.08+.34*k,-.058);
   cam.swing=(1-tap)*(.83+.125*beat(9.,.21));cam.gx=-5;cam.gy=4;break;
 case 6:{
   double anticipation=beat(12.75,.25),swing=e(12.84,13.4);
   setup(2,1264-228*u,421-114*swing+66*anticipation,1.55+.46*e(13.12,14.14),.064-.168*swing);
   cam.swing=.025+.145*anticipation-.196*swing;cam.wind+=8*sin(6*t);cam.grin=.22;
   break;}
 case 8:{
   double pull=beat(16.64,.32),push=e(16.69,17.27);
   setup(3,1338+93*pull-157*push,379+18*pull-21*push,1.46+.32*push,.052-.091*k);
   cam.swing=-.071*pull+.085*push;cam.wind+=12*push;cam.grin=.07;break;}
 case 11:
   setup(0,1468-38*k,323-17*k,1.01+.265*k,.049-.085*k);cam.gx=4;cam.swing=.21+.50*e(22.12,22.62)-.3*e(23.,23.45);break;
 case 12:{
   // Settle the camera, the base of the skull and the gaze before the first ha.
   double z=e(23.59,24.48);
   setup(0,lerp(1170,1018,z),lerp(423,394,z),2.06+.438*z,.014-.035*z);
   cam.nod=-4.2*z;cam.gx=3-2*z;cam.gy=-.6;cam.grin=.66+.46*z+.16*laugh;
   cam.brow=1-5.2*z+1.4*laugh;break;}
 }

 if(cam.id<0)return;
 cam.pitch=-cam.nod*.002;
 cam.yaw=cam.tilt=0.;
 switch(cut){
   case 0: // The gaze leaves the control surface and finds the audience.
     cam.yaw=.148*e(.32,1.17)-.042*e(1.28,1.85);
     cam.tilt=.057*e(.4,1.38)-.013*e(1.4,1.96);
     cam.pitch+=.012*e(.31,1.27);
     break;
   case 1: // Glance down to tap, then back at the audience.
     cam.yaw=.093-.201*e(2.16,2.96)+.045*beat(3.75,.34)+.171*e(4.3,4.88);
     cam.tilt=.049-.111*e(2.37,3.1)+.064*e(4.24,4.89);
     cam.pitch+=-.045*e(2.47,3.21)+.056*e(4.3,4.94);
     break;
   case 2:
     cam.yaw=.072-.186*e(5.5,6.29)+.237*e(6.4,7.25)-.044*e(7.36,7.86);
     cam.tilt=.011-.073*e(5.7,6.48)+.127*e(6.53,7.52);
     break;
   case 3:cam.yaw=-.067-.039*e(8.08,8.74);cam.tilt=-.04;break;
   case 6:
     cam.yaw=.084-.177*e(12.44,13.22)+.142*e(13.31,14.03);
     cam.tilt=.015+.041*beat(12.77,.32)-.060*e(12.85,13.42);
     break;
   case 8:
     cam.yaw=.058-.184*e(16.39,17.31)+.049*e(17.37,18.1);
     cam.tilt=.058*beat(16.61,.41)-.065*e(16.81,17.37);
     break;
   case 11:
     cam.yaw=-.08+.203*e(22.16,23.18);
     cam.tilt=-.043+.106*e(22.25,23.39);
     break;
   case 12:
     cam.yaw=.109-.085*e(23.62,24.46);
     cam.tilt=.044-.073*e(23.74,24.43);
     cam.pitch+=.014*e(23.82,24.43);
     break;
 }
 // Keep projected yaw within the information provided by each view.
 cam.yaw*=.53;cam.tilt*=.68;cam.pitch*=.68;
 cam.gx*=.77;cam.gy*=.72;
 cam.wind=clamp(cam.wind*.61,-4.4,4.4);
}
