double hgX,hgY;
void scene(){
 double close=gate(3.08,3.91,5.66,5.9)+gate(9.84,10.11,12.82,13.09);
 double last=s(15.37,19.5,t);
 zoom=side?1.19+.069*s(5.55,10.25,t):1.225+.071*s(.0,3.72,t)+close*.154+last*.148;
 ox=side?514.-zoom*506:1357.-zoom*540;
 oy=side?349.-zoom*279:443.-zoom*404+close*35+last*38;
 ox+=act.bodyx;oy+=act.breath;
 double floating=-32-8*sin(2.4*t)+5*cos(1.45*t),fx=7*sin(t*1.7);
 hgX=ox+zoom*(180+fx);hgY=oy+zoom*(355+floating);
 double armangle=.044*sin(t*2.57+.6)-.09*bump(6.39,.37)-.056*bump(7.93,.24)+.072*bump(9.34,.35);
 #pragma omp parallel for num_threads(6)
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  auto c=bg[j][side?W-i-1:i];double x=(i-ox)/zoom,y=(j-oy)/zoom;
  if(x>0&&x<1019&&y>0&&y<967){
   bool holo=(!side&&x<317&&y<438);
   if(holo){x-=fx;y-=floating;}
   else if(!side){
    if(x<385&&y>=438&&y<912){
     double a=s(319+63*s(548,736,y),282+10*s(548,736,y),x)*s(873,746,y);
     rotate(x,y,278,816,act.forearm*a);
     rotate(x,y,217,665,act.hand*a*s(700,637,y));
    }
    if(x>305&&y<705){
     double h=s(310,353,x)*s(685,535,y);
     y-=h*(act.nod+act.raise);
     rotate(x,y,565,545,act.theta*h);
    }
   }else{
    if(x>598&&y>210&&y<657){
     double a=s(605,765,x)*s(206,275,y)*s(569,438,y);
     rotate(x,y,577,490,a*armangle);
    }
    if(y<532&&x<730){
     double h=s(530,380,y)*s(728,617,x)*s(165,273,x)*s(159,38,y-326+.64*(x-512));
     y-=h*(act.nod+act.raise);rotate(x,y,479,408,act.theta*h*.80);
    }
   }
   if(x>1&&x<1021&&y>1&&y<980){
    double a=side?sample(maskB,x,y):sample(alpha0,x,y);
    if(holo){
     auto q=lookup(x,y);double yy=y-350,xx=x-180;
     double e=s(458,443,y)*s(312,273,x-fx)*s(312,273,x)*s(0,14,q.b-q.r);
     a*=e;
     double glow=.18+.084*sin(3.2*t)+.18*bump(3.44,.17);
     c=mix(c,{58,201,255},exp(-sq(xx/145)-sq(yy/119))*glow*s(317,270,x+fx)*s(450,400,y+floating)*s(0,55,x+fx));
     double scan=G((y-255-fmod(102*t,260))/13.);
     q=mix(q,{207,255,255},.47*scan);
     if(t>18.9)q=mix(q,{252,22,53},s(18.98,19.83,t)*.88);
     c=mix(c,q,a);
    }else{
     bool face=(!side?x>347&&x<718&&y>204&&y<613:x>323&&x<678&&y>99&&y<457);
     double ex=x,ey=y;
     if(face){
      x-=act.faceTurn*s(1.,.42,sq((x-(side?510:540))/155)+sq((y-(side?280:393))/175));
      double f=s(1.,.31,sq((x-(side?527:554))/115)+sq((y-(side?406:543))/74));
      y-=f*4.75*(sp.open-.71);x-=f*1.04*(sp.open-.71);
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
     c=mix(c,q,a);
    }
   }
  }
  pix(i,j,c);
 }
}
