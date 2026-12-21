#include "world.hpp"
#include "character.hpp"
// Points on the top edge of the jacket in each reference. Compare in the
// reference system, i.e. after taking camera motion out of the equation.
int main(){
 load();
 const P seam[4][6]={
  {{604,408},{615,405},{624,401},{648,391},{664,390},{682,382}},
  {{584,483},{601,478},{614,474},{638,467},{672,456},{706,463}},
  {{604,513},{616,506},{627,503},{644,501},{681,494},{707,483}},
  {{540,416},{559,425},{579,443},{607,447},{616,448},{646,455}}
 };
 int count=0,moving=0;
 double worst=0;
 for(frame=0;frame<624;frame++){
   pose();int n=cam.id;if(n<0)continue;
   for(P p:seam[n]){
    if(!fixedSuit(n,p))return 1;
    P eyeMouth=skull(n,p);
    double d=hypot(eyeMouth.x-p.x,eyeMouth.y-p.y);
    worst=max(worst,d);count++;
   }
   auto q=skull(n,cam.eye);
   moving+=hypot(q.x-cam.eye.x,q.y-cam.eye.y)>.25;
 }
 printf("Fixed jacket samples %d, largest displacement %.8f px. Moving head in %d frames.\n",count,worst,moving);
 return worst>.0001||moving<295;
}
