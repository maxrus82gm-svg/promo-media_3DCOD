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
 return lerp(socket,top,u)+(head.apply(top)-top)*s(0.,.94,u);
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
 double u=s(0,.94,hem/max(3.,hem+d));
 double x=p.x-throat.interp(throat.travel,p.x)*u;
 auto a=profiles[n];
 double left=x-a[0].x,right=a[7].x-x;
 if(left< -12||right< -3)return suit;
 // Clear the old occluded throat outside the new silhouette.
 if(n==0&&p.x<607&&p.y>376)suit=suit*s(-1.,1.4,left);
 double w=s(-.6,1.4,left)*s(1.,22.,right)*s(0,1.25,hem);
 if(w<.001)return suit;
 double v=p.y-throat.interp(throat.bend,p.x)*u;
 double nx=(x-a[0].x)/(a[7].x-a[0].x);
 double scm=nx-.61-.0052*hem;
 double under=lerp(.53,1.,s(-3.,16.,d));
 double muscle=.34+.28*s(.17,.85,nx)+.36*G(scm/.15)-.15*G((scm+.17)/.08);
 double pulse=vo.jaw*G((hem-7.)/5.)*G((nx-.46)/.27);
 double ao=(.76+.24*s(0,6,hem))*under*(1.-.29*s(.69,.94,nx));
 // Tiny real texture sampled from the cheek. Only luminance detail, moved
 // by the upper joint. No copied collar, inverted hair or mirrored seam.
 P p0=joints[n].nose+P{32+10*sin(x*.119),-3+6*sin(v*.137)};
 double grain=sample(n,p0.x,p0.y).g-sample(n,p0.x+1.2,p0.y+.85).g;
 Col c=(Col{46,15,23}+Col{75,51,43}*(muscle+.04*pulse+.008*clamp(grain,-7.,7.)))*ao;
 c=c*(n==0?.89:n==1?.98:.76);
 return Matted{c,1}*w+suit*(1-w);
}
