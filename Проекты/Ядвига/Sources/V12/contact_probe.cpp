// Read the actual exported actor alpha channel at the original resolution.
// Independent from the colouring, compositing and lighting of the master.
#include "world.hpp"
#include "character.hpp"
static byte8 opacity[H][W];
struct Region {
 int count=0,weak=0,minimum=255,first=-1,fx=-1,fy=-1;
 void add(P p){
   P q=cam.map(p);
   int x=lround(q.x),y=lround(q.y);
   if(x<2||x>=W-2||y<2||y>=H-2)return;
   ++count;
   int a=opacity[y][x];
   if(a<minimum){minimum=a;first=frame;fx=x;fy=y;}
   if(a<254)weak++;
 }
 bool report(const char* name){
   printf("%s: %d samples, min alpha %d/255, below 254: %d",name,count,minimum,weak);
   if(first>=0)printf(", lowest at frame %d (%d, %d)",first,fx,fy);
   puts(".");
   return count>0&&!weak;
 }
};
int main(){
 FILE *f=fopen("controls.dat","r");
 if(!f)return 10;
 for(auto& v:keys)if(fscanf(f,"%lf %lf %lf %lf %lf %lf",&v.jaw,&v.width,&v.round,&v.tuck,&v.smile,&v.amp)!=6)return 11;
 fclose(f);
 Region arms[2],neck;
 int sword=0,actor=0;
 for(frame=0;frame<624;frame++){
   if(fread(opacity,1,sizeof opacity,stdin)!=sizeof opacity)return 12;
   pose();
   int n=cam.id;
   if(n<0)continue;
   ++actor;
   head.setup(n);throat.setup(n);
   // Sample the interior of the neck strip, clear of its two contours.
   for(int i=2;i<=5;i++){
     auto a=profiles[n][i];
     for(double y=a.jaw+1.;y<=a.collar-2.;y+=1.)neck.add({a.x,y});
   }
   if(n!=2)continue;
   ++sword;
   Grasp::solve();
   for(int side=0;side<2;side++){
     const auto &a=Grasp::arms[side];
     for(int v=-12;v<=12;v+=2)for(int k=0;k<=100;k++){
       double len=.01*k*(a.handSpan+.70*a.foreSpan);
       arms[side].add(Grasp::flat(a.gripped)+a.along*len+a.across*v);
     }
   }
 }
 if(fgetc(stdin)!=EOF)return 13;
 printf("Decoded 624 frames, actor %d, sword %d. In-frame samples only.\n",actor,sword);
 bool a=arms[0].report("Guard hand"),b=arms[1].report("Pommel hand"),c=neck.report("Neck");
 return a&&b&&c&&sword==48&&actor==412?0:15;
}
