#pragma once
// Longitudinal sections of the neck. Columns store x, jaw height and
// neckline height in the source. Upper attachment follows the head surface.
// The lower ring is pinned, with a smooth tangent at the collar.
struct NeckKey {double x,jaw,collar;};
constexpr NeckKey profiles[4][8]={
 {{598,413,416},{610,407,411},{625,397,405},{640,385,401},{655,370,395},{671,349,389},{684,332,386},{700,311,380}},
 {{559,478,508},{576,481,489},{596,474,483},{614,461,476},{631,446,471},{646,429,465},{659,407,461},{677,369,452}},
 {{584,516,521},{613,514,524},{624,502,516},{640,485,507},{655,466,499},{668,447,490},{679,425,479},{700,387,462}},
 {{550,383,401},{569,403,416},{591,420,431},{611,427,437},{627,423,430},{644,411,422},{659,398,415},{673,386,399}}
};
NeckKey section(int n,double x){
 auto v=profiles[n];int i=0;while(i<6&&v[i+1].x<x)i++;
 auto a=v[i],b=v[i+1];double f=(x-a.x)/(b.x-a.x);
 return {x,lerp(a.jaw,b.jaw,f),lerp(a.collar,b.collar,f)};
}
P neckPoint(int n,double x,double u){
 auto r=section(n,x);
 // Ruled cap under the chin. u=0 at the collar, u=1 on the mandible.
 P top={x,r.jaw},socket={x,r.collar};
 return lerp(socket,top,u)+(head.apply(top)-top)*s(0.,.94,u)
            +P{1.,-.18}*(head.shift.x*.18*16.*sq(u*(1.-u)));
}
struct Throat{
 double chin[1024],base[1024],travel[1024],bend[1024];
 void setup(int n){
   for(int x=519;x<723;x++){
     auto r=section(n,x);base[x]=r.collar;
     P top=neckPoint(n,x,1);
     travel[x]=top.x-x;bend[x]=top.y-r.jaw;
   }
   // Invert the moving rim once, not per output sample.
   for(int x=532;x<712;x++){
     double u=x;
     for(int i=0;i<3;i++)u=x-interp(travel,u);
     chin[x]=section(n,u).jaw+interp(bend,u);
   }
 }
 double interp(const double* row,double x)const{
   int i=int(x);return lerp(row[i],row[i+1],x-i);
 }
} throat;
Matted neckSurface(P p,int n,Matted suit){
 if(p.x<537||p.x>=709||p.y<316||p.y>525)return suit;
 double hem=throat.interp(throat.base,p.x)-p.y;
 if(hem<=0)return suit;
 double d=p.y-throat.interp(throat.chin,p.x);
 double h=sat(hem/max(2.,hem+d));
 double u=s(0.,.94,h);
 double arc=head.shift.x*.18*16.*sq(h*(1.-h));
 double x=p.x-throat.interp(throat.travel,p.x)*u-arc;
 auto a=profiles[n];
 double left=x-a[0].x,right=a[7].x-x;
 if(left< -12||right< -3)return suit;
 // Clear the old occluded throat outside the new silhouette.
 if(n==0&&p.x<607&&p.y>376)suit=suit*s(-1.,1.4,left);
 // The return under the ear stays solid even when the head turns away
 // from the original silhouette. Shade into the nape only where the
 // backing is already opaque, then anti-alias the outermost edge.
 double edge=s(-.85,1.0,left)*s(-.75,.85,right)*s(0,1.25,hem);
 double w=edge*lerp(1.,s(1.,22.,right),s(.99,1.,suit.alpha));
 if(w<.001)return suit;
 double v=p.y-throat.interp(throat.bend,p.x)*u;
 double nx=(x-a[0].x)/(a[7].x-a[0].x);
 // The sternomastoid runs obliquely to the mastoid behind the ear.
 // Light follows its tangent. No texture from a lower section crosses the hem.
 double twist=clamp(6.*cam.yaw+3.*cam.tilt,-1.,1.);
 double scm=nx-.54-.0058*hem-.105*twist*(1.-u);
 double under=lerp(.53,1.,s(-3.,16.,d));
 double muscle=.39+.26*s(.17,.85,nx)+(.40+.11*twist)*G(scm/.143)
            -.155*G((scm+.17)/.10)+.10*G((scm+.32)/.09);
 muscle+=.042*G((d-7.)/4.)*G((nx-.56)/.25);
 double pulse=vo.jaw*G((hem-7.)/5.)*G((nx-.46)/.27);
 double ao=(.76+.24*s(0,6,hem))*under*(1.-.29*s(.69,.94,nx));
 // Tiny real texture sampled from the cheek. Only luminance detail, moved
 // by the upper joint. No copied collar, inverted hair or mirrored seam.
 P p0=joints[n].nose+P{32+10*sin(x*.119),-3+6*sin(v*.137)};
 double grain=sample(n,p0.x,p0.y).g-sample(n,p0.x+1.2,p0.y+.85).g;
 Col c=(Col{46,15,23}+Col{75,51,43}*(muscle+.04*pulse+.008*clamp(grain,-7.,7.)))*ao;
 c=c*(n==0?.96:n==1?.99:.81);
 c=c+Col{14.,3.,1.}*(G((scm+.2)/.19)*s(0,13,hem)*under);
 return Matted{c,1}*w+suit*(1-w);
}
