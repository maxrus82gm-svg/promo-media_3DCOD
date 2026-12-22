#pragma once
// A small articulated hand for the cube shot. Orthographic height buffer in
// the forearm frame. Each phalanx is a tapered swept sphere, with actual
// depth sorting, reflected light from the cube and short-range occlusion.
namespace Palm {
constexpr int S=2,x0=36,y0=532,w=272*S,h=182*S;
constexpr double bottom=-200.;
struct Surface{float z,u,v;int part;};
Surface field[h][w];
Matted skinLayer[h][w];
struct Finger {V point[4];double radius[4];};
// From the small finger on the front edge of the palm to the thumb on the
// opposite edge. Each starts at its metacarpal joint. Z faces the camera.
constexpr Finger rest[5]={
 {{{127,639,12},{96,626,18},{84,608,15},{76,600,5}}, {12.1,10.1,9.0,8.1}},
 {{{139,642,15},{117,618,17},{108,596,13},{107,581,3}}, {14.1,10.8,9.9,8.9}},
 {{{160,637,8},{142,609,12},{138,586,9},{141,571,-3}}, {14.1,11.5,10.1,9.4}},
 {{{181,631,2},{168,604,7},{171,584,3},{179,573,-7}}, {14.2,11.4,10.3,9.4}},
 {{{241,653,-8},{227,628,-13},{217,608,-13},{216,594,-8}}, {22.2,15.1,12.7,11.1}}
};
Finger poseDigit(int i,double time){
 Finger out=rest[i];
 double p=time-.041*i;
 double cue=G((p-5.43)/.40)-.82*G((p-6.16)/.39)+1.15*G((p-7.12)/.34)-1.45*s(7.34,7.83,p);
 double curl=(.073*cue+.017*sin(3.8*p+.88*i))*(i==4?.67:1.);
 for(int j=1;j<=3;j++){
   V d=rest[i].point[j]+rest[i].point[j-1]*(-1);
   out.point[j]=out.point[j-1]+d.rx(.54*j*curl).rz((i==4?-1.:1.)*curl*(.33+.48*j));
 }
 return out;
}
inline void stamp(int x,int y,double depth,int part,double u,double v,double blend){
 auto &old=field[y][x];
 if(depth<old.z-blend)return;
 double c=sat(.5+.5*(depth-old.z)/blend);
 double z=lerp(old.z,depth,c)+blend*c*(1.-c);
 if(depth>old.z){old.u=u;old.v=v;old.part=part;}
 old.z=z;
}
void pad(double x,double y,double z,double rx,double ry,double rz,double angle,double smooth){
 double a=cos(angle),b=sin(angle);
 int xa=max(0,int(S*(x-rx-x0-3))),xb=min(w,int(S*(x+rx-x0+3)));
 for(int j=0;j<h;j++)for(int i=xa;i<xb;i++){
   double u=x0+i/double(S)-x,v=y0+j/double(S)-y;
   double d=1.-sq((u*a+v*b)/rx)-sq((v*a-u*b)/ry);
   if(d>0)stamp(i,j,z+rz*sqrt(d),-1,u,v,smooth);
 }
}
void bone(V a,V b,double ra,double rb,int digit,int index){
 V d=b+a*(-1.);
 double dr=rb-ra,den=d.x*d.x+d.y*d.y-dr*dr;
 double ox=sqrt(d.x*d.x+d.y*d.y);
 int xa=max(0,int(S*(min(a.x-ra,b.x-rb)-x0-1)));
 int xb=min(w,int(S*(max(a.x+ra,b.x+rb)-x0+1)));
 int ya=max(0,int(S*(min(a.y-ra,b.y-rb)-y0-1)));
 int yb=min(h,int(S*(max(a.y+ra,b.y+rb)-y0+1)));
 for(int j=ya;j<yb;j++)for(int i=xa;i<xb;i++){
    double x=x0+i/double(S)-a.x,y=y0+j/double(S)-a.y;
    double mid=(x*d.x+y*d.y+ra*dr)/den;
    double c=ra*ra-x*x-y*y+mid*mid*den;
    if(c<=0)continue;
    double t=sat(mid+d.z*sqrt(c/(den*(den+d.z*d.z))));
    double z=c-den*sq(t-mid);if(z<=0)continue;
    double radius=ra+dr*t;
    double side=(d.x*y-d.y*x)/(ox*radius);
    double along=clamp(mid,-.66,1.7)+index;
    double joint=G((along-1.+.053*sq(side))/.057)+.69*G((along-2.+.06*side)/.063);
    double depth=a.z+t*d.z+sqrt(z)-.38*joint;
    stamp(i,j,depth,digit,along,side,index==0?6.6:2.1);
 }
}
inline double value(int x,int y,double z){
 double r=field[clamp(y,0,h-1)][clamp(x,0,w-1)].z;
 if(r<bottom+1)return z-2.;
 return clamp(r,z-5.,z+5.);
}
void light(int i,int j){
 auto v=field[j][i];if(v.z<=bottom+1){skinLayer[j][i]={};return;}
 double x=x0+i/double(S),y=y0+j/double(S),z=v.z;
 V n={value(i-2,j,z)-value(i+2,j,z),value(i,j-2,z)-value(i,j+2,z),2.};
 n=n.norm();
 double occlusion=0;
 const int offsets[][2]={{8,0},{-8,0},{0,8},{0,-8},{6,6},{6,-6},{-6,6},{-6,-6}};
 for(auto &u:offsets){
   int x1=clamp(i+u[0]*S,0,w-1),y1=clamp(j+u[1]*S,0,h-1);
   double dz=field[y1][x1].z-z;
   occlusion+=sat((u[0]*n.x+u[1]*n.y+dz*n.z-1.2)/9.);
 }
 double occ=1.-.114*occlusion;
 double fill=s(696.,579.,y);
 double front=sat(.50*n.z-.76*n.y-.41*n.x+.12);
 double diffuse=sat(.35+.63*front);
 double rim=pow(1.-max(0.,n.z),2.);
 double heat=sat(.64*fill+.34*front-.05);
 double edge=sat((.75*n.x-.44*n.y+.31*n.z));
 double shine=pow(sat(.86*n.z-.46*n.y-.21*n.x),15.);
 double r=v.u,b=v.v;
 double nail=0,crease=0,padLight=0;
 if(v.part>=0){
   double q=(v.part==4?.58:.565);
   nail=s(1.1,.80,sq((r-2.88)/.48)+sq((b+.044)/q))*s(2.32,2.46,r);
   crease=(.22*G((r-1.0+.053*b*b)/.047)+.104*G((r-.9+.03*b)/.042)+.16*G((r-2.+.06*b)/.053))*G(b/.9);
   crease+=.10*G((r-.30+.23*b*b)/.095)*G((b+.1)/.74);
   padLight=.043*G((r-2.76)/.68);
 }else{
   double palm=s(123.,174.,x)*s(265.,222.,x);
   crease=.10*palm*G((y-645.-.39*(x-178)-.002*sq(x-178))/1.45);
   crease+=.072*palm*G((y-657.-.26*(x-179)+.002*sq(x-179))/1.2);
 }
 double grain=1.1*sin(2.71*x+sin(y*3.))+.8*sin(3.7*y+3.7*x);
 Col c=mix({46,16,23},{169,100,86},pow(diffuse,1.31)*.84+.16*fill);
 c=c*(.65+.28*fill+padLight);
 c=c+Col{28.,7.,2.}*(heat*.86)+Col{16.,10.,8.}*shine;
 c=c+Col{47,28,32}*(rim*(.44+.59*fill))+Col{14,16,26}*pow(edge,4.);
 c=c*(occ*(1.-crease));
 if(v.part>=0){
   double line=G((r-2.47+.21*sq(b))/.057)*G(b/.57);
   double nailLight=G((b+.21)/.213)*G((r-2.89)/.35);
   c=c*(1.-.127*line);
   c=mix(c,c*.96+Col{23,20,25}+Col{32,21,18}*nailLight,nail*.82);
   c=c*(1.-.091*G((r-1.18)/.36));
 }
 c=c*(1.-.065*G((y-651-.47*(x-195))/4.3)*G((x-178)/41.));
 double lightSide=pow(sat(-.88*n.y-.24*n.x+.23*n.z),3.8);
 c=c+Col{25,6,4}*lightSide;
 c=c+Col{1.,.7,.66}*grain;
 double wrist=s(233.,287.,x)*s(620.,665.,y);
 c=c*(1.-.16*wrist);
 skinLayer[j][i]={c,1};
}
void build(double time){
 for(auto &row:field)for(auto &v:row)v={float(bottom),0,0,-2};
 // Thenar and hypothenar pads are continuous with the heel at the cuff.
 pad(242.,666.,-5.,44.4,30.8,30.,.23,13.);
 pad(186.,651.,-6.,86.,26.,30.,.32,13.);
 pad(173.,655.,6.,64.,17.85,23.,.32,16.);
 pad(218.,665.,1.,50.,20.7,24.,.30,12.);
 pad(218.,646.,-12.,44.,23.,28.,.33,14.);
 pad(142.,642.,-2.,43.,18.,25.,.30,12.);
 for(int i=0;i<5;i++){
    auto f=poseDigit(i,time);
    for(int k=0;k<3;k++)bone(f.point[k],f.point[k+1],f.radius[k],f.radius[k+1],i,k);
 }
 #pragma omp parallel for num_threads(5)
 for(int j=0;j<h;j++)for(int i=0;i<w;i++)light(i,j);
}
Matted replace(P p,Matted old){
 if(p.x>=299||p.y>=706)return old;
 if(p.x<x0||p.y<y0)return {};
 double x=(p.x-x0)*S,y=(p.y-y0)*S;
 int i=int(x),j=int(y);double a=x-i,b=y-j;
 auto uv=[&](int i,int j){return skinLayer[j][i];};
 auto shade=(uv(i,j)*(1.-a)+uv(i+1,j)*a)*(1.-b)+(uv(i,j+1)*(1.-a)+uv(i+1,j+1)*a)*b;
 // Join along the inside arc of the fixed cuff. No original finger remains.
 double d=sq((p.x-240.)/47.8)+sq((p.y-662.)/35.);
 double keep=s(624.,659.,p.y)*s(192.,224.,p.x)*s(.63,1.025,d);
 keep=max(keep,s(276.,292.,p.x)*s(627.,649.,p.y));
 return shade.over(old*keep);
}
}
