#pragma once
// Two-hand sword stance. Source coordinates are in the reference pose.
// Positive Z points out of the drawing. Both hands follow the weapon,
// forearms and upper arms are solved independently from fixed shoulders.
namespace Grasp {
constexpr P axis={267.5,658.};
constexpr double restAngle=-2.214297435588181; // hilt runs down (3, 4)
constexpr double bladeAngle=-2.083;
constexpr double gripOffset[2]={74.,160.};
constexpr P contact[2]={{311.9,717.2},{363.5,786.0}};
Plate farArm,frontArm;
inline double length(V p){return hypot(p.x,p.y,p.z);}
inline P flat(V a){return {a.x,a.y};}
inline V delta(V a,V b){return a+b*(-1.);}
double angle(){return cam.swing+bladeAngle-restAngle;}
P moveWithGrip(P a){return joint(2)+rot(a-axis,angle());}
P gripUV(P p){return axis+rot(p-joint(2),-angle());}
struct Link{
 P start,ref,dir,oldDir;
 double invRatio;
 void setup(P a,P b,P x,P y){
   start=x;ref=a;
   double prior=hypot(b.x-a.x,b.y-a.y),after=hypot(y.x-x.x,y.y-x.y);
   dir=(y-x)*(1./after);oldDir=(b-a)*(1./prior);invRatio=prior/after;
 }
 P back(P p)const{
   auto q=p-start;
   return ref+oldDir*((q.x*dir.x+q.y*dir.y)*invRatio)+P{-oldDir.y,oldDir.x}*(q.y*dir.x-q.x*dir.y);
 }
};
struct Chain {
 V shoulder,elbow,palm;
 double handLength;
 V bent,held,gripped,wrist;
 P along,across;
 double handSpan,foreSpan;
 Link upper,sleeve;
 // The guard-side metacarpus rides the handle, including its depth.
 // Solve the two links to the wrist. This allows the joint angle to
 // change while the grip and the two bone lengths remain constant.
 V lever() const {
   constexpr double v=46.,u=-15.8;
   return {.8*v+.6*u,-.6*v+.8*u,-sqrt(sq(handLength)-sq(v)-sq(u))};
 }
 void solveGuard(){
   V lever0=lever();
   wrist=palm+lever0;
   held=gripped+lever0.rz(angle());
   V line=delta(held,shoulder),arm=delta(elbow,shoulder);
   double D=length(line),a=length(arm),b=length(delta(elbow,wrist));
   V d=line.norm(),pole=delta(arm,d*Palm::dot3(d,arm)).norm();
   double u=(a*a-b*b+D*D)/(2*D);
   bent=shoulder+d*u+pole*sqrt(max(0.,a*a-u*u));
   P direction=flat(bent)-flat(held);
   foreSpan=hypot(direction.x,direction.y);
   along=direction*(1./foreSpan);across={-along.y,along.x};
   handSpan=hypot(lever0.x,lever0.y);
   // Retain the seam and weave anchors of the original armour plate.
   upper.setup({531.,547.},{427.,601.},flat(shoulder),flat(bent));
   sleeve.setup({427.,601.},{346.,682.},flat(bent),flat(held));
 }
 P centre(double reach)const{
   if(reach<handSpan)return lerp(flat(gripped),flat(held),reach/handSpan);
   return flat(held)+along*(reach-handSpan);
 }
 double offset(double l)const{
   P v=flat(gripped)-flat(held);
   return (v.x*across.x+v.y*across.y)*s(-1.,-handSpan,l);
 }
 void solve(){
   P w=moveWithGrip(flat(palm));
   gripped={w.x,w.y,palm.z};
   if(palm.x==contact[0].x){solveGuard();return;}
   // The pommel hand retains the original projection.
   V line=delta(gripped,shoulder),arm=delta(elbow,shoulder);
   double total=length(line),a=length(arm),b=length(delta(elbow,palm));
   V d=line.norm();
   // Project the elbow pole onto the plane normal to the reach.
   V pole=delta(arm,d*Palm::dot3(d,arm)).norm();
   double u=(a*a-b*b+total*total)/(2*total);
   bent=shoulder+d*u+pole*sqrt(max(0.,a*a-u*u));
   wrist=palm+delta(elbow,palm)*(handLength/b);
   held=gripped+delta(bent,gripped)*(handLength/b);
   P direction=flat(bent)-w;
   double span=hypot(direction.x,direction.y);
   along=direction*(1./span);across={-along.y,along.x};
   handSpan=span*handLength/b;foreSpan=span-handSpan;
   upper.setup(flat(shoulder),flat(elbow),flat(shoulder),flat(bent));
   sleeve.setup(flat(elbow),flat(wrist),flat(bent),flat(held));
 }
 P inverse(P p,int side)const{
   P v=sleeve.back(p),sep=p-flat(bent);
   double across=sep.x*sleeve.dir.x+sep.y*sleeve.dir.y;
   if(side)across=min(across,((p.y-bent.y)-.6*(p.x-bent.x))*.95);
   double fade=s(45.,-48.,across);
   P z=lerp(v,upper.back(p),fade);
   double anchor=side?s(769.,695.,p.y)*s(565.,648.,p.x):s(421.,477.,p.x);
   return lerp(z,p,anchor);
 }
};
Chain arms[]={{{531,547,76},{424,595,-72},{contact[0].x,contact[0].y,94.},66.},
              {{739,584,0},{615,801,55},{contact[1].x,contact[1].y,175.},59.}};
void solve(){for(auto &a:arms)a.solve();}
double wristRadius(int side,double l,double span){
 return (side?22.4:21.5)+5.1*s(-.17,-.71,l/span)+1.05*G((l+6.)/10.);
}
// Coordinates are in the moving wrist frame. Positive length goes to
// the elbow. On the guard hand the visible edge recedes into the sleeve.
inline double guardDepth(double y){return 13.6*sqrt(sat(1.-sq(y/29.)));}
inline double cuffDistance(int side,double l,double y){
 return side?l+8.*sqrt(sat(1.-sq(y/33.))):l+2.5-guardDepth(y);
}
Col wristShade(int side,double l,double y,double span){
 double yn=clamp((y+(side?1.6:-.7)*s(0.,-20.,l))/wristRadius(side,l,span),-1.,1.);
 double t=cuffDistance(side,l,y);
 double shadow=(.75+.25*s(3.,-13.,t))*(1.-.16*G((t+3.)/3.5));
 double key=sat(.44-.31*yn-.28*sq(yn)+.15*G((yn+.58)/.37));
 Col skin=mix({73,36,39},{168,106,96},key)*shadow;
 return skin+Col{16.,4.,2.}*(G((yn+.86)/.18)*s(3.,-14.,t));
}
#include "knuckles.hpp"
void prepare(){
 Knuckles::bake();
 static Matte back,fore;
 back.open();
 back.start(255,701);back.to(321,606);back.to(510,493);back.to(525,605);
 back.to(489,634);back.to(479,643);back.to(451,674);back.to(401,699);
 back.to(266,702);back.close();
 fore.open();
 fore.start(220,700);fore.to(404,698);fore.to(467,712);
 fore.curve(489,726,529,736,558,741);
 fore.curve(580,744,592,742,611,744);
 fore.curve(647,745,659,731,664,702);
 fore.to(686,601);fore.to(866,573);fore.to(870,786);
 fore.to(725,825);fore.to(660,876);fore.to(530,864);
 fore.curve(493,838,460,813,424,811);
 fore.curve(393,809,377,832,343,811);
 fore.to(280,809);fore.to(245,784);fore.close();
 auto &body=torso[2];
 static Plate original;original=body;
 for(int j=466;j<=965;j++)for(int i=195;i<873;i++){
   auto src=read(original.b[j][i]);
   if(src.alpha<.001)continue;
   // Recover the independent upper arm plates and the torso behind them.
   // No skin or silhouette from the source grip will enter the new cuffs.
   double join=s(694.,701.,j);
   double top=back.value(i,j)*(1.-join)*s(499.,475.,i);
   double near=fore.value(i,j)*s(605.,658.,j);
   if(i<390&&j>=690&&j<802)near=join;
   double low=812.+.005*sq(i-421.)+4.*s(411.,390.,i);
   if(i>=363&&i<488&&j>783)near*=s(low+2.,low-1.,j);
   if(i<373&&j>=690&&j<804)top=max(top,1.-join);
   if(i<488&&j<704&&i>=373)near=0.;
   // Remove the original guard and pommel. The grip core is redrawn
   // along the same axis as the blade, behind the fingers.
   double trim=s(317.,328.,i+.48*(j-650.));
   if(i<348&&j<666)top*=trim;
   farArm.b[j][i]=(src*top).pixel();
   if(i>409&&i<489&&j>688&&j<735){
     double z=717.+.118*(i-425.);
     near*=s(z-1.8,z+2.1,j);
   }
   frontArm.b[j][i]=(src*near).pixel();
   double cut=max(top,near);
   if(i<472&&j<938)cut=1.;
   if(i<495&&j>=701&&j<738)cut=max(cut,s(711.,720.,j));
   if(i<493&&j>706&&j<837)cut=max(cut,s(706.,721.,j));
   if(j>=804&&j<937&&i<515)cut=1.;
   if(cut<=.001)continue;
   Matted under{};
   if(i>=472&&i<756&&j>674&&j<874){
     double side=480.+.395*(j-715.);
     double a=s(side-1.,side+2.,i)*s(741.,725.,i);
     double upper=714.+27.*s(455.,561.,i)-45.*s(611.,671.,i);
     double xx=clamp(i+.18*max(0.,j-upper),490.,672.);
     // Continue armour texture across the occluded part of the torso.
     auto c=original.at({xx,upper-3.6-abs(upper-j)*.54});
     auto d=original.at({clamp(i+5.,562.,677.),882.+.11*(j-839.)});
     double shade=1.-.71*s(-9.,31.,j-upper);
     Col col=mix(c.col*shade,d.col*.74,s(749.,855.,j))+Col{7.,3.,6.};
     // The shoulder plate stays opaque and fixed where it covers this seam.
     double k=max(s(635.,669.,i),s(upper+4.,upper-10.,j));
     if(i<495&&j>707)k*=s(472.,495.,i);
     col=mix(col,src.col,k);
     under={col*a,a};
   }
   if(j>815&&i>522&&i<739)cut*=s(871.,852.,j);
   if(i>650)cut*=s(688.,651.,i);
   body.b[j][i]=(src*(1.-cut)+under*cut).pixel();
 }
}
Matted hilt(P p){
 P g=rot(gripUV(p)-axis,-restAngle);
 double x=-g.x,y=g.y;
 if(x<8||x>318||abs(y)>35.)return {};
 double cap=s(259.,295.,x);
 double radius=18.+3.*s(217.,278.,x)+12.*cap-9.*s(302.,317.,x);
 double a=s(radius+.81,radius-.8,abs(y))*s(318.,316.,x+.0033*y*y);
 if(a<=0.)return {};
 double u=y/radius;
 double band=frac((x+6.*u)/12.);
 double shine=G((u-.39)/.16);
 auto leather=mix({18,10,21},{91,39,52},.5+.43*u+shine*.14);
 leather=leather*(.68+.32*s(.02,.27,band)-.31*s(.72,1.,band));
 leather=leather+Col{26,17,20}*(G((band-.23)/.105)*(.45+.55*u));
 auto metal=Col{30,24,40}+Col{93,87,109}*(shine*.65+.47*G((u+.78)/.09)+.18*G(u/.55));
 metal=metal+Col{171,22,30}*(G((x-300.)/2.)+.6*G((x-273.)/1.65));
 double steel=max(s(266.,272.,x),s(44.,39.,x));
 double shading=s(165.,216.,x);
 metal=metal+Col{88,75,91}*(G((x-311.)/1.55)*(.43+.48*u));
 auto c=mix(leather,metal,steel)+Col{87,9,14}*(G((u+.93)/.084)+.56*G((u-.88)/.08));
 return {c*(a*(.57+.43*shading)),a};
}
#include "bracers.hpp"
Matted surface(P p,Matted suit){
 if(p.x<184||p.x>866||p.y<473||p.y>985)return suit;
 auto far=sleeved(p,0),near=sleeved(p,1);
 suit.col=suit.col*(1.-.18*near.alpha);
 // Palm heels and thumbs are behind the weapon, fingers wrap in front.
 // No alpha subtraction and no texture of a second hand under the skin.
 Matted base=far.over(suit);
 base=near.over(base);
 if(p.x<564.&&p.y>=611.)base=hilt(p).over(base);
 if(p.x>500.||p.y<650.||p.y>895.)return base;
 return Knuckles::at(gripUV(p),base);
}
}
