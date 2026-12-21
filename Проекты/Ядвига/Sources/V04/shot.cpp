#include <cmath>
#include <cstdint>
#include <cstdio>
#include <algorithm>
#include <vector>
#include <cstdlib>
#include <cstring>
using namespace std;
using b=unsigned char;
constexpr double pi=M_PI;
constexpr int W=1920,H=1080,N=1024;
struct Col { float r,g,b; Col operator+(Col c)const{return {r+c.r,g+c.g,b+c.b};} Col operator*(float s) const{return {r*s,g*s,b*s};} };
inline Col mix(Col a,Col c,float k){return a*(1-k)+c*k;}
inline double clamp1(double x){return max(0.,min(1.,x));}
inline double s(double a,double b,double x){x=clamp1((x-a)/(b-a));return x*x*(3-2*x);}
inline double sq(double x){return x*x;}
inline double G(double x){return exp(-x*x);}
using ptr=void*;
extern "C" {
ptr cairo_image_surface_create_for_data(b*,int,int,int,int); ptr cairo_create(ptr);
void cairo_destroy(ptr);void cairo_surface_destroy(ptr);void cairo_surface_flush(ptr);
void cairo_set_source_rgba(ptr,double,double,double,double);void cairo_set_source(ptr,ptr);void cairo_set_line_width(ptr,double);void cairo_set_line_cap(ptr,int);
void cairo_arc(ptr,double,double,double,double,double);void cairo_move_to(ptr,double,double);void cairo_line_to(ptr,double,double);
void cairo_fill(ptr);void cairo_stroke(ptr);void cairo_save(ptr); void cairo_restore(ptr);
void cairo_select_font_face(ptr,const char*,int,int);void cairo_set_font_size(ptr,double);void cairo_show_text(ptr,const char*);
ptr cairo_pattern_create_linear(double,double,double,double);
void cairo_pattern_add_color_stop_rgba(ptr,double,double,double,double,double);
void cairo_pattern_destroy(ptr);void cairo_translate(ptr,double,double);void cairo_scale(ptr,double,double);
}
ptr cr; b pixels[H][W][4], raw[N][N][3]; Col photo[N][N], bg[H][W];float alpha0[N][N];
double t,zoom,ox,oy;
void color(int hex,double a=1){cairo_set_source_rgba(cr,(hex>>16)/255.,(hex>>8&255)/255.,(hex&255)/255.,a);}
void dot(double x,double y,double r,int hex,double a){color(hex,a);cairo_arc(cr,x,y,r,0,2*pi);cairo_fill(cr);}
void ln(double x,double y,double u,double v,double w,int hex,double a){color(hex,a);cairo_set_line_width(cr,w);cairo_move_to(cr,x,y);cairo_line_to(cr,u,v);cairo_stroke(cr);}
void word(const char *str,double x,double y,double size,double k,bool blue=false,bool heavy=true){
 if(k<=0)return;
 cairo_select_font_face(cr,"Manrope",0,heavy);cairo_set_font_size(cr,size);
 if(blue){ptr p=cairo_pattern_create_linear(x,y,x+530,y-110);cairo_pattern_add_color_stop_rgba(p,0,.115,.24,.76,k);cairo_pattern_add_color_stop_rgba(p,.65,.025,.445,.878,k);cairo_pattern_add_color_stop_rgba(p,1,.0,.615,.8,k);cairo_set_source(cr,p);cairo_pattern_destroy(p);}else color(0x112953,k);
 cairo_move_to(cr,x,y);cairo_show_text(cr,str);
}
void setup(){
 FILE*f=fopen("char.rgb","rb");if(fread(raw,1,sizeof(raw),f)!=sizeof(raw))exit(4);fclose(f);
 for(int y=0;y<N;y++)for(int x=0;x<N;x++){
   auto a=raw[y][x];photo[y][x]={(float)a[0],(float)a[1],(float)a[2]};
   double v=min({a[0],a[1],a[2]});double sat=max({a[0],a[1],a[2]})-v;
   double inside=s(1.08,.8,sq((x-585)/232.)+sq((y-407)/278.));
   if(y>625&&x>412&&x<721)inside=max(inside,s(625,686,y)*s(411,438,x)*s(682,660,x)*s(1454,1442,x+.926*y));

   if (x>=330&&x<=414&&y<798&&y>784-.67*(x-308))inside=1;
   if (x>728&&x<765&&y>848)inside=1;
   if (x<320&&y<455)inside=0;
   if(y>520&&sat<12&&v>166) sat*=.42; if(y>=460&&y<680&&x>305&&x<365) inside=0;
   if(x<320&&y<565&&y>442&&a[0]>a[2])inside=max(inside,s(6,26,sat));
   alpha0[y][x]=max(inside,max(s(213,172,v),s(6,19,sat)));
   if(x<317&&y<450) alpha0[y][x]=s(8,40,a[2]-a[0])*s(313,278,x);

 }

 for(int y=670;y<961;y++){
   int last=0;
   for(int x=115;x<851;x++)if(alpha0[y][x]>.88){
     if((y>774||x>415||x<280) && x-last<=50 && !((x>650&&x<744)||(x>=383&&x<456)))for(int g=last;g<x;g++)alpha0[y][g]=1;
     last=x;
   }
 }
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
   double X=x/(double)W,Y=y/(double)H;
   double d=hypot((x-1340)*.96,y-527);
   Col c=mix({243,250,255},{198,235,255},clamp1(.65*X+Y*.55));
   c=mix(c,{176,196,255},.66*G((X-.99)/.27)*G(Y/.42));
   c=mix(c,{123,216,255},.59*G((d-542)/165));
   c=mix(c,{255,255,255},.86*G((X-.175)/.35)*G((Y-.47)/.55));
   c=mix(c,{255,255,255},.55*G((d-562)/25)+.35*G((d-710)/90));
   c=mix(c,{252,254,255},.66*G((d-560)/3)+.6*G((d-624)/2)+.5*G((d-752)/1.7));
   bg[y][x]=c;
 }
}
template<class T>T sample(T(&buf)[N][N],double x,double y){
 int u=int(x),v=int(y);float dx=x-u,dy=y-v;
 return (buf[v][u]*(1-dx)+buf[v][u+1]*dx)*(1-dy)+(buf[v+1][u]*(1-dx)+buf[v+1][u+1]*dx)*dy;
}
void pix(int x,int y,Col p){b *dst=pixels[y][x];dst[0]=clamp(p.b+.5f,0.f,255.f);dst[1]=clamp(p.g+.5f,0.f,255.f);dst[2]=clamp(p.r+.5f,0.f,255.f);dst[3]=255;}
void rotate(double&x,double&y,double cx,double cy,double a){double u=x-cx,v=y-cy,c=cos(a),d=sin(a); x=cx+c*u+d*v;y=cy+c*v-d*u;}
#include "face.hpp"
void eyelid(Col&q,double x,double y,bool right,double k){
 double cx=side?(right?571:444):(right?601:461),cy=side?(right?258:286):(right?383:415);
 double X=x-cx,Y=y-cy;double u=(.978*X-.207*Y)/(side?(right?29.8:35.9):(right?39:34)),v=(.978*Y+.207*X)*(side?(right?1.075:1.0):1.0);
 if(fabs(u)>1.27||v < -43||v>39)return;
 double lower=right?28-12*u*u-11*u:28-16*u*u+13*u+5*G((u+.63)/.38);
 if(side)lower=right?31.5-13.2*u*u-1.5*u-3*s(.8,1,fabs(u)):28.9-11.8*u*u+3*u-5.8*s(.72,1,abs(u));double line=(-38+25*pow(abs(u),2.55))*(1-k)+(lower+(side?-.55:.98))*k;
 double a=s(line+11,line+.2,v)*s(1.24,.90,abs(u))*s(-43,-33,v)*s(39,34,v);
 if(a>0){
  Col skin=right? Col{233,166,131}:Col{221,151,118};
  skin=skin*(.90+.105*G((v+4)/19.)-.07*u*u);skin=mix(skin,{112,48,24},.13*G((v+16+u*u*8)/3.4));
  skin=mix(skin,{114,55,36},.48*G((v-line+6)/5.));
  skin=mix(skin,{47,20,15},s(6.,2.,line-v)*s(1.13,.84,abs(u)));
  q=mix(q,skin,a);
 }

 double rad=v-line;


 q=mix(q,{44,19,17},G(rad/(1.92+1.84*abs(u)))*s(1.13,.87,abs(u))*s(0,.35,k));
}
#include "plates.hpp"
#include "stage.hpp"
#include "red.hpp"
void drawAir(){
 for(int k=0;k<80;k++){
  double X=fmod(k*387.7+12*sin(2.1*t+k),1920.),Y=fmod(1300+k*168.21-(12+k%29)*t,1120.)-10;
  if(side ? (X<1075) : (X>779&&X<1700))continue;
  double a=(.55+.45*sin(t*2.3+k*8))*(.13+.4*s(80,360,fabs(Y-516)));
  double r=.6+(k%3)*1.17;
  dot(X,Y,r,0x30a3ee,a);
 }
 for(int layer=0;layer<11;layer++){
   for(int i=0;i<202;i++){
    double x=i*6.+fmod(t*13,6.)-86;
    double y=888+13*layer+67*sin(x*.0053+1.25*t+.114*layer)+26*cos(.009*x-.61*t+.14*layer);
    dot(side?W-x:x,y,1.75-.057*layer,layer%3==0?0x4285fa:0x00abc8,.45*s(980,490,x)*(1.-.045*layer));
   }
 }
}
void drawHologram(){
 if(!side){for(int l=0;l<3;l++){
  double R=zoom*(107+l*14);
  for(int k=0;k<110;k++){
   double theta=k*2*pi/110+(l%2==0?1.04:-.83)*t+l;
   double x=hgX+R*cos(theta),y=hgY+R*.32*sin(theta)+(l-1)*14-19*cos(theta+t*.6);
   double a=(.38+.35*sin(theta))*(.58+.35*cos(k*.17));
   dot(x,y,1.1+1.5*(k%19==0),0x018bd4,a);
   if(k%37==0){dot(x,y,10,0x1caaff,.14);dot(x,y,4,0xffffff,.86);}
  }
 }
 for(int k=0;k<15;k++){
  double p=fmod(t*.45+k*.073,1.),x=hgX+sin(k*11.+p*1.3)*(92.+k*5),y=hgY+87-209*p;
  double r=4+5*sq(sin(t*3.4+k)),a=sin(pi*p);int co=k%2?0xffffff:0x3ebefe;
  ln(x-r,y,x+r,y,2,co,a);ln(x,y-r,x,y+r,2,co,a);
 }
 }
}
void drawType(){
 double x=side?1123:96,y=278;
 double fade=s(-.12,.21,t);
 for(int i=-6;i<=6;i++){
   double h=3.1+34*G(i/4.6)*(.15+.93*sp.amp)*(.33+.67*sq(cos(t*8-i*.78)));
   ln(x+74+i*12,y-h,x+74+i*12,y+h,6.4,t>=19.16?0xfa354d:0x108dee,fade*s(19.31,19.23,t));
 }
 auto line=[&](double in,double out,const char *txt,double size,double yy,bool blue=false,bool bold=true){
  double p=s(in,in+.20,t),e=s(out-.15,out,t),opacity=p*(1-e);
  if(opacity>0)word(txt,x-6-6*(1-p),yy+16*(1-p)-14*e,size,opacity,blue,bold);
 };
 line(-.03,3.57,"Добрый день,",92,445,true);
 line(1.31,3.57,"уважаемые",75,565,false,false);
 line(2.16,3.57,"пользователи!",75,655,false,false);
 line(3.57,5.625,"Меня зовут",80,463,false,false);
 line(4.34,5.625,"Ядвига.",147,634,true);
 line(5.625,7.41,"Я ваш будущий",75,462,false,false);
 line(6.38,7.41,"помощник",111,611,true);
 line(7.38,10.125,"в решении",81,432,false,false);
 line(7.85,10.125,"сложных задач",86,560,true);
 line(8.92,10.125,"и кейсов.",86,664,true);
 line(10.125,12.87,"И просто",86,434,false,false);
 line(10.68,12.87,"приятный",94,560,true);
 line(11.26,12.87,"собеседник!",94,666,true);
 line(12.9,15.76,"В дальнейшем",75,438,false,false);
 line(13.62,15.76,"моё программное",67,560,true);
 line(14.48,15.76,"обеспечение",77,655,true);
 line(15.73,19.28,"будет установлено",60,439,false,false);
 line(16.61,19.28,"на ваши учебные",62,541,false,false);
 line(17.69,19.28,"компьютеры.",83,671,true);
}
void disturb(int frame, Frame& pixels){
 static b src[H][W][4];memcpy(src,pixels,sizeof(pixels));
 double m=.84*bump(18.876,.042)+.60*bump(19.097,.022)+.86*bump(19.31,.045)+.89*bump(19.48,.082);
 double cold=.45*gate(18.81,19.23,19.3,19.54);
 for(int y=0;y<H;y++){
  int n=y/23;double q=sin(n*51.23+frame*23.1);
  int d=(abs(q)>.86)?int(78*m*q):int(2.6*m*q);
  int sep=(int)(m*(4.3+9*sq(q)));
  double gain=1.-.16*cold-.074*m*(y%3==0);
  for(int x=0;x<W;x++){
   auto p=pixels[y][x];auto a=src[y][clamp(x+d-sep,0,W-1)];auto b1=src[y][clamp(x+d,0,W-1)];auto c=src[y][clamp(x+d+sep,0,W-1)];
   p[2]=clamp(int((c[2]+.26*cold*c[0])*gain),0,255);
   p[1]=clamp(int((1-.30*cold)*b1[1]*gain),0,255);
   p[0]=clamp(int((1-.34*cold)*a[0]*gain),0,255);
   p[3]=max({a[3],b1[3],c[3]});
  }
 }
}
void paint(Frame &dst, void(*fn)()){
 ptr sf;begin_layer(&dst[0][0][0],W,H,sf);fn();finish_layer(sf);
}
int main(int argc,char**argv){
 setup();extras();rigInit();open_red();buildPlates();
 const int mode=argc>3?atoi(argv[3]):0;
 // 0 master, 1 background, 2 static ring ribbon, 3 transparent character,
 // 4 type and level meter. 5 checks a replacement backdrop.
 if(mode==2)straighten(bands);
 for(int f=argc>1?atoi(argv[1]):0;f<(argc>2?atoi(argv[2]):480);f++){
   t=f/24.;perform(f);
   if(mode==2){
    if(fwrite(side?(void*)bands:(void*)pixels,1,sizeof(pixels),stdout)!=sizeof(pixels))return 11;
    continue;
   }
   bool needBg=mode==0||mode==1||mode==5;
   bool needActor=mode==0||mode==3||mode==5;
   bool needType=mode==0||mode==4;
   if(needActor||needBg)scene(needActor,needBg);
   if(needBg)paint(backdrop,drawAir);
   if(needActor&&!side)paint(actor,drawHologram);
   if(needType){memset(lettering,0,sizeof(lettering));paint(lettering,drawType);}
   if(f>=451){
    reveal(f);if(needBg)disturb(f,backdrop);if(needActor)disturb(f,actor);if(needType)disturb(f,lettering);
   }
   if(mode==5){
    memset(bands,0,sizeof(bands));memset(lettering,0,sizeof(lettering));
    for(int j=0;j<H;j++)for(int i=0;i<W;i++){
      double delta=((j/56+i/56)%2)*18;rgba(backdrop[j][i],{(float)(33+delta),(float)(41+delta),(float)(58+delta)},1);
    }
   }
   Frame& out=mode==1?backdrop:mode==3?actor:mode==4?lettering:pixels;
   if(mode==3||mode==4)straighten(out);else if(mode==0||mode==5)flatten();
   if(fwrite(out,1,sizeof(out),stdout)!=sizeof(out))return 11;
 }
 return 0;
}
