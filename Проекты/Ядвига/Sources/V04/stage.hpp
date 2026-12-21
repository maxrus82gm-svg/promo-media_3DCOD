#include "rig.hpp"
double hgX,hgY;
void scene(bool needActor,bool needBg){
 double close=gate(2.97,4.06,5.66,5.9)+gate(9.84,10.11,12.16,13.87);
 double last=s(15.37,19.5,t);
 zoom=side?1.19+.069*s(5.55,10.25,t):1.225+.071*s(.0,3.72,t)+close*.154+last*.148;
 ox=side?514.-zoom*506:1357.-zoom*540;
 oy=side?349.-zoom*279:443.-zoom*404+close*35+last*38;
 ox+=act.bodyx;oy+=act.breath;
 double floating=-29-4*sin(2.13*t)-16*act.offer;
 double fx=3.4*sin(1.91*t)+69*act.forearm+6.5*bump(.64,.47);
 double pivotX=side?465.:565.,pivotY=side?762.:857.;
 double cc=cos(act.lean),ss=sin(act.lean);
 double lightX=180+fx,lightY=355+floating;
 rotate(lightX,lightY,pivotX,pivotY,-act.lean);
 hgX=ox+zoom*lightX;hgY=oy+zoom*lightY;
 double armangle=.017-.073*bump(6.67,.49)-.061*bump(8.27,.46)+.032*bump(9.49,.49);
 #pragma omp parallel for num_threads(6)
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  if(needBg)rgba(backdrop[j][i],bg[j][side?W-i-1:i],1.);
  if(!needActor)continue;
  Col c={0,0,0};double opacity=0.;
  double u=(i-ox)/zoom-pivotX,v=(j-oy)/zoom-pivotY;
  double x=pivotX+u*cc+v*ss,y=pivotY+v*cc-u*ss;
  if(x>0&&x<1019&&y>0&&y<967){
   bool holo=(!side&&x<317&&y<438);
   if(holo){x-=fx;y-=floating;}
   else if(!side){
    if(x<385&&y>=438&&y<912){
     double a=s(319+63*s(548,736,y),282+10*s(548,736,y),x)*s(873,746,y);
     rotate(x,y,278,816,act.forearm*a);
     rotate(x,y,217,665,act.hand*a*s(700,637,y));
     // The tips open gently as the wave settles, with the wrist fixed.
     double finger=s(570.,512.,y)*s(442.,462.,y)*s(102.,125.,x)*s(300.,276.,x);
     x-=(x-197.)*finger*(.036*bump(.65,.51)-.025*s(1.38,2.31,t)+.026*act.offer);
    }
    if(x>310&&y<690)skull(x,y);
   }else{
    if(x>598&&y>210&&y<657){
     double a=s(604,755,x)*s(212,278,y)*s(568,449,y);
     rotate(x,y,577,490,a*armangle);
    }
    if(y<566&&x<718)skull(x,y);
   }
   if(x>1&&x<1021&&y>1&&y<980){
    double a=side?sample(maskB,x,y):sample(alpha0,x,y);
    if(holo){
     auto q=lookup(x,y);double yy=y-350,xx=x-180;
     double e=s(458,443,y)*s(312,273,x-fx)*s(288,262,x)*s(0,14,q.b-q.r);
     a*=e*s(1.09,.44,sq(xx/131)+sq(yy/110));
     double glow=.17+.060*sin(3.2*t)+.11*act.offer+.16*bump(3.44,.17);
     double light=exp(-sq(xx/145)-sq(yy/119))*glow*s(317,270,x+fx)*s(450,400,y+floating)*s(0,55,x+fx);
     c=Col{58,201,255}*light;opacity=light;
     double scan=G((y-255-fmod(102*t,260))/13.);
     q=mix(q,{207,255,255},.47*scan);
     if(t>18.9)q=mix(q,{252,22,53},s(18.98,19.83,t)*.88);
     c=mix(c,q,a);opacity+=a*(1-opacity);
    }else{
     bool face=(!side?x>347&&x<718&&y>204&&y<613:x>323&&x<678&&y>99&&y<457);
     double ex=x,ey=y;
     if(face){
      articulate(x,y);
      ex=x;ey=y;
      eyes(x,y,x>(side?508:535));
     }
     Col q=lookup(x,y);
     if(!side&&x<314&&y<524)a*=s(-3,14,q.r-q.b);
     if(!side&&x<332&&y<454)a*=s(310,332,x);
     if(face){
      if(y>(side?315:452)&&y<(side?431:565))q=lips(x,y,q);
      if(act.blink>.005)eyelid(q,ex,ey,ex>(side?508:535),act.blink);
      if(!side&&t>=18.84){
       bool right=ex>535;double r=hypot(ex-(right?600:472),ey-(right?385:414));
       double w=s(18.92,19.65,t)*s(26.,18.,r)*s(0,65,q.b-q.r);
       q=mix(q,{255,29,43},w*.90);
      }
     }
     c=mix(c,q,a);opacity+=a*(1-opacity);
    }
   }
  }
  rgba(actor[j][i],c,1.);actor[j][i][3]=clamp(opacity*255+.5,0.,255.);
 }
}
