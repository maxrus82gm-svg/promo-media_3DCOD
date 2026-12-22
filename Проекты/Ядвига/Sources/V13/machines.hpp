#pragma once
// Convex enamel, a recessed lens and moving eye shutters.
void lens(P p,double r,int c,double a){
 save(p.x,p.y);arc({0,0},r*.93,4,0x53637b);
 dot({0,0},r*.89,0x010410);
 glow(0,0,2*r,c,a*.69);arc({0,0},r*.71,4,c,a);
 dot({0,0},r*.44,c,a);
 glow(-1,1,r*.63,Ice,.97*a);dot({-.11*r,-.15*r},r*.112,White,a);
 restore();
}
void robot(int id,double start,double scale,P pos){
 double u=clamp((t-start)*2.5,0.,1.);
 double rise=e(start-.21,start+.30);
 double active=e(start+.035,start+.23);
 double jerk=beat(start+.21,.12);
 double k=(1.-rise)*150-14*jerk;
 double body=8*sin(8*t+id*.34);
 save(pos.x,pos.y+k+body,.032*sin(5*t+id*3.),scale);
 double a=.018+.982*active;
 for(int side:{-1,1}){
  save(100*side,198,side*(-.03+.36*rise+.24*sin(t*7+id*3.1)));
  shiny(-50,-11,100,159,40,0x152b44,0x070c19);
  dot({0,4},54,0x516d83);dot({0,4},50,0x162234);
  arc({0,4},39,7,0x68839b,.76,3.48,5.97);
  save(0,84,side*(-.6*active-.43*jerk));
  rect(-31,-5,62,151,28,0x080d18);shiny(-44,2,88,123,32,0x324457,0x090d17);
  rect(-45,22,90,8,4,Scarlet,a);
  for(int i=0;i<3;i++)rect(-38+i*25,113,23,37,9,0x161e29);
  restore();restore();
 }
 shiny(-111,82,222,218,68,0x48637a,0x071321);
 poly({{-107,144},{-46,132},{0,173},{46,132},{107,144},{72,230},{0,264},{-72,230}},0x091628);
 for(int side:{-1,1}){line({102.*side,171},{58.*side,241},7,Scarlet,a);line({58.*side,241},{32.*side,254},5,Fire,a);}
 lens({0,205},34,Scarlet,a);
 save(0,-30*rise+16*jerk-9,.046*sin(id*2.2+t*4.4));
 line({0,-102},{0,-145},11,0x455d72);lens({0,-149},17,Scarlet,a);
 for(int j:{-1,1}){
  shiny(168*j-36,-52,72,123,35,0x647996,0x0c1426);
  rect(166*j-27,-42,54,104,26,0x05131c);
  rect(166*j-22,-33,44,88,22,Scarlet,.67*a);
 }
 shiny(-181,-120,362,243,96,0x849db7,0x162334);
 rect(-180,-119,360,240,95,0x91cbf2,.90,3.2);
 shiny(-166,-112,332,221,87,0x435e76,0x081223);
 poly({{-83,-113},{-63,-83},{63,-83},{83,-113}},0x7190ac,.48);
 line({-65,-83},{65,-83},3,0x162031);
 double yy=-10*rise+19*(1-rise);
 save(0,yy);shiny(-154,-68,308,164,66,0x020513,0x122133);
 rect(-154,-68,308,164,66,0x618199,.9,2);
 for(int k=0;k<9;k++)line({-137.,-33.+k*12},{137.,-33.+k*12},1,0x367896,.21);
 for(int side:{-1,1}){
  save(72*side,18,-.25*side);
  double h=2+27*active;
  glow(0,3,111,0xff073e,.75*a,.5);
  path(-40,-h,80,2*h+1,h*.84);cairo_clip(cr);
  lens({0,0},39,Scarlet,a);
  line({-49,3},{48,3},4,0xff9f99,a);restore();
  line({24.*side,8},{122.*side,-34},9,0x030411);
  if(active>0)flare({70.*side,17},135,Scarlet,.38*active+.60*jerk);
 }
 for(int h=0;h<5;h++)line({-22.+h*11,67},{-22.+h*11,76},4,0x4a6a7d);
 restore();restore();restore();
}
void awakening(){
 double u=e(14.17,15.42),z=1.85-1.18*u+.25*e(15.48,16.14);
 glow(960,439,1205,0x244173,.7,.7);
 for(int row=2;row>=0;row--){
  for(int col=-5;col<=5;col++){
   double scale=z*(1.-row*.20);
   double x=960+(col+(row%2?.5:0))*scale*451.;
   if(abs(x-960)>1100+209*scale)continue;
   double y=473+(335-row*214)*z-260*(1-u)-101;
   double start=14.33+(col!=0?.54:0)+row*.126+.126*abs(col);
   robot(25*row+col,start,scale,{x,y});
  }
  if(row)glow(960,682-row*97,1661,0x08081b,.55,.34);
 }
 glow(960,1055,1428,0x010920,.64,.23);
}
void ball(P o,double r){
 glow(o.x,o.y,2.31*r,Scarlet,.89);glow(o.x,o.y,1.48*r,Fire,.72);
 dot(o,r,0x7d0319);save(o.x,o.y);cairo_arc(cr,0,0,r,0,TAU);cairo_clip(cr);
 glow(-.34*r,-.48*r,1.63*r,0xff1432,.84);
 glow(.33*r,.33*r,r,0x270113,.94);
 for(int i=0;i<749;i++){
  double v=R(i+882)*2-1,u=R(i+11)*TAU+t*(1.85+v);
  V a=V{cos(u)*sqrt(1-v*v),v,sin(u)*sqrt(1-v*v)}.rz(-.41);
  if(a.z<0)continue;
  P p={a.x*r,a.y*r};
  line(p,p+P{1.,-.51}*(r*.128*R(i)),r*(.004+.024*R(i+62)),R(i+843)>.54?0xff6257:0x370315,.27+.47*abs(sin(i*7+t*6)));
 }
 for(int i=0;i<5;i++){
  for(int j=0;j<104;j++){
   double q=j/104.,a=TAU*q;
   double b=.42+.09*i+.05*sin(20*a+t*49+i*23)+.033*sin(54*a-t*115);
   P p=rot({r*b*cos(a),r*b*sin(a)*(.41+.11*i)},i*1.341+t*(i-1.7));
   if(j)seg(p);else move(p);
  }
  stroke(.008*r,0xffb998,.66);
 }
 glow(0,0,.75*r,0xff621e,.82);glow(0,0,.35*r,White,.95);restore();
 for(int i=0;i<3;i++)orbit(o,r*(1.12+.07*i),i*2.18+t*.83,.32+.12*i,.8,Fire,t*4.3);
 arc(o,r,r*.026,0xffcbc6,.88);flare(o,r*.97,Fire,.92);
}
P projectile(){
 double u=e(17.06,18.37);return lerp(placeProp({135,292}),{832,529},u);
}
double sizeOrb(){return (cam.scale*126*(1+.071*sin(16*t)))*(1.+5.3*pow(e(17.04,18.47),4));}
void campus(){
 double u=progress,a=.5-.54*progress;
 P origin={963-79*u,722-89*u};
 double z=1.24-.43*u;
 auto pt=[&](double x,double y,double h=0.){
  return V{x,-h,y}.ry(a).rx(-.371-.31*u).project(origin,z,2410);
 };
 auto block=[&](double x,double y,double w,double l,double h,double f,bool hub){
  int c=blend(Aqua,Scarlet,f);
  P A=pt(x-w,y-l,h),B=pt(x+w,y-l,h),C=pt(x+w,y+l,h),D=pt(x-w,y+l,h);
  P E=pt(x-w,y+l),F=pt(x+w,y+l),G=pt(x+w,y-l);
  poly({B,C,F,G},blend(0x082032,0x410323,f));
  poly({C,D,E,F},blend(0x0d344b,0x490d25,f));
  poly({A,B,C,D},blend(0x32728d,0x9a1942,f));
  poly({A,B,C,D},c,.71,hub?4:1.4);
  poly({C,D,E,F},c,.57,hub?3:1.4);line(G,B,1.7,c,.58);line(F,G,1.7,c,.41);
  int floors=max(1,int(h/24));
  for(int k=0;k<floors;k++){
    P r=lerp(D,E,(k+.47)/floors),s=lerp(C,F,(k+.47)/floors);
    int n=hub?18:3;
    for(int i=0;i<n;i++)if(hub||R(k*17+i+x*2+3001)>.43)line(lerp(r,s,(i+.1)/n),lerp(r,s,(i+.77)/n),hub?7:3,c,.24+.59*R(i+32*k));
  }
 };
 for(int i=-22;i<=22;i++){
  int c=abs(i)<4?Aqua:0x6c77bf;
  line(pt(i*99,-1350),pt(i*99,843),1.35,c,.4);
  line(pt(-2000,i*90),pt(2000,i*90),1.25,c,.28);
 }
 for(int j=-7;j<4;j++)for(int i=-10;i<=10;i++){
  if(abs(i)<4&&j>=-2)continue;
  int id=(j+8)*43+i*13+560;
  double x=i*158,y=163*j;
  if(R(id)<.23)continue;
  double tau=18.77+.00047*hypot(x,y);
  block(x,y,32+24*R(id+100),41+20*R(id+451),42+254*pow(R(id+1111),2.2),e(tau,tau+.144),false);
 }
 double f=e(18.57,18.92);int c=blend(Aqua,Scarlet,f);
 block(0,0,390,139,182,f,true);block(-228,99,120,116,142,f,true);block(228,99,120,116,142,f,true);
 block(0,64,112,144,269,f,true);
 P m=pt(0,208,205);
 poly({pt(-66,211,94),pt(66,211,94),pt(66,211,0),pt(-66,211,0)},0x0b1325);
 for(int i=-2;i<=2;i++)line(pt(i*26,211,0),pt(i*26,211,94),4,c);
 glow(m.x,m.y,203,c,.8);for(int i=0;i<6;i++)neon(m+rot({33,0},i*pi/3),m+rot({33,0},(i+1)*pi/3),3,Ice);
 P b=pt(0,0,289);neon({b.x,-25},b,7+11*beat(18.6,.15),Scarlet,.98);
 flare(b,278,Scarlet,.7);burst(b,t-18.59,162,Fire,920,246);
 double r=198+958*e(18.47,19.68);orbit(origin,r,0,.38,.82,Scarlet,t);
 glow(origin.x,origin.y,866,Scarlet,.49*f,.31);
}
