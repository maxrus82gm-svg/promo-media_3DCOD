// Compare the full uncompressed actor image in the original camera.
// Compile the same file against each source folder. Changes have to
// stay on the guard hand or inside the right shoulder-to-wrist corridor.
#include <world.hpp>
#include <character.hpp>
static Frame previous;
static double distanceTo(P p,P a,P b){
 P d=b-a,q=p-a;
 double k=sat((q.x*d.x+q.y*d.y)/(d.x*d.x+d.y*d.y));
 P z=q-d*k;
 return hypot(z.x,z.y);
}
int main(int argc,char**argv){
 load();
 int changedFrames=0,protectedChanges=0,pommel=0,maxOut=0,count=0;
 for(frame=291;frame<339;frame++){
   pose();performActor();
   if(argc==1){
     if(fwrite(&hero,1,sizeof hero,stdout)!=sizeof hero)return 21;
     continue;
   }
   if(fread(&previous,1,sizeof previous,stdin)!=sizeof previous)return 22;
   Grasp::solve();
   auto& a=Grasp::arms[0];
   P shoulder=Grasp::flat(a.shoulder),elbow=Grasp::flat(a.bent);
   P wrist=Grasp::flat(a.held),centre=Grasp::flat(a.gripped);
   int changed=0;
   for(int y=0;y<H;y++)for(int x=0;x<W;x++){
     auto b=previous[y][x],c=hero[y][x];
     if(b.r==c.r&&b.g==c.g&&b.b==c.b&&b.a==c.a)continue;
     changed++;
     P p=cam.eye+rot((P{double(x),double(y)}-cam.focus)*(1./cam.scale),-cam.roll);
     P g=Grasp::gripUV(p)-Grasp::axis;
     double v=.8*g.x-.6*g.y,u=.6*g.x+.8*g.y;
     if(u>=118.&&u<=208.&&abs(v)<=41.)++pommel;
     double d=min({distanceTo(p,shoulder,elbow),distanceTo(p,elbow,wrist),distanceTo(p,wrist,centre)});
     maxOut=max(maxOut,int(ceil(d)));
     if(d>67.){
       if(protectedChanges<5)fprintf(stderr,"%d (%d %d) source %.2f %.2f distance %.2f\n",frame,x,y,p.x,p.y,d);
       ++protectedChanges;
     }
   }
   count+=changed;changedFrames+=changed>0;
 }
 if(argc==1)return 0;
 printf("Actor pre-encode: %d/48 frames changed, %d pixels. Outside right arm: %d. Inside pommel grip: %d. Max source distance %d.\n",changedFrames,count,protectedChanges,pommel,maxOut);
 return (fgetc(stdin)==EOF&&changedFrames==48&&!protectedChanges&&!pommel)?0:23;
}
