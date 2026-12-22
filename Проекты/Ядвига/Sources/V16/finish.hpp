#pragma once
// Texture preparation for the rig. Work in reference coordinates, before
// any movement. Both expression samples and the static face use the same skin.
void prepareSkin(){
 static Texel copy[L][L];
 for(int n=0;n<4;n++){
  auto h=faces[n];memcpy(copy,skin[n],sizeof copy);
  for(int y=int(h.lips.y)-225;y<=h.lips.y+54;y++)
   for(int x=int(h.lips.x)-153;x<=h.lips.x+153;x++){
    auto c=copy[y][x];double f=s(12,34,c.r-c.g)*s(56,95,c.g)*s(207,169,c.g);
    if(f<.01)continue;
    P d=rot(P{double(x),double(y)}-joints[n].nose,-h.eyeangle);
    f*=s(1,.47,sq(d.x/144)+sq((d.y+31)/163));
    if(f<.01)continue;
    double norm=0;Col sum;
    for(int i=-4;i<=4;i++)for(int j=-4;j<=4;j++){
     auto p=copy[y+j][x+i];
     double w=exp(-.12*(i*i+j*j)-.00073*(sq(p.r-c.r)+sq(p.g-c.g)+sq(p.b-c.b)));
     sum=sum+Col{double(p.r),double(p.g),double(p.b)}*w;norm+=w;
    }
    auto adj=mix({double(c.r),double(c.g),double(c.b)},sum*(1./norm)+Col{3,2,1},.76*f);
    skin[n][y][x]={(byte8)lim(adj.r),(byte8)lim(adj.g),(byte8)lim(adj.b)};
   }
 }
}
double fringeTrim(int n,double x,double y){
 // Cut off block artifacts in the actual silhouette, not just the red pixels.
 const P limit[4][7]={
   {{645,29},{700,55},{726,94},{755,116},{774,159},{792,194},{827,226}},
   {{646,47},{696,79},{725,127},{743,174},{759,206},{780,226},{827,260}},
   {{623,61},{679,84},{704,118},{733,158},{766,193},{795,245},{830,315}},
   {{640,42},{700,65},{739,90},{772,115},{792,157},{819,180},{880,220}}};
 auto k=limit[n];int i=0;while(i<5&&y>k[i+1].y)++i;
 double edge=lerp(k[i].x,k[i+1].x,sat((y-k[i].y)/(k[i+1].y-k[i].y)));
 return 1.-s(edge-16.,edge+3.,x)*s(k[6].y+38,k[6].y,y);
}
void trimHead(int n){
 static int sum[1025][1025];
 auto &pic=skalp[n].b;
 // Opacity footprint at two scales. Wisps dominated by the paper colour
 // give way to the animated tapered fibres on the outside of the bob.
 for(int j=0;j<L;j++){
   int acc=0;for(int i=0;i<L;i++){
     acc+=pic[j][i].a;
     sum[j+1][i+1]=sum[j][i+1]+acc;
   }
 }
 auto support=[](int x,int y,int r){
   int a=max(x-r,0),b=min(x+r+1,L),c=max(y-r,0),d=min(y+r+1,L);
   return (sum[d][b]-sum[d][a]-sum[c][b]+sum[c][a])/(255.*(b-a)*(d-c));
 };
 for(int j=0;j<575;j++)for(int i=198;i<1020;i++){
   int roof[]={357,394,402,334};
   if(j<roof[n]&&i>(n==0?402:n==1?316:n==2?243:321))torso[n].b[j][i]={};
   if(i>profiles[n][0].x-1&&i<profiles[n][7].x+9&&j>330&&j<540) {
     auto z=section(n,i);
     if(j>=z.collar-.5&&j<=z.collar+8&&j>z.jaw+1)torso[n].b[j][i]=sourceMatte(n,i,j,false).pixel();
   }
   // An isolated line originally on the source shoulder may become
   // visible below the chin during a turn.
   if(n==0&&i>=564&&i<=594&&j>408&&j<=431){
     double edge=426.+.173*(i-570);
     auto &mat=torso[n].b[j][i];mat=(read(mat)*s(edge-2,edge+.7,j)).pixel();
   }
   auto &src=pic[j][i];if(n==0&&i>=652&&i<=680&&j<370&&j>=314&&j<=section(n,i).jaw+2.)src=sourceMatte(n,i,j,true).pixel();
   if(!src.a)continue;
   double den=support(i,j,11),density=support(i,j,4);
   auto h=faces[n];double band=max(s(h.left+124,h.left+66,i),s(h.right-118,h.right-60,i));
   double hair=max(s(h.lips.y-120,h.lips.y-192,j),band);
   double clean=s(.23,.82,den)*s(.16,.75,density);
   double w=fringeTrim(n,i,j)*lerp(1.,clean,hair);
   if(n==0&&i>442&&i<557&&j>362)w*=lerp(1.,s(.20,.82,den),s(568.,521.,i)*s(370.,400.,j));
   if(n==2&&i>809&&j<238)w=0;
   if(n==0&&i>805&&j<200)w=0;
   if(n==0&&i<393&&j<332)w*=s(366,393,i);
   // Remove the static part of the throat from the travelling plate, even
   // where the original crop contains a narrow strip of dark fabric.
   if(i>=profiles[n][0].x-2&&i<=profiles[n][7].x){
    auto line=section(n,i);
    double cut=s(line.jaw+1.3,line.jaw-1.,j);
    double mask=s(profiles[n][0].x-2,profiles[n][0].x+8,i)*s(profiles[n][7].x,profiles[n][7].x-23,i);
    w*=lerp(1.,cut,mask);
   }
   if(w*src.a<1.){src={};continue;}
   Col v=read(src).col*(255./src.a);
   if(hair>0){
     double hot=s(31.,95.,v.r-max(v.g,v.b));
     double outside=s(.95,.34,den);
     double l=.35*v.r+.44*v.g+.21*v.b;
     Col ash=mix({l*1.07,l*.94,l*.91},{83,65,62},.13);
     double stains=hot*s(h.lips.x+47,h.lips.x+137,i)*s(h.lips.y-118,h.lips.y-239,j);
     double frost=s(77.,183.,l)*outside;
     v=mix(v,ash,hair*max(outside*.60,stains*.99))*(1.-.42*frost);
     if(n==0&&i>660&&i<772&&j>45&&j<155){
       // Complete the parted lock under the red blocks on the control pose.
       double m=s(658,690,i)*s(30.,9.,abs(j-93-.20*(i-690)));
       m=max(m,s(698,725,i)*s(12.,3.,abs(j-100+.26*(i-730))));
       auto lock=sample(0,i-40,j+21.-.15*(i-702));
       v=mix(v,lock*.86,m*.87);
     }
   }
   double alpha=w*src.a/255.;
   src=Matted{v*alpha,alpha}.pixel();
 }
 // Connectivity prevents a single hard fleck from following a turn.
 static bool used[L][L];memset(used,0,sizeof used);
 deque<pair<int,int>> todo;todo.emplace_back(int(joints[n].skull.x),int(joints[n].skull.y));
 while(!todo.empty()){
   auto [i,j]=todo.front();todo.pop_front();
   if(i<0||i>=L||j<0||j>=L||used[j][i]||pic[j][i].a<8)continue;
   used[j][i]=true;
   todo.emplace_back(i+1,j);todo.emplace_back(i-1,j);todo.emplace_back(i,j+1);todo.emplace_back(i,j-1);
 }
 for(int j=0;j<580;j++)for(int i=0;i<L;i++)if(!used[j][i])pic[j][i]={};
}
#include "portrait.hpp"
#include "silhouette.hpp"
void groom(){
 prepareSkin();cheeks();preparePlates();
 for(int n=0;n<4;n++){trimHead(n);polishLocks(n);}
 cleanSuit();
}
