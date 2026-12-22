#pragma once
void dial(P o,double r,int c,double a,double ph,int count=67){
 save(o.x,o.y,ph);
 arc({0,0},r,1,c,.52*a);arc({0,0},r*.926,2,c,.48*a,.05,1.89);
 for(int i=0;i<4;i++){
  double d=i*pi/2;
  arc({0,0},r*1.06,4,c,a*.65,d+.12,d+.78);
  arc({0,0},r*1.13,1,c,a*.49,d+.27,d+.93);
 }
 for(int i=0;i<count;i++){
  P p=rot({1,0},i*TAU/count);
  line(p*r,p*(r*(i%7?.972:.91)),i%7?1:2,c,(i%7?.45:.96)*a);
 }
 restore();
}
void orbit(P o,double r,double tilt,double ratio,double a,int c,double ph){
 save(o.x,o.y,tilt);cairo_scale(cr,1,ratio);
 dial({0,0},r,c,a,ph,120);
 for(int i=0;i<3;i++)arc({0,0},r*(.90+i*.077),6,c,a*.73,ph+i*TAU/3,ph+i*TAU/3+.71);
 restore();
 for(int i=0;i<4;i++){
  P q=rot({r*cos(ph-pi*.5*i),r*ratio*sin(ph-pi*.5*i)},tilt)+o;
  dot(q,4.5,c,a);glow(q.x,q.y,38,c,.65*a);
 }
}
void packet(P p,double z,double angle,double takeover,int i){
 save(p.x,p.y,angle,z);
 int c=blend(Aqua,Scarlet,takeover);
 glow(0,0,240,c,.29);
 for(int h=2;h>=0;h--){
   int o=12*h;rect(-113+o,-81-o,226,162,14,blend(Dark,c,.11),.8);
   rect(-113+o,-81-o,226,162,14,c,.82,2.5);
 }
 box(-92,-59,36,4,c,.77);dot({90,-56},5,c);
 for(int j=0;j<4;j++){
  double w=100*R(i*34+j+981)+35;
  rect(-91,-25+j*21,w,5,2,c,.72);box(w-84,-25+j*21,13,5,Ice,.7);
 }
 neon({-96,-70+140*takeover},{96,-70+140*takeover},3,c,.82);
 restore();
}
void invade(){
 double s1=e(2,2.32),d=e(2.99,4.57);
 P p=cam.map({512,965});
 orbit(p,424+.16*p.y,.017*sin(t),.144,.86,Scarlet,t*.91);
 orbit(p+P{0,33},564,0,.15,.56,Aqua,-.53*t);
 glow(p.x,p.y,872,Scarlet,.55,.16);
 P from=cam.map({330,466});
 for(int i=0;i<3;i++){
  double delay=i*.31,phase=t*.81+2.6*i;
  P dst={340.-93*sin(i*2.+t)+i*8,232.+263*i+17*sin(phase)};
  double a=e(2+delay*.51,2.39+delay*.51),hit=e(3.02+delay,3.59+delay);
  double z=.78+.11*i+.12*sin(phase);
  dst.x+=-400*(1-a)+106*(1-hit);
  P end=dst+P{0.,-26.},mid={591.+110*cos(phase),from.y};
  P pts[4]={from,mid,{mid.x-abs(end.y-from.y)*.78,end.y},end};
  for(int j=0;j<3;j++){
    line(pts[j],pts[j+1],1.7,Aqua,.5*a);
    double u=s(j/3.,(j+1)/3.,hit);
    if(u>0)neon(pts[j],lerp(pts[j],pts[j+1],u),3,Scarlet);
    if(u>0&&u<1)flare(lerp(pts[j],pts[j+1],u),54,Fire,.95);
  }
  packet(dst,z*max(.01,a),-.085+.14*cos(phase),e(3.48+delay,3.81+delay),i);
  burst(dst,t-3.56-delay,36,Fire,371,120);
 }
}
P cubeCenter(){
 P p=placeProp({166,422});
 double a=e(6.74,7.65);
 p.y+=20*sin(t*4.)-55*a;
 p.x-=38*a;
 return lerp(p,{959,560},e(7.57,8.045));
}
void plasmaCube(){
 P o=cubeCenter();
 double z=196*(.70+.22*e(4.94,5.54)+.072*sin(t*5.3))*(1+5.7*pow(e(7.52,8.08),4));
 double a=t*1.45+e(6.61,8.12)*3.3;
 double psi=-.39-.24*sin(t*1.49);
 auto proj=[&](V p){return p.ry(a).rx(psi).rz(.11*sin(2*t)).project(o,z,5.5);};
 glow(o.x,o.y,2.9*z,Scarlet,.72);
 orbit(o,1.75*z,.23*sin(t*3.16),.27,.56,Scarlet,2.5*t);
 orbit(o+P{0,z*.12},2.11*z,.4*cos(t*2.21),.22,.5,Aqua,-t*1.6);
 for(int i=0;i<52;i++){
  double q=R(i*55+66),b=t*(1.27+q)+i*8;
  P p=proj({cos(b)*1.7,(q-.5)*3.4,sin(b)*1.8});
  save(p.x,p.y,b);double w=1+q*q*10;box(-w*.5,-w*.5,w,w,q<.11?Ice:Fire,.65);restore();
 }
 auto coord=[](int j){return V{(j&1)?1.:-1.,(j&2)?1.:-1.,(j&4)?1.:-1.};};
 for(int k=0;k<8;k++)for(int b=1;b<8;b*=2)if(!(k&b))
   line(proj(coord(k)),proj(coord(k+b)),2,0xff5071,.48);
 glow(o.x,o.y,1.26*z,0xff002e,.94);
 for(int k=0;k<4;k++){
  double f=.13+k*.135;
  for(int i=0;i<8;i++)for(int j=1;j<=4;j*=2)if(!(i&j)){
   auto q=[&](int b){return proj(coord(b).ry(-2.1*t)*f);};
   line(q(i),q(i+j),2.,Ice,.9-k*.18);
  }
 }
 // Project each face in 3D and reject faces looking away from the viewer.
 for(int axis=0;axis<3;axis++)for(double sign:{-1.,1.}){
  auto plane=[=](double x,double y){return axis==0?V{sign,x,y}:axis==1?V{x,sign,y}:V{x,y,sign};};
  double depth=plane(0,0).ry(a).rx(psi).z;if(depth<1./5.5)continue;
  auto pt=[&](double i,double j){return proj(plane(i,j));};
  poly({pt(-1,-1),pt(-1,1),pt(1,1),pt(1,-1)},blend(0xff002d,0x500c1d,depth),.34+depth*.17);
  for(int i=0;i<=12;i++){
   double b=i/6.-1;
   line(pt(b,-1),pt(b,1),1,0xff9ca0,.38);line(pt(-1,b),pt(1,b),1,0xff697e,.41);
   for(int k=0;k<12;k++){
    double w=R(432+i*17+k*67+axis*117);if(i>=12||w<.65)continue;
    double j=k/6.-1;
    poly({pt(b,j),pt(b+.158,j),pt(b+.158,j+.158),pt(b,j+.158)},w>.9?0xff7996:0x2d000e,.36+.20*cos(t*5.65+w*543));
   }
  }
  double scan=frac(t*.85)*2.-1.;
  neon(pt(-1,scan),pt(1,scan),2,Fire,.6);
  for(int i=0;i<4;i++){
   P p=pt(i&1?1:-1,i&2?1:-1);
   neon(p,pt(i&1?-1:1,i&2?1:-1),3,Scarlet,.94);
   neon(p,pt(i&1?1:-1,i&2?-1:1),3,Fire,.89);dot(p,4,White,.88);
  }
 }
}
void toggles(){
 double u=e(9.35,10.24);
 save(942-85*u,548+50*u,-.12+.07*u,.95+.154*u);
 for(int i=0;i<3;i++){
  double y=(i-1)*251,ts=9.39+.17*i;
  double state=e(ts,ts+.18);
  save(36*i,y);
  int c=blend(Aqua,Scarlet,state);
  glow(25,0,866,c,.32,.24);
  shiny(-681,-108,1332,218,42,0x1b3041,0x070d23,.94);
  rect(-681,-108,1332,218,42,c,.54,3);
  rect(-668,-95,1306,192,36,Ice,.19,1.5);
  dial({-547,0},66,c,.75,i+t*(i%2?1:-1.));
  for(int j=0;j<5+i;j++){
   double h=22+98*(.5+.5*sin(i+j+8*t));
   rect(-594+15*j,-h*.44,8,h*.88,3,c,.83);
  }
  for(int j=0;j<28;j++){
    double x=-395+21*j,h=18+44*(.5+.5*sin(t*9+j*.41+i));
    rect(x,-h*.5,10,h,4,j<23-17*state?c:0x455077,.84);
  }
  rect(268,-73,304,146,73,0x020514);rect(268,-73,304,146,73,c,.98,5);
  rect(280,-62,280,124,62,c,.23+.58*state);
  double x=344+150*state;
  glow(x,0,166,c,.69);
  dot({x,0},60,blend(c,Ice,.85));dot({x,0},54,0x0d2435);
  dot({x,0},46,c);dot({x-8,-7},36,blend(c,White,.49));
  glow(x,-18,65,Ice,.83,.4);
  for(int j=0;j<4;j++)dot({598.,-40.+j*26},3.8,c,.86);
  flare({493,0},165,c,beat(ts+.19,.12));
  burst({490,0},t-ts-.135,40,c,439,191);
  restore();
 }
 restore();
}
void displays(){
 double z=.84+.36*progress;
 save(970-82*progress,542,-.079+.11*progress,z);
 for(int i:{-2,2,-1,1,0}){
  double hit=e(10.93+.18*abs(i),11.77+.161*abs(i)),y=abs(i)*-29.;
  double shift=sq(e(11.71,12.23));
  save((890+215*shift)*i,y+shift*(i==0?-60:210),i*(-.026+.13*shift),1-abs(i)*.19);
  int col=blend(Aqua,Scarlet,hit);
  glow(0,0,960,col,.24,.83);
  shiny(-582,-355,1164,710,36,blend(0x0f3951,0x460e22,hit),0x050b19);
  rect(-582,-355,1164,710,36,col,.94,3);
  rect(-573,-346,1146,692,30,Ice,.23,2);
  for(int k=0;k<3;k++)dot({-519.+k*27,-304},6.2,k?col:White);
  line({-581,-261},{581,-261},2,col,.55);
  for(int j=0;j<14;j++)box(367+j*12,-307,6,j%3?9:15,col,.59);
  for(int r=0;r<7;r++)line({-507.,-172.+r*66},{53.,-172.+r*66},1.,col,.25);
  double angle=-pi*.5+hit*4.3;
  for(int j=0;j<3;j++){
    double end=angle+TAU*(j==0?.5-.26*hit:j==1?.20+.43*hit:.30-.17*hit);
    arc({292,19},158,46,j==0?col:j==1?blend(0x3171ea,0xff7436,hit):Ice,.84,angle+.18,end-.18);angle=end;
  }
  dial({292,19},212,col,.72,t*.73);
  for(int j=0;j<11;j++){
   double x=-485+j*49;
   double k=e(11.00+.04*j,11.48+.04*j);
   double h=lerp(60+29*j,374-j*32,k)+29*sin(6*t+2.67*j);
   shiny(x,228-h,29,h,4,blend(col,0xffffff,.38),col,.92);dot({x+14,209-h},3.8,Ice);
   if(j!=10)line({x+14,209-h},{x+63,209-lerp(89+29*j,342-j*32,e(11.04+.04*j,11.52+.04*j))-29*sin(6*t+2.67*j+2.67)},2,col,.82);
  }
  double xpos=-576+1152*frac((t-10.17)*.69);
  glow(xpos,0,66,col,.44,8.);line({xpos,-331},{xpos,331},3,Ice,.65);
  if(shift>0)for(int j=0;j<19;j++){
    double x=R(j)*1060-530,y=R(j+22)*618-320;
    box(x-123*shift,y,255*shift,4+9*R(j+83),j%2?Scarlet:Aqua,.41);
  }
  restore();
 }
 restore();
}
