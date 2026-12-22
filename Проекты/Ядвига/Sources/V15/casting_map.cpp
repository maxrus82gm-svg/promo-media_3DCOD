// Combined plate of the V15 rig. Running with --check emits a bone audit.
#include "world.hpp"
#include "character.hpp"
#include "casting_rig.hpp"
#include "set.hpp"
#include "elements.hpp"
// The comparison follows only the near wrist. Reconstruct the previous
// negative arc directly from V14's sleeve-space coordinates.
static P oldArc(double n){
   P d{.946,.325},v{-d.y,d.x};
   return (d*(-16.*sqrt(sat(1.-n*n)))+v*(4.+50.5*n))*(1./(d.x*d.x+d.y*d.y));
}
struct Detail{
 int pass;
 double mag()const{return pass==0?5.55:2.80;}
 P anchor(int right)const{return P{right*960.+(pass==0?479.:570.),pass==0?602.:673.};}
 P sample(int x,int y,P wrist)const{return wrist+(P{double(x),double(y)}-anchor(x>=960))*(cam.scale/mag());}
 P edge(int right,double n)const{
    P a=right?Cast::Opening::point(n):oldArc(n);
    return anchor(right)+rot(a,cam.roll+cam.swing)*mag();
 }
 void guide()const{
    for(int side=0;side<2;++side){
      int col=side?0x67ffdd:0xffc887;
      P a=edge(side,-1.),b=edge(side,1.);
      for(int i=0;i<20;i++){
         P p=lerp(a,b,i/20.),q=lerp(a,b,(i+.49)/20.);
         line(p,q,4,0x101624,.68);line(p,q,1.9,0xfff3e9,.68);
      }
      for(int layer=0;layer<2;layer++){
        P p=a;
        for(int i=1;i<=90;i++){
           P q=edge(side,-cos(pi*i/90.));
           line(p,q,layer?3.2:6.5,layer?col:0x101624,layer?.90:.81);p=q;
        }
      }
      for(P p:{a,b,edge(side,0.)}){
        dot(p,9.,0x111827);dot(p,6.,col);dot(p,2.4,0x161a2b);
      }
    }
 }
};
// Read the two straight-alpha plates. No camera change in the assets.
// Only the diagnostic split screen follows the wrists.
static Frame prevAct,nextAct;
static Col over(Pix p,Col c){
  double a=p.a/255.;return Col{double(p.r),double(p.g),double(p.b)}*a+c*(1-a);
}
static Col sampleActor(const Frame& img,P p,Col bg0){
  int x=floor(p.x),y=floor(p.y);
  if(x<0||y<0||x>=W-1||y>=H-1)return bg0;
  double v=p.y-y,u=p.x-x;
  auto q=img.data[y],r=img.data[y+1];
  return mix(mix(over(q[x],bg0),over(q[x+1],bg0),u),mix(over(r[x],bg0),over(r[x+1],bg0),u),v);
}
int comparePlates(){
 FILE* old=fopen("v14.actor","rb"); FILE* fresh=fopen("v15.actor","rb");
 FILE* picture=fopen("v15.pic","rb"); if(!old||!fresh||!picture)return 24;
 for(int pass=0;pass<4;pass++){
   rewind(old);rewind(fresh);
   for(frame=387;frame<439;frame++){
     if(fread(&nextAct,1,sizeof nextAct,fresh)!=sizeof nextAct)return 25;
     if(pass<=1&&fread(&prevAct,1,sizeof prevAct,old)!=sizeof prevAct)return 26;
     if(pass==3&&fread(&master,1,sizeof master,picture)!=sizeof master)return 27;
     pose();Cast::solve();
     if(pass!=3){
       Detail layout{pass};P w=cam.map(Cast::hands[0].wrist);
       #pragma omp parallel for num_threads(6)
       for(int j=0;j<H;j++){
         for(int i=0;i<W;i++){
           double a=j/1080.;
           Col back=mix({18,24,41},{36,45,63},a);
           Col colour;
           if(pass==2)colour=over(nextAct[j][i],back);
           else{
             P p=layout.sample(i,j,w);
             colour=sampleActor(i<960?prevAct:nextAct,p,back);
           }
           master[j][i]=Matted{colour,1}.pixel();
         }
       }
       bind(master);
       if(pass<2){
          box(0,0,1920,83,0x0a1020);
          box(959,83,2,997,0x475879);
          if(pass==0)layout.guide();
       }
       done();
     }
     for(int k=0;k<(pass<2?2:1);k++)if(fwrite(&master,1,sizeof(master),stdout)!=sizeof(master))return 28;
   }
 }
 return 0;
}
int main(int argc,char**argv){
 load();continents();
 if(argc>1&&string(argv[1])=="--compare")return comparePlates();
 if(argc>1&&string(argv[1])=="--check"){
   double lengths[2][5][3]{},err=0,minGap=1e9,maxStep=0,right=0,bottom=0;
   P last[2][5];int count=0;double lo=1e6,hi=0;
   for(frame=387;frame<439;frame++)for(double phase:{-.105,0.,.105}){
    pose(phase);Cast::solve();
    auto middle=Cast::Opening::point(0.);
    auto chord=lerp(Cast::Opening::point(-1.),Cast::Opening::point(1.),.5);
    P depth=rot(middle-chord,cam.swing);
    auto& hand=Cast::hands[0];P axis=hand.elbow-hand.wrist;
    double into=(depth.x*axis.x+depth.y*axis.y)/hypot(axis.x,axis.y);
    lo=min(lo,into);hi=max(hi,into);
    if(Cast::Opening::project(middle).depth<=0||into<=0)return 2;
    for(int k=0;k<2;++k){
     auto &h=Cast::hands[k];
     for(int i=0;i<5;i++){
      auto &d=h.finger[i];
      P endPt=cam.map(h.place(d.p[3]));right=max(right,endPt.x+d.r[3]*cam.scale);bottom=max(bottom,endPt.y+d.r[3]*cam.scale);
      for(int j=0;j<3;j++){
        double l=Cast::len(Cast::sub(d.p[j+1],d.p[j]));
        if(!count)lengths[k][i][j]=l;
        err=max(err,abs(l-lengths[k][i][j]));
      }
      for(int j=0;j<i;j++){
        auto &a=h.finger[j];P t=Cast::xy(Cast::sub(d.p[3],a.p[3]));
        minGap=min(minGap,(hypot(t.x,t.y)-d.r[3]-a.r[3])*cam.scale);
      }
      if(phase==0){
        P tip=h.place(d.p[3]);P relative=tip-h.wrist;
        if(frame>387)maxStep=max(maxStep,hypot(relative.x-last[k][i].x,relative.y-last[k][i].y));
        last[k][i]=relative;
      }
     }
    }count++;
   }
   printf("Exposures incl. center %d, 30 phalanges/links. Max length difference %.12g. Min projected fingertip clearance %.2f px. Max local tip step %.2f.\n",count,err,minGap,maxStep);
   printf("Bend towards elbow (source units) %.6f to %.6f.\n",lo,hi);
   printf("Rightmost and lowest tip edges %.1f, %.1f\n",right,bottom);
   return !(count==156&&right<W&&bottom<H&&minGap>0&&err<1.e-6&&maxStep<12.);
 }
 fprintf(stderr,"Use --check or --compare.\n");
 return 1;
}
