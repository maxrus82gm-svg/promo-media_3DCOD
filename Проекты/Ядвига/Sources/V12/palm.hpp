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
// Right hand. Screen x points right and y down. Depth points to camera.
// The palm normal, distal direction and radial (thumb) axis are orthogonal.
double dot3(V p,V q){return p.x*q.x+p.y*q.y+p.z*q.z;}
V cross3(V p,V q){return {p.y*q.z-p.z*q.y,p.z*q.x-p.x*q.z,p.x*q.y-p.y*q.x};}
const V F=V{-.882,-.172,.432}.norm();
const V D=V{.45,-.81,.416};
const V N=(D+F*(-dot3(F,D))).norm();
const V T=cross3(N,F).norm();
const V wristCentre={253,666,-4};
V local(double length,double across,double height){
 return wristCentre+F*length+T*across+N*height;
}
struct Ray {double reach,offset,cup,fan,len[3],flex[3],r[4];};
// Index, middle, ring and small finger. Angles are cumulative relative
// to the palm plane. Flexion at the last joint follows the middle joint.
constexpr Ray rays[]={
 {110,32,2,.169,{40.,25.,17.},{.16,.44,.685},{12.,9.4,8.2,7.3}},
 {108,10,0,-.009,{43.,27.,18.},{.24,.675,.96},{12.1,9.7,8.4,7.4}},
 {101,-12,1,-.097,{40.,25.,17.},{.285,.81,1.12},{11.45,9.3,8.,7.05}},
 {88,-32,4,-.209,{33.,19.,14.},{.29,.877,1.18},{10.1,8.2,7.1,6.25}}
};
Finger poseDigit(int i,double time){
 Finger out{};
 double p=time-.033*i;
 double cue=G((p-5.48)/.46)-.74*G((p-6.09)/.33)+.84*G((p-7.04)/.39)-1.04*s(7.36,7.84,p);
 double action=.068*cue+.008*sin(3.92*p+.42*i);
 if(i==4){
   // The thumb has a saddle joint, one metacarpal and only two phalanges.
   // Opposition brings it across the radial side of the palm.
   out=Finger{{local(16,18,0)},{20,14.1,10.5,8.6}};
   const double dist[]={40.,26.,18.5};
   for(int k=0;k<3;k++){
     double a=1.02-.297*k+.45*action,opp=.18+.296*k+action;
     V direction=(F*cos(a)+T*sin(a))*cos(opp)+N*sin(opp);
     out.point[k+1]=out.point[k]+direction*dist[k];
   }
 }else{
   const Ray& r=rays[i];
   out.point[0]=local(r.reach,r.offset,r.cup);
   V axis=F*cos(r.fan)+T*sin(r.fan);
   for(int k=0;k<3;k++){
     double a=r.flex[k]-(.67+.51*k)*action;
     out.point[k+1]=out.point[k]+(axis*cos(a)+N*sin(a))*r.len[k];
   }
   for(int k=0;k<4;k++)out.radius[k]=r.r[k];
 }
 return out;
}
const Finger rest[]={poseDigit(0,5.),poseDigit(1,5.),poseDigit(2,5.),poseDigit(3,5.),poseDigit(4,5.)};
inline void stamp(int x,int y,double depth,int part,double u,double v,double blend){
 auto &old=field[y][x];
 if(depth<old.z-blend)return;
 double c=sat(.5+.5*(depth-old.z)/blend);
 double z=lerp(old.z,depth,c)+blend*c*(1.-c);
 if(depth>old.z){old.u=u;old.v=v;old.part=part;}
 old.z=z;
}
void bone(V a,V b,double ra,double rb,int digit,int index){
 V d=b+a*(-1.);
 double dr=rb-ra,den=max(.01,d.x*d.x+d.y*d.y-dr*dr);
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
 double occ=1.-.099*occlusion;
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
   padLight=.052*G((r-2.76)/.68);
 }else{
   double palm=s(123.,174.,x)*s(265.,222.,x);
   crease= .04*palm*G((y-645.-.39*(x-178)-.002*sq(x-178))/1.45);
   crease+=.072*palm*G((y-657.-.26*(x-179)+.002*sq(x-179))/1.2);
 }
 double grain=1.3*sin(2.71*x+sin(y*3.))+.8*sin(3.7*y+3.7*x);
 Col c=mix({46,16,23},{169,100,86},pow(diffuse,1.31)*.84+.16*fill);
 c=c*(.75+.19*fill+padLight);
 c=c+Col{28.,7.,2.}*(heat*.86)+Col{16.,10.,8.}*shine;
 c=c+Col{47,28,32}*(rim*(.44+.59*fill))+Col{14,16,26}*pow(edge,4.);
 c=c*(occ*(1.-crease));
 if(v.part>=0){
   double line=G((r-2.47+.21*sq(b))/.057)*G(b/.57);
   double nailLight=G((b+.21)/.213)*G((r-2.89)/.35);
   c=c*(1.-.048*line);
   c=mix(c,c*.96+Col{23,20,25}+Col{32,21,18}*nailLight,nail*.20);
   c=c*(1.-.091*G((r-1.18)/.36));
 }
 c=c*(1.-.065*G((y-651-.47*(x-195))/4.3)*G((x-178)/41.));
 // Fine folds follow the thenar eminence and the bases of the fingers.
 double thenar=G((x-215.+.83*(y-658.)-.022*sq(y-658.))/19.);
 double palmLife=G((x-192.+.52*(y-640.)-.016*sq(y-640.))/1.65)*G((y-636.)/19.);
 double lineB=G((y-631.-.54*(x-183.)-.0038*sq(x-183.))/1.5)*G((x-174.)/29.);
 c=c*(1.-.095*palmLife-.084*lineB+.052*thenar*G((y-644.)/16.));
 double lightSide=pow(sat(-.88*n.y-.24*n.x+.23*n.z),3.8);
 c=c+Col{25,6,4}*lightSide;
 c=c+Col{1.,.7,.66}*grain;
 double wrist=s(233.,287.,x)*s(620.,665.,y);
 c=c*(1.-.16*wrist);
 skinLayer[j][i]={c,1};
}
// Orthographic intersection with a tilted ellipsoid in palm space.
void muscle(double len,double across,double thick,double rx,double ry,double rz,double blend){
 auto center=local(len,across,thick);
 V axes[3]={F*(1./rx),T*(1./ry),N*(1./rz)};
 double A=0;for(V a:axes)A+=a.z*a.z;
 double sx=hypot(rx*F.x,ry*T.x,rz*N.x),sy=hypot(rx*F.y,ry*T.y,rz*N.y);
 int xa=max(0,int(S*(center.x-sx-x0-2))),xb=min(w,int(S*(center.x+sx-x0+2)));
 int ya=max(0,int(S*(center.y-sy-y0-2))),yb=min(h,int(S*(center.y+sy-y0+2)));
 for(int j=ya;j<yb;j++)for(int i=xa;i<xb;i++){
   double x=x0+i/double(S)-center.x,y=y0+j/double(S)-center.y;
   double B=0,C=-1;
   for(auto a:axes){double k=x*a.x+y*a.y;B+=k*a.z;C+=k*k;}
   double det=B*B-A*C;if(det<0)continue;
   double z=(sqrt(det)-B)/A;
   V rel={x,y,z};
   stamp(i,j,z+center.z,-1,len+dot3(F,rel),across+dot3(T,rel),blend);
 }
}
void build(double time){
 for(auto &row:field)for(auto &v:row)v={float(bottom),0,0,-2};
 muscle(10,0,0,43,38,25,14.);
 muscle(34,0,0,54,38,23,15.);
 muscle(63,32,4,34,16,14,13.);
 muscle(79,31,3,30,16,14,12.);
 muscle(56,0,0,57,41,19,14.);
 muscle(83,0,-2,33,46,17,14.);
 muscle(96,0,1,24,41,14,13.);
 muscle(61,-24,3,41,20,17,11.);
 muscle(42,18,9,40,22,18,14.);
 muscle(63,3,0,57,46,19,14.);
 for(int i=0;i<5;i++){
    auto f=poseDigit(i,time);
    if(i==4){
      // First web space runs from the radial palm to the base of the thumb.
      V a=local(80,34,2),d=f.point[1];
      bone(a,d+V{-5.,-1.,3.},11.45,14.1,-1,0);
    }
    if(i<4)bone(local(rays[i].reach-39,rays[i].offset*.84,-4.),f.point[0],14.4,f.radius[0],-1,0);
    for(int k=0;k<3;k++)bone(f.point[k],f.point[k+1],f.radius[k],f.radius[k+1],i,k);
 }
 static float buf[h][w];
 for(int turn=0;turn<2;turn++){
   #pragma omp parallel for num_threads(5)
   for(int j=0;j<h;j++)for(int i=0;i<w;i++){
     auto z=field[j][i].z;buf[j][i]=z;
     if(z<bottom+1)continue;
     double sum=0,den=0;
     for(int k=-6;k<=6;k++){
        float r=field[clamp(j+turn*k,0,h-1)][clamp(i+(1-turn)*k,0,w-1)].z;
        if(r<=bottom+1)continue;
        double weight=G(k/4.7)*G((r-z)/13.);
        sum+=weight*r;den+=weight;
     }
     buf[j][i]=sum/den;
   }
   for(int j=0;j<h;j++)for(int i=0;i<w;i++)field[j][i].z=buf[j][i];
 }
 #pragma omp parallel for num_threads(5)
 for(int j=0;j<h;j++)for(int i=0;i<w;i++)light(i,j);
}
Matted replace(P p,Matted old){
 if(p.x>=299||p.y>=712)return old;
 if(p.x<x0||p.y<y0)return {};
 double x=(p.x-x0)*S,y=(p.y-y0)*S;
 int i=int(x),j=int(y);double a=x-i,b=y-j;
 auto uv=[&](int i,int j){return skinLayer[j][i];};
 auto shade=(uv(i,j)*(1.-a)+uv(i+1,j)*a)*(1.-b)+(uv(i,j+1)*(1.-a)+uv(i+1,j+1)*a)*b;
 // Join along the inside arc of the fixed cuff. No original finger remains.

 double keep=s(630.,660.,p.y)*s(219.,224.,p.x+.48*(p.y-676.));
 keep=max(keep,s(699.,712.,p.y));
 keep=max(keep,s(276.,292.,p.x)*s(627.,649.,p.y));
 double rim=s(1.04,.91,sq((p.x-251.)/38.)+sq((p.y-673.)/26.));
 double join=s(240.,282.,p.x+.12*(p.y-664.))*s(605.,657.,p.y);
 auto lining=Matted{Col{58,21,24}*rim,rim};
 auto base=(old*keep).over(lining);
 return (shade*(1.-join*.67*s(.7,.99,base.alpha))).over(base);
}
}
