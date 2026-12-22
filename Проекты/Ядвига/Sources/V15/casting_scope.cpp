// Pixel-level scope of the casting fix, before video encoding.
#include "world.hpp"
#include "character.hpp"
static Frame oldPic,newPic,oldLayer,newLayer;
int main(){
 load();
 FILE* files[4]={fopen("v14.pic","rb"),fopen("v15.pic","rb"),fopen("v14.actor","rb"),fopen("v15.actor","rb")};
 Frame* dst[4]={&oldPic,&newPic,&oldLayer,&newLayer};
 int total=0,other=0,samples=0,weak=0,modified=0,mismatch=0;
 int xmin[]={999,999},ymin[]={999,999},xmax[]={-1,-1},ymax[]={-1,-1};
 for(frame=387;frame<439;frame++){
   for(int j=0;j<4;j++)if(!files[j]||fread(dst[j],1,sizeof(Frame),files[j])!=sizeof(Frame))return 2;
   pose();Cast::solve();
   int visible[2]={};
   for(int j=0;j<H;j++)for(int i=0;i<W;i++){
     bool actor=memcmp(&oldLayer[j][i],&newLayer[j][i],4)!=0;
     bool master=memcmp(&oldPic[j][i],&newPic[j][i],4)!=0;
     if(!(actor||master))continue;
     P p=cam.unmap({double(i),double(j)});int k=p.x>600.;
     P q=k?p:limbUV(p,3,cam.swing);
     if(k||q.x<96||q.x>365||q.y<182||q.y>485){
       if(other<3)fprintf(stderr,"unexpected change %d %.2f %.2f layer:%d full:%d\n",frame,q.x,q.y,actor,master);
       ++other;
     }
     if(master&&!actor)++mismatch;
     ++total;visible[k]+=actor;
     xmin[k]=min(xmin[k],int(floor(q.x)));xmax[k]=max(xmax[k],int(ceil(q.x)));
     ymin[k]=min(ymin[k],int(floor(q.y)));ymax[k]=max(ymax[k],int(ceil(q.y)));
   }
   if(visible[0]&&!visible[1])++modified;
   auto check=[](P arg){P p=cam.map(arg);int x=lround(p.x),y=lround(p.y);
     return (x>=0&&x<W&&y>=0&&y<H)?int(newLayer[y][x].a):0;};
   for(auto &h:Cast::hands){
     for(auto &f:h.finger){
       P last=h.wrist;
       for(auto &p:f.p){
         P next=h.place(p);
         for(int k=1;k<=12;k++){
           int a=check(lerp(last,next,k/12.));if(a<250)fprintf(stderr,"digit frame %d far %d (%f %f) to (%f %f) k %d alpha %d\n",frame,int(h.far),last.x,last.y,next.x,next.y,k,a);weak+=a<250;samples++;
         }
         last=next;
       }
     }
     if(!h.far){
       for(int j=-36;j<=36;j+=2){
         P a=Cast::Opening::point(j/40.);
         for(int i=-2;i<=8;i++){
           int alpha=check(h.wrist+rot(a+rot({double(i),0},Cast::Opening::angle),cam.swing));
           weak+=alpha<250;samples++;
         }
       }
     }
     for(int k=0;k<=26;k++){int a=check(lerp(h.wrist,h.elbow,k/40.));if(a<250)fprintf(stderr,"wrist frame %d far %d k %d alpha %d\n",frame,int(h.far),k,a);weak+=a<250;samples++;}
   }
 }
 printf("52 frames before compression. Near hand only changed %d frames. Changed pixels %d. Outside rectangles %d. Master-only changes %d.\n",modified,total,other,mismatch);
 printf("Protected paths, alpha below 250: %d of %d.\n",weak,samples);
 printf("Source coordinates: [%d,%d] x [%d,%d]\n",xmin[0],xmax[0],ymin[0],ymax[0]);
 return other||modified!=52||weak||mismatch;
}
