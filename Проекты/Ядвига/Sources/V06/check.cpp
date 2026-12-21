#include "world.hpp"
#include "character.hpp"
// Measure actual projected landmarks, test the inverse lookup and render an
// identical crop twice with the hand at its two extremes. The only difference
// between passes is the limb control. There is no camera or lighting change.
double dist(P a,P b){return hypot(a.x-b.x,a.y-b.y);}
int main(){
 load();
 int count=0;double rigid=0,width=0,eyes=0,maxError=0,tipError=0;
 double minYaw[4]={10,10,10,10},maxYaw[4]={-10,-10,-10,-10};
 for(frame=0;frame<624;frame++){
   pose();int n=cam.id;if(n<0)continue;
   count++;
   auto h=faces[n];head.setup(n);
   minYaw[n]=min(minYaw[n],cam.yaw);maxYaw[n]=max(maxYaw[n],cam.yaw);
   P u=joints[n].skull-P{134,0},v=u+P{268,0};
   for(auto pair:{make_pair(u,v),make_pair(h.le,h.re),make_pair(h.lips,joints[n].nose)}){
     auto a=pair.first,b=pair.second;double z=elevation(n,a),z2=elevation(n,b);
     V pa=head.project(a,z),pb=head.project(b,z2);
     double initial=hypot(dist(a,b),z-z2);
     double projected=sqrt(sq(pa.x-pb.x)+sq(pa.y-pb.y)+sq(pa.z-pb.z));
     rigid=max(rigid,abs(initial-projected));
   }
   width=max(width,abs(dist(head.apply(u),head.apply(v))/dist(u,v)-1));
   eyes=max(eyes,abs(dist(head.apply(h.le),head.apply(h.re))/dist(h.le,h.re)-1));
   if(n==0)tipError=max(tipError,dist(limbUV(forwardLimb(tip,0,cam.swing),0,cam.swing),tip));
   if(frame%9==0){
     headMesh(n);
     for(P p:{h.le,h.re,h.lips,joints[n].nose,u,v}){
       maxError=max(maxError,dist(p,headUV(head.apply(p))));
     }
   }
 }
 printf("%d actor frames. Max camera-independent change at temples %.3f%%, interocular %.3f%%. UV error %.3f, tip error %.3f px.\n",count,100*width,100*eyes,maxError,tipError);
 printf("Maximum change of 3D distances in the relief %.3g px.\n",rigid);
 // Foreshortening of off-axis points is physical. The metric of the
 // 3D surface itself must be invariant on every frame and every pose.
 if(rigid>1e-8||maxError>.16||tipError>.1)return 1;
 for(int n=0;n<4;n++)if(maxYaw[n]-minYaw[n]<.15)return 2;
 // Compare real rendered pixels at the gesture, at source resolution.
 frame=200;pose();cam.eye=cam.focus={0,0};cam.scale=1;cam.roll=0;cam.swing=0;
 hero.clear();character();master=hero;cam.swing=1;hero.clear();character();
 int changed=0,seen=0,gesture=0,covered=0;
 for(int y=0;y<1000;y++)for(int x=0;x<1000;x++){
   Pix p=master[y][x],q=hero[y][x];bool different=memcmp(&p,&q,sizeof p)!=0;
   bool panel=x>229&&x<400&&y>467&&y<625;
   bool chest=x>=578&&x<=670&&y>=495&&y<=561;
   bool collar=x>604&&x<698&&y>418&&y<452;
   if(panel||chest||collar){
     // Exclude only demonstrably occluded pixels, including subpixel
     // coverage. Report them even when the quantised colours coincide.
     P v={double(x),double(y)};
     double x0=arm[0].at(limbUV(v,0,0)).alpha,x1=arm[0].at(limbUV(v,0,1)).alpha;
     if(x0>0||x1>0){covered++;continue;}
     if(p.a==255&&q.a==255)seen++;
     if(different)changed++;
   }
   if(x>=431&&x<=501&&y>488&&y<555&&different)gesture++;
 }
 printf("Fixed camera, full stroke. Identical opaque control samples %d, changed in three control regions %d. Changed near finger %d.\n",seen,changed,gesture);
 printf("Control pixels occluded by the wrist/finger: %d.\n",covered);
 if(seen<30000||changed||gesture<750)return 3;
 // Exercise the mouth and rotation separately from the wrist.
 cam.swing=0;cam.yaw=.14;cam.pitch=.022;cam.tilt=.06;vo.jaw=1;hero.clear();character();
 int fixed=0;
 for(int y=422;y<=457;y++)for(int x=609;x<=689;x++){
   if(memcmp(&master[y][x],&hero[y][x],sizeof(Pix)))return 4;
   ++fixed;
 }
 printf("Independent collar samples under head motion and open jaw %d.\n",fixed);
 for(double at:{3.40,4.29,8.86,9.24}){
   frame=lround(at*24);pose();
   double deviation=dist(placeProp(tip),cam.map(tip));
   printf("Contact frame %d, tip distance to panel anchor %.3f px\n",frame,deviation);
   if(deviation>2.0)return 5;
 }
}
