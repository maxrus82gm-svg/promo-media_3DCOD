// Check the encoded V3 plate, not just the control curves. Read a losslessly
// cropped RGBA window from FFmpeg, beginning at scene frame 119.
#include "world.hpp"
#include "character.hpp"
constexpr int ex=930,ey=160,ew=770,eh=460;
byte8 crop[eh][ew][4];
int main(){
 FILE *f=fopen("controls.dat","r");
 if(!f)return 10;
 for(auto& v:keys)if(fscanf(f,"%lf %lf %lf %lf %lf %lf",&v.jaw,&v.width,&v.round,&v.tuck,&v.smile,&v.amp)!=6)return 11;
 fclose(f);
 int minAlpha=255,minVisible[2]={INT_MAX,INT_MAX},observed=0,shut[2]={};
 for(frame=119;frame<192;frame++){
   if(fread(&crop,1,sizeof(crop),stdin)!=sizeof(crop))return 12;
   pose();head.setup(1);int count[2]={},opacity[2]={255,255};
   for(int i=0;i<2;i++){
     P pupil=cam.map(head.apply(cubeCentre(i)))-P{ex,ey};
     double r=cam.scale*(i?18.:13.);
     if(pupil.x-r<1||pupil.y-r<1||pupil.x+r>=ew-1||pupil.y+r>=eh-1)return 13;
     // Red-dominant iris pixels within each projected eye. Lids and
     // reflected light on skin do not satisfy the saturation threshold.
     for(int y=pupil.y-r;y<=pupil.y+r;y++)for(int x=pupil.x-r;x<=pupil.x+r;x++){
       if(sq(x-pupil.x)+sq(y-pupil.y)>r*r)continue;
       const auto &p=crop[y][x];
       minAlpha=min(minAlpha,int(p[3]));opacity[i]=min(opacity[i],int(p[3]));
       if(p[0]>125&&p[0]-p[1]>109&&p[0]-p[2]>82&&p[1]<58)count[i]++;
     }
     if(frame==159)shut[i]=count[i];
     if(frame<158||frame>161)minVisible[i]=min(minVisible[i],count[i]);
   }
   if(count[0]==0&&count[1]==0)observed++;
   if(frame>=157&&frame<=162)printf("Frame %d, red pixels L %d, R %d, minimum alpha L %d, R %d\n",frame,count[0],count[1],opacity[0],opacity[1]);
 }
 printf("73 decoded frames. Minimum opacity %d/255. Open-eye minima %d and %d. Joint zero-iris frames %d.\n",minAlpha,minVisible[0],minVisible[1],observed);
 if(minAlpha<254||minVisible[0]<60||minVisible[1]<60||shut[0]>0||shut[1]>0||observed!=1)return 14;
 return 0;
}
