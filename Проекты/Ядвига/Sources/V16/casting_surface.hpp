#pragma once
// Surface of the hands. Each finger is a chain of tapered swept spheres,
// joined with the thenar, hypothenar and transverse arches in a depth buffer.
// Position, visibility, normals and shading are recomputed for each exposure.
#include "casting_rig.hpp"
namespace Cast {
constexpr int SS=2, N=SS*276, X0=138, Y0=49;
struct Map {
 struct Point {float z=-400,groove=0,nail=0;};
 Point z[N][N];
 Pix image[N][N];
 Hand h;
 Vec vec(Vec p)const{return h.orient(p);}
 static double smooth(double a,double b,double k){
   double t=max(0.,k-abs(a-b));return max(a,b)+t*t/(4*k);
 }
 template<class F> void rect(double x0,double y0,double x1,double y1,F fn){
   int l=max(1,int((X0+x0)*SS)),r=min(N-2,int((X0+x1)*SS)+1);
   int u=max(1,int((Y0+y0)*SS)),v=min(N-2,int((Y0+y1)*SS)+1);
   for(int y=u;y<=v;y++)for(int x=l;x<=r;x++)
      fn(z[y][x],x*(1./SS)-X0,y*(1./SS)-Y0);
 }
 // Evaluate the positive root of an arbitrarily oriented ellipsoid.
 void muscle(Vec center,Vec radius,double angle,double blend){
   auto a=vec(Vec{1,0,0}.rz(angle)),b=vec(Vec{0,1,0}.rz(angle)),c=vec({0,0,1});
   center=vec(center);
   double xr=sqrt(sq(a.x*radius.x)+sq(b.x*radius.y)+sq(c.x*radius.z));
   double yr=sqrt(sq(a.y*radius.x)+sq(b.y*radius.y)+sq(c.y*radius.z));
   a=a*(1/radius.x);b=b*(1/radius.y);c=c*(1/radius.z);
   double A=sq(a.z)+sq(b.z)+sq(c.z);
   rect(center.x-xr,center.y-yr,center.x+xr,center.y+yr,[&](Point& p,double x,double y){
     x-=center.x;y-=center.y;
     double l=x*a.x+y*a.y,m=x*b.x+y*b.y,n=x*c.x+y*c.y;
     double B=l*a.z+m*b.z+n*c.z, C=l*l+m*m+n*n-1;
     double disc=B*B-A*C;
     if(disc>=0)p.z=smooth(p.z,center.z+(-B+sqrt(disc))/A,blend);
   });
 }
 void bone(Vec a,Vec b,double r,double q,double soft){
   auto d=sub(b,a);double dr=q-r,C=d.x*d.x+d.y*d.y-dr*dr;
   rect(min(a.x-r,b.x-q),min(a.y-r,b.y-q),max(a.x+r,b.x+q),max(a.y+r,b.y+q),[&](Point& p,double x,double y){
     x-=a.x;y-=a.y;
     double B=x*d.x+y*d.y+r*dr, A=r*r-x*x-y*y;
     double disc=B*B+C*A;
     if(disc<0)return;
     double u=sat((B+d.z*sqrt(disc/(C+d.z*d.z)))/C);
     double root=A+u*(2*B-C*u);if(root<0)return;
     double depth=a.z+d.z*u+sqrt(root);
     p.z=smooth(p.z,depth,soft);
   });
 }
 void skin(){
   // A narrower carpal section enters the flared armour.
   muscle({0,4,-1},{37,35,21},0,8);
   muscle({0,49,-3},{48.6,58.,20},.01,10);
   muscle({.4,69,-1},{52,29,17},.10,8);
   if(!h.far){
     muscle({25,33,7.7},{21,36,16},-.33,7.);
     muscle({-26,39,3.4},{19,39,15},.25,9.);
     muscle({1,72,4},{47,20,12.6},.10,8.);
     muscle({38,52,3},{15,26,11},-.33,6.);
   }else{
     muscle({26,35,2},{19,35,15},-.32,10.);
     muscle({-22,48,3},{21,38,13},.26,10.);
   }
   for(int d=0;d<5;d++){
     auto f=h.finger[d];
     for(Vec& p:f.p)p=p*(1./h.k);
     for(auto &v:f.r)v/=h.k;
     if(d>0){
       Vec a=f.p[0];
       Vec b=a+vec({-2.*(2-d),-20.,h.far?2.:-1.});
       bone(b,a,f.r[0]+1.6,f.r[0],6.);
       if(d<4){
          Vec next=h.finger[d+1].p[0]*(1./h.k);
          bone(a+vec({0,-5,0}),next+vec({0,-5,0}),12.2,10.7,4.);
       }
     }
     for(int j=0;j<3;j++){
       Vec a=f.p[j],b=f.p[j+1],v=sub(b,a);
       double r=f.r[j],q=f.r[j+1];
       Vec m=a+v*.54;
       double mid=(r+q)*(j==0?.481:j==1?.466:.534);
       bone(a,m,r,mid,j==0?4.:1.55);
       bone(m,b,mid,q,j==2?1.1:1.65);
     }
     // Flexion creases follow the axis of each joint, not the screen axes.
     for(int j=0;j<3;j++){
        auto a=f.p[j],b=f.p[j+1];
        Vec vec0=sub(b,a);double s0=hypot(vec0.x,vec0.y);
        P t={vec0.x/s0,vec0.y/s0};
        if(j>0){Vec v=sub(a,f.p[j-1]);double z0=hypot(v.x,v.y);t=t+P{v.x/z0,v.y/z0}*.63;t=t*(1/hypot(t.x,t.y));}
        double r=f.r[j];
        rect(a.x-r*1.45,a.y-r*1.45,a.x+r*1.45,a.y+r*1.45,[&](Point&p,double x,double y){
           if(p.z<a.z||p.z>a.z+1.58*r)return;
           double u=(x-a.x)*t.x+(y-a.y)*t.y;
           double w=(-(x-a.x)*t.y+(y-a.y)*t.x)/r;
           double along=u+1.65*w*w-.82*w+(j==0?-5.:.3);
           double g=(G(along/1.03)+.42*G((along+2.75)/.74))*G(w/.71);
           p.groove+=g*(j==0?.88:.96)*(h.far?.63:1.);
           p.z-=g*.42;
        });
     }
     if(h.far){
       Vec p=f.p[3],a=f.p[2];double r=f.r[3];
       Vec v=sub(p,a);double vl=hypot(v.x,v.y);
       rect(p.x-r*2,p.y-r*2,p.x+r*2,p.y+r*2,[&](Point&f,double x,double y){
         double along=((x-p.x)*v.x+(y-p.y)*v.y)/vl;
         double width=((x-p.x)*v.y-(y-p.y)*v.x)/vl;
         double l=pow((along+2.)/(r*.91),4)+pow(width/(r*.66),4);
         if(f.z>=p.z)f.nail=s(1.13,.74,l);
       });
     }
   }
 }
 double height(int j,int i,double q)const{
    return max(q-9.,double(z[j][i].z));
 }
 double noise(double x,double y)const{
   int u=floor(x),v=floor(y);double a=s(0,1,x-u),b=s(0,1,y-v);
   auto r=[](int a,int b){return R(unsigned(a*1087+b*41));};
   return lerp(lerp(r(u,v),r(u+1,v),a),lerp(r(u,v+1),r(u+1,v+1),a),b)-.5;
 }
 void light(){
   P globe=rot(P{135,292}-P{300,410},-(h.roll-cam.swing));
   double move=s(17.04,17.59,t);
   Vec key={globe.x-12,-globe.y,14+186*move};
   Vec sky=Vec{.79,.42,.45}.norm(),view={0,0,1};
   #pragma omp parallel for num_threads(6) schedule(static)
   for(int y=2;y<N-2;y++)for(int x=2;x<N-2;x++){
     auto q=z[y][x];double a=q.z;
     if(a< -120){image[y][x]={};continue;}
     double u=double(x)/SS-X0,v=double(y)/SS-Y0;
     double dx=height(y,x-2,a)-height(y,x+2,a),dy=height(y-2,x,a)-height(y+2,x,a);
     Vec normal=Vec{dx,dy,4./SS}.norm();
     Vec light=h.far?Vec{.7,.25,.40}.norm():sub(key,{u,v,a}).norm();
     double n=dot3(normal,light);
     double lambert=s(-.35,1.07,n), back=s(-.12,1.,dot3(normal,sky));
     double edge=pow(1.-normal.z,2.1);
     double spec=pow(max(0.,dot3((view+light).norm(),normal)),21.);
     double contact=0;
     for(int i:{6,17}){
       auto fall=[&](int xx,int yy){
          if(min(xx,yy)<0||max(xx,yy)>=N)return 0.;
          return s(.12,1.21,(z[yy][xx].z-a)*SS/i);
       };
       contact+=fall(x-i,y)+fall(x+i,y)+fall(x,y-i)+fall(x,y+i);
     }
     double ao=1.-min(.42,contact*.097);
     // Palm creases in the wrist's anatomical frame.
     Vec p=Vec{u,v,a}.ry(-h.yaw).rx(-h.pitch);
     double X=p.x,Y=p.y;
     double crease=q.groove;
     double cc=0.;
     if(!h.far){
       cc+=G((Y-65+.004*sq(X+11)+.056*X)/1.3)*G((X+15)/28.);
       cc+=G((Y-54-.22*X+.002*X*X)/1.13)*G((X-3)/38.);
       cc+=G((X-1.8-.008*sq(Y-12))/1.35)*G((Y-33.)/27.);
       cc+=G((Y-15.+.004*X*X)/1.22)*G((X-1)/30.);
     }
     double detail=7.3*noise(X*1.21,Y*1.21)+6.1*noise(.36*X,.42*Y)+7.9*noise(X*.11,Y*.13);
     double warm=s(34,141,v);
     Col col;
     if(!h.far){
        double heat=.86+.10*beat(16.62,.26)+.046*beat(17.2,.21)-.40*move;
        col=Col{58,19,22}+Col{65,40,34}*normal.z+Col{11,6,8}*warm;
        col=col+Col{142,44,27}*(lambert*heat)+Col{109,29,22}*edge+
            Col{55,51,61}*(back*.61)+Col{84,63,61}*spec;
        col=col+Col{39,12,5}*G((v-141)/64.)*heat;
        col=col+Col{91,30,20}*(pow(sat(.91*normal.y-.29*normal.x+.25*normal.z),4.) * heat);
        col=col*(.90+.11*G((X-31.)/21.)+.065*G((X+27)/19.)-.14*G((X-3.)/19.)*G((Y-45.)/19.));
     }else{
        col=Col{37,17,22}+Col{30,17,23}*normal.z+Col{51,13,8}*lambert+
          Col{9,30,61}*s(.05,1.,dot3(normal,Vec{-.83,.41,.34}.norm()))+
          Col{10,6,4}*warm+Col{38,29,33}*spec+Col{29,28,32}*q.nail;
     }
     col=col*(ao*(1.-.17*crease-.102*cc)*(.65+.35*s(-4,23,Y)))+Col{1,.89,.71}*detail;
     if(!h.far){
       double lightedge=pow(sat(normal.y*.91-normal.x*.35+.09*normal.z),2.);
       col=col+Col{47,23,17}*lightedge*(1.-move*.66);
       col=col+Col{24,16,21}*G((X-28.)/15.)*G((Y-34.)/19.);
     }
     double rim=s(.29,.07,normal.z);
     col=mix(col,h.far?Col{46,26,46}:Col{113,23,34},rim*.5);
     image[y][x]=Matted{col,1}.pixel();
   }
 }
 // Project the circular mouth of the suit in the forearm's coordinates.
 // Its visible half sweeps back into the sleeve. The opening rotates with
 // the forearm, independently of the wrist and finger motion.
 Matted nearSleeve(P p,Matted skin,Matted original)const{
    P q=rot(p,-cam.swing);
    auto seam=Opening::project(q);
    double u=seam.u, v=seam.v, n=seam.n;
    // Trim the last triangular fold of the old rim to the new silhouette.
    if(n>.94 && u<36.)original=original*(1.-s(-8.,-1.,u)*s(36.,17.,u)*s(.991,1.022,n));
    if(u < -35 || u >= 42 || abs(n)>1.12)return skin.over(original);
    const double bend=seam.depth;
    double z=u-bend;
    double cover=s(-.9,1.0,z);
    double side=s(1.02,.982,abs(n));
    double wall=u+bend;
    double farWall=s(-1.1,.85,wall)*side;
    double lap=s(1.05,.89,abs(n))*s(-12,1,z);
    skin.col=skin.col*(1.-.42*lap-.09*G((z+4.)/7.));
    double rough=noise(v*.38,u*.41)*14.+noise(v*.15,u*.18)*15.;
    double upper=G((n+.64)/.52);
    double bounce=G((n-.74)/.28);
    double recess=.42+.58*s(.64,1.,abs(n));
    double edgeLight=G((wall-2.9)/2.8);
    Col inside=(Col{24,11,21}+Col{46,20,24}*upper+Col{59,12,8}*bounce
                +Col{.55,.55,.66}*rough)*recess
              +Col{61,16,12}*(edgeLight*(.45+.75*bounce));
    Matted lining=Matted{inside*farWall,farWall}.over(original);
    auto palm=skin.over(lining);
    // Borrow the painted armour along a generator of the same sleeve.
    // The roll-off of the textile continues across the thick turned hem.
    double along=max(0.,z);
    P tv=P{300,410}+rot({29.+along*.57,3.+v*.80},.33);
    auto tex=arm[3].at(tv);
    Col neutral=Col{45,19,30}+Col{64,60,73}*upper+Col{65,7,3}*bounce;
    Col cloth=tex.alpha>.6?mix(neutral,tex.col*(1./tex.alpha),.68):neutral;
    double wear=.65+.25*noise(v*.22,z*.08)+.15*noise(v*.36,z*.41);
    double lip=G((z-3.2)/2.56);
    double ground=s(.6,11.,z);
    Col folded=cloth*(.43+.31*ground+.13*upper)+Col{12,2,3}
       + Col{1.,.72,.68}*rough
       + (Col{83,62,57}*upper+Col{94,9,6}*bounce+Col{43,15,13})*(lip*wear);
    folded=folded*(1.-.4*G(z/1.28)-.27*G((z-6.8)/1.75));
    double keep=s(9.,27.,z)*s(1.075,.91,abs(n));
    auto base=original.over(Matted{cloth*farWall,farWall});
    double alpha=side*cover;
    auto edge=Matted{folded*alpha,alpha}.over(palm);
    double blend=s(42.,29.,u);
    return (edge*(1.-keep)+base*keep)*blend+skin.over(original)*(1.-blend);
 }
 Matted cuff(P p,Matted a,Matted sleeve)const{
    if(!h.far)return nearSleeve(p,a,sleeve);
    // The trailing hand keeps the V14 sleeve and its original lighting.
    P D={-.486,-.874};
    double l=(p.x*D.x+p.y*D.y)/h.k;
    if(l < -72.)return a.over(sleeve);
    double v=(-p.x*D.y+p.y*D.x)/h.k+5.;
    double n=v/49.;
    if(l>27.)return sleeve;
    if(abs(n)>1.24)return a.over(sleeve);
    // The forward half of a foreshortened ellipse hides the rear of the wrist.
    double curve=sqrt(sat(1.-sq(n)));
    double rim=l+7.*curve;
    double outside=s(1.025,.975,abs(n));
    double cover=outside*s(-1.0,1.,rim);
    double plate=G((n+.55)/.34)+.31*G((n-.71)/.11);
    double spec=G((n+.62)/.12)+.47*G((n-.74)/.12);
    double line0=G((rim-2.1)/.82)+.86*G((rim-8.)/1.32)+.68*G((rim-16.)/1.2);
    double seam=G((rim-12.)/1.15)+.20*G((rim-12.)/3.);
    double d=noise(v*.38,rim*.49)*11.+noise(v*.28,rim*.16)*15.;
    Col metal=Col{26,12,23}+Col{34,38,52}*plate+Col{30,23,27}*spec*G((rim-5.)/6.);
    metal=metal+Col{121,107,110}*line0*(.21+.63*spec+.32*plate);
    metal=metal+Col{151,6,7}*seam*(.62+.35*plate);
    metal=metal+Col{1.,.77,.90}*d;
    metal=metal*.76+Col{12,26,50}*spec;
    // Interior. The gloved end lies behind the heel, not behind empty space.
    double lining=s(-1.,.6,l+17*curve)*outside;
    auto under=Matted{Col{35,13,20}*lining,lining}.over(sleeve);
    a.col=a.col*(1.-.56*s(-17.,3.,rim)*s(1.23,.94,abs(n)));
    auto front=a.over(under);
    Matted m=Matted{metal*cover,cover}.over(front);
    double keep=s(16,26,rim)*s(1.19,1.0,abs(n));
    // Crossfade over an opaque liner even where the old matte is feathered.
    auto interior=Matted{Col{31,15,27}*lining,lining};
    return m*(1-keep)+sleeve.over(interior)*keep;
 }
 void build(Hand hand){
   h=hand;
   for(auto &row:z)for(auto &p:row)p={};
   skin();light();
 }
 Matted get(P p)const{
   double u=p.x,v=p.y;
   int i=int(u),j=int(v);
   if(i<1||j<1||i>=N-2||j>=N-2)return {};
   double dx=u-i,dy=v-j;
   return (read(image[j][i])*(1-dx)+read(image[j][i+1])*dx)*(1-dy)+
          (read(image[j+1][i])*(1-dx)+read(image[j+1][i+1])*dx)*dy;
 }
 void paint(){
   P c=cam.map(h.wrist);double r=cam.scale*h.k,angle=cam.roll+h.roll;
   double co=cos(angle)*SS/r,si=sin(angle)*SS/r;
   int rad=int(231*r);
   double off=.38*SS/r;
   #pragma omp parallel for num_threads(5)
   for(int j=max(0,int(c.y)-rad);j<min(H,int(c.y)+rad+1);j++)
    for(int i=max(0,int(c.x)-rad);i<min(W,int(c.x)+rad+1);i++){
      double u=i-c.x,v=j-c.y;
      P p={X0*SS+u*co+v*si,Y0*SS+u*si-v*co};
      if((min(p.x,p.y)<2||max(p.x,p.y)>N-3)&&(h.far||u*u+v*v>sq(70*r)))continue;
      auto a=(get(p+P{off,off})+get(p+P{-off,off})+get(p+P{-off,-off})+get(p+P{off,-off}))*.25;
      if(a.alpha<.001&& (u*u+v*v)>sq(74*r))continue;
      auto &pix=hero[j][i];pix=cuff(rot({u/cam.scale,v/cam.scale},-cam.roll),a,read(pix)).pixel();
    }
 }
};
void paint(){static Map m;solve();for(auto &h:hands){m.build(h);m.paint();}}
}
