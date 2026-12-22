#pragma once
// Three depth planes of the machine room. The vanishing point is animated
// independently from the performance, as are both particle fields.
void environment(){
 double on=e(0,.78),breach=e(7.57,9.21),u=progress;
 P vp={940+193*sin(t*.65),508+80*cos(t*.78)};
 double hit=beat(.72,.24)+beat(7.84,.22)+beat(13.3,.29)+beat(15.42,.28)+beat(17.73,.3)+beat(23.01,.4);
 double blue=(1.-.62*breach)+.57*beat(18.73,1.69)+.70*beat(20.68,1.36);
 if(cut==13){box(0,0,W,H,0);return;}
 // Gradients and soft pools, with a smooth colour match to the V04 red reveal.
 gradient({0,0},{0,1080},0x06091b,0x190818);cairo_paint(cr);
 glow(1350,404,1163,0x831735,.51+.29*hit);
 glow(204,480,996,0x104d70,.72*blue);
 glow(vp.x,vp.y,1120,0x222e53,.55,.55);
 glow(vp.x,vp.y,750,Scarlet,.15+.24*hit,.59);
 double onset=on*(cut>=9?.40:1.);
 for(int h:{-1,1}){
  double z=frac(.195*t);
  for(int i=14;i>=0;i--){
   double k=1./(1.38+i*.31-z*.31);
   double x=vp.x+h*1430*k;
   int c=h>0?0xfe294d:0x2aeeff;
   double hi=onset*s(.23,.58,k)*(.6+.4*sin(i*72.-t*3));
   double y=vp.y-685*k;
   double b=vp.y+591*k;
   if(x< -100||x>2020)continue;
   double skew=89*k;
   poly({{x-h*skew,y},{x+h*skew,y-90*k},{x+h*skew,b+55*k},{x-h*skew,b}},0x070c1f,.8*hi);
   line({x,y},{x,b},k*6,c,.28*hi);
   line({x-h*18*k,y},{x-h*18*k,b},k*2,c,.43*hi);
   for(int t0=0;t0<24;t0++){
    double w=R(i*15+t0*52);
    double ly=lerp(y,b,t0/24.);
    if(w<.57)line({x+4,ly},{x+4+h*48*w*k,ly},k*4,c,hi*(.27+w));
   }
  }
 }
 for(int m=0;m<2;m++){
   double yy=m?1:-1;
   P origin={vp.x,vp.y+yy*84};
   for(int i=-11;i<=11;i++){
    double l=sin(t*.53)*160+i*268;
    P dest={vp.x+l,vp.y+yy*775};
    gradient(origin,dest,0x5762be,0xff3d6f,.24*onset);
    move(lerp(origin,dest,.164));seg(dest);cairo_set_line_width(cr,1.5);cairo_stroke(cr);
    if(abs(i)%4==2){
     double a=frac(t*.44+i*12.122);
     neon(lerp(origin,dest,.126+.8*a*a),lerp(origin,dest,.19+.8*a*a),1.+a*3.,i<0?Aqua:Scarlet,.59*onset*a);
    }
   }
   for(int h=0;h<17;h++){
    double z=frac((h+.84*t)/17),yy1=vp.y+yy*(124+576*z*z*z);
    line({0,yy1},{W,yy1},1+z*z,0x8397ee,.148*onset*z);
   }
 }
 glow(vp.x,vp.y,1310,0x230b2c,.42,.42);
 glow(vp.x,vp.y+71,1160,0xd31445,.18*onset,.106);
 for(int j=0;j<196;j++){
    double q=R(60+j),z=R(1198+j);
    double x=frac(R(j)+t*.003*(z-.4)+.016*sin(.7*t+34*j))*(W+100)-50;
    double y=frac(R(j+198)-t*(.012+.058*z))*(H+140)-70;
    int c=(q>.73&&x<1240)?Aqua:0xff584e;double a=(.40+.35*cos(j*32+t*(z*4+3)))*onset;
    if(z>.78)glow(x,y,8+26*R(61+j),c,a*.42);
    if(z>.92){save(x,y,t*.8+j);box(-4,-4,8,8,c,a*.34);restore();}
    else line({x,y},{x+1.5*z,y-5*z},.6+2.5*z,c,a);
 }
 if(on<1){
  #pragma omp parallel for num_threads(7)
  for(int j=0;j<H;j++){
   double stripe=sin(.043*j+.6*(479/24.+t)),sinus=sin(2*pi*j/5);
   for(int i=0;i<W;i++){
    auto&d=bg[j][i];double scan=G((i-512)/580.)*G((j-560)/720.);
    double back=G((i-1341)/465.)*G((j-309)/430.);
    Col c=Col{12,10,28}+Col{72,5,11}*scan+Col{106,9,14}*back+Col{10,3,8}*(.65+.34*stripe)+Col{23,3,2}*((.35*back+.25*scan)*(1+sinus));
    d.r=lim(lerp(c.r,d.r,on));d.g=lim(lerp(c.g,d.g,on));d.b=lim(lerp(c.b,d.b,on));
   }
  }
 }
}
