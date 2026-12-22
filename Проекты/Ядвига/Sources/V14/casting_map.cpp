// Combined plate of the V14 rig. Running with --check emits a bone audit.
#include "world.hpp"
#include "character.hpp"
#include "casting_rig.hpp"
#include "set.hpp"
#include "elements.hpp"
void bones(bool print=false){
 for(const auto& h:Cast::hands){
   const int tones[]={0xffba51,0x44f8fa,0x8bff8e,0xfbe55a,0xf886e4};
   P w=cam.map(h.wrist);
   auto link=[](P a,P b,int c,double r){
     line(a,b,3*r+2,0x101120,.91);line(a,b,r*1.6,c);
     dot(a,2.7*r+1,0x14141a);dot(a,2.4*r,c);dot(a,1.1*r,0xf6ffff);
   };
   link(cam.map(h.shoulder),cam.map(h.elbow),White,2.);
   link(cam.map(h.elbow),w,White,2.);
   for(int d=0;d<5;d++){
     double r=h.far?1.17:1.88; P prior=w;
     if(print)fprintf(stderr,"%d %s %d ",frame,h.far?"L":"R",d);
     for(auto p:h.finger[d].p){
       P x=h.place(p);P b=cam.map(x);
       if(print)fprintf(stderr," (%.0f %.0f %.0f)",x.x,x.y,p.z);
       link(prior,b,tones[d],r);prior=b;
     }
     if(print)fprintf(stderr," => %.1f %.1f\n",prior.x,prior.y);
     dot(prior,3.6*r,0x111520);dot(prior,2.9*r,tones[d]);
   }
   dot(w,6,0x0e0a19);dot(w,4,White);
 }
}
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
 FILE* old=fopen("v13.actor","rb"); FILE* fresh=fopen("v14.actor","rb");
 FILE* picture=fopen("v14.pic","rb"); if(!old||!fresh||!picture)return 24;
 for(int pass=0;pass<4;pass++){
   rewind(old);rewind(fresh);
   for(frame=387;frame<439;frame++){
     if(fread(&nextAct,1,sizeof nextAct,fresh)!=sizeof nextAct)return 25;
     if(pass==1&&fread(&prevAct,1,sizeof prevAct,old)!=sizeof prevAct)return 26;
     if(pass==3&&fread(&master,1,sizeof master,picture)!=sizeof master)return 27;
     pose();Cast::solve();
     if(pass!=3){
       P w[2]={cam.map(Cast::hands[0].wrist),cam.map(Cast::hands[1].wrist)};
       #pragma omp parallel for num_threads(6)
       for(int j=0;j<H;j++){
         for(int i=0;i<W;i++){
           double a=j/1080.;
           Col back=mix({18,24,41},{36,45,63},a);
           Col colour;
           if(pass!=1)colour=over(nextAct[j][i],back);
           else{
             bool lower=j>=620;double mag=lower?3.26:1.86;
             double u=(i%960)-(lower?517:513),v=j-(lower?759:484);
             P p=w[lower]+P{u,v}*(cam.scale/mag);
             colour=sampleActor(i<960?prevAct:nextAct,p,back);
           }
           master[j][i]=Matted{colour,1}.pixel();
         }
       }
       bind(master);
       if(pass==0){box(0,0,W,H,0x060a15,.18);bones();}
       if(pass==1){
          box(0,0,1920,77,0x0a1020);
          box(959,77,2,1003,0x475879);
          box(0,618,1920,3,0x475879);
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
   P last[2][5];int count=0;
   for(frame=387;frame<439;frame++)for(double phase:{-.105,0.,.105}){
    pose(phase);Cast::solve();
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
   printf("Rightmost and lowest tip edges %.1f, %.1f\n",right,bottom);
   return !(count==156&&right<W&&bottom<H&&minGap>0&&err<1.e-6&&maxStep<12.);
 }
 for(frame=387;frame<439;frame++){
   if(argc>1&&atoi(argv[1])!=frame)continue;
   pose();hero.clear();fx.clear();fg.clear();bg.clear();
   bind(bg);environment();done();
   performActor();Cast::solve();

   for(int y=0;y<H;y++)for(int x=0;x<W;x++){
      Pix c=hero[y][x];Col f=read(c).col+read(bg[y][x]).col*(1-c.a/255.);
      bg[y][x]=Matted{f*.66,1.}.pixel();
   }
   bind(bg);if(t<17.34)arc(projectile(),sizeOrb(),3,Fire,.94);bones(argc>1);done();
   fwrite(&bg,1,sizeof bg,stdout);
 }
}
