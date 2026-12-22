#pragma once
// V15. Articulated hands for cut 8 only. Work in the supplied 1024 px
// reference, then project from a wrist frame into the live camera.
// U runs from the little finger to the thumb. V points down the middle ray.
// Z is positive towards camera, reversed for flexion of the far hand.
namespace Cast {
using Vec=V;
inline Vec sub(Vec a,Vec b){return {a.x-b.x,a.y-b.y,a.z-b.z};}
inline double dot3(Vec a,Vec b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline double len(Vec v){return sqrt(dot3(v,v));}
inline P xy(Vec a){return {a.x,a.y};}
struct Opening {
  // The reference pose has a slightly flared, oblique sleeve end.
  static constexpr double angle=.476, offset=-4.2, rise=3.6, radius=47.8, inset=17.5;
  double u,v,n,depth;
  static Opening project(P q) {
    auto a=rot(q,-angle);double v=a.y-rise,n=v/radius;
    return {a.x-offset,v,n,inset*sqrt(sat(1.-n*n))};
  }
  static P point(double s) {
    return rot({offset+inset*sqrt(sat(1.-s*s)),rise+radius*s},angle);
  }
};
struct Finger {
 Vec p[4]; // thumb CMC/MCP/IP/end, other digits MCP/PIP/DIP/end
 double r[4];
};
struct Hand {
 bool far;
 P shoulder,elbow,wrist;
 double k,roll,pitch,yaw,release,grip;
 Finger finger[5];
 Vec orient(Vec a) const {return a.rx(pitch).ry(yaw);}
 Vec pos(Vec a) const {return orient(a)*k;}
 P place(Vec a) const {return wrist+rot({a.x,-a.y},roll);}
 Vec direction(double side,double curl) const {
   return {sin(side)*cos(curl),cos(side)*cos(curl),(far?-1.:1.)*sin(curl)};
 }
 void solve(bool back,double sec){
   far=back;k=far?.463:1.;
   const double wind=G((sec-16.67)/.31),thrust=s(16.76,17.285,sec);
   double relax=s(17.32,18.18,sec);
   grip=wind; release=thrust;
   // The near sleeve has the original shoulder rotation. The trailing sleeve
   // is on the torso. Do not translate or distort either sleeve or the orb.
   if(far){
     shoulder={722,476}; elbow={766,574}; wrist={851,625};
     roll=2.55+.086*wind-.39*thrust+.035*relax;
     pitch=-.245-.055*wind-.18*thrust;
     yaw=-.22+.08*thrust;
   }else{
     shoulder=joint(3); elbow=forwardLimb({400,438},3,cam.swing);
     wrist=forwardLimb({300,410},3,cam.swing);
     roll=-.841+cam.swing-.049*wind+.033*thrust-.028*relax;
     pitch=.071+.047*wind-.129*thrust;
     yaw=-.277-.145*wind+.239*thrust;
   }
   static constexpr double base[5][3]={{29,18,5},{36,86,0},{10,93,-4},{-16,88,-2},{-39,76,4}};
   static constexpr double radii[5][4]={{20,15,12.9,10.9},{13.25,11.0,9.6,8.25},{13.4,11.35,9.85,8.6},
                                           {12.8,10.44,9.12,7.9},{11.1,9.05,7.85,6.88}};
   static constexpr double bones[5][3]={{39,32,26},{44,26,20},{49,30,21},{46,28,20},{35,20,17}};
   static constexpr double spread[2][5]={{.989,.417,.119,-.159,-.468},{1.055,.28,.050,-.165,-.492}};
   static constexpr double biases[5]={.13,.14,.02,-.06,-.14};
   for(int d=0;d<5;d++){
     auto &f=finger[d];
     double delay=d*.012;
     double tension=G((sec-delay-16.64)/.32);
     double open=s(16.90+delay,17.32+delay,sec);
     if(far){tension=G((sec-16.82-delay)/.38);open=s(16.94+delay,17.42+delay,sec);}
     double yaw0=spread[far][d]+biases[d]*(open-.52*tension-.39*relax);
     Vec b={base[d][0],base[d][1],base[d][2]*(far?-1.:1.)};
     f.p[0]=pos(b);
     double bend=(far?.24:.23)+(d>2?.060*(d-2):0.)+tension*(far?.13:.17)-open*(far?.17:.245)+relax*.09;
     for(int j=0;j<4;j++)f.r[j]=k*radii[d][j];
     for(int j=0;j<3;j++){
       double side=yaw0;
       double angle=(j==0?.38:j==1?1.63:2.47)*bend;
       if(d==0){
          side+=j==0?.045:j==1?-.16:-.53;
          angle=(j==0?.31:j==1?.53:.84)*bend+.11;
       }else{
          side+=(-yaw0*.15-.033)*j;
          if(far)angle+=.065*j;
       }
       f.p[j+1]=f.p[j]+pos(direction(side,angle))*bones[d][j];
     }
   }
 }
};
Hand hands[2];
void solve(){hands[0].solve(false,t);hands[1].solve(true,t);}
}
