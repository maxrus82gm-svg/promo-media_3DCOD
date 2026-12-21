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
 double baseError=0,mandible=0,rootSlip=0;
 double maxJoint=0,lockError=0;P locked[5];int held=0,open=0;
 double first=0,last=0;
 int holes=0,coveredNeck=0;
 for(frame=0;frame<624;frame++){
   pose();int n=cam.id;if(n<0)continue;
   count++;
   auto h=faces[n];head.setup(n);
   for(int i=1;i<=6;i++){
     auto r=profiles[n][i];P upper={r.x,r.jaw},root={r.x,r.collar};
     baseError=max(baseError,dist(root,neckPoint(n,r.x,0.)));
     mandible=max(mandible,dist(head.apply(upper),neckPoint(n,r.x,1.)));
     maxJoint=max(maxJoint,dist(upper,neckPoint(n,r.x,1.)));
   }
   if(frame>=589){
     P pts[]={h.le,h.re,joints[0].nose,joints[0].skull,{731,235}};
     for(int i=0;i<5;i++){
       P z=cam.map(head.apply(pts[i]));
       if(!held)locked[i]=z;
       lockError=max(lockError,dist(z,locked[i]));
     }
     held++;
     if(vo.jaw>1&&keys[frame-1].jaw<=1)open++;
   }
   int idx=0;
   for(auto g:hairGuides[n]){
     Lock l;l.solve(n,g,idx++);
     rootSlip=max(rootSlip,dist(l.line[0],cam.map(head.apply(g.a))));
     if(frame>=589){
       auto org=l.line[0];P v=(l.line[segments]-org)*(1/cam.scale);
       if(idx==5){if(frame==589)first=last=v.x;first=min(first,v.x);last=max(last,v.x);}
     }
   }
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
   {
     headMesh(n);throat.setup(n);
     for(int i=2;i<=5;i++){
       auto r=profiles[n][i];
       for(int y=int(r.jaw)-4;y<r.collar+1;y++){
         P p={r.x,double(y)};
         double alpha=skalp[n].at(headUV(p)).over(underHead(p,n)).alpha;
         if(alpha<.98)holes++;
         ++coveredNeck;
       }
     }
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
 printf("Neck: jaw offset %.6f, fixed collar error %.6f, peak travel %.3f, partial alpha samples %d/%d.\n",mandible,baseError,maxJoint,holes,coveredNeck);
 printf("Laugh: %d held frames, %d jaw peaks, skull error %.6f, fifth lock range %.2f px, root slip %.7f.\n",held,open,lockError,last-first,rootSlip);
 if(mandible>1e-8||baseError>1e-8||maxJoint<3||holes)return 6;
 if(held!=28||open!=3||lockError>1e-8||last-first<2||rootSlip>1e-7)return 7;
 // Verify an acted turn in every view while bounding apparent squeeze.
 for(int n=0;n<4;n++)if(maxYaw[n]-minYaw[n]<.084)return 2;
 // Compare like-for-like with V06, using the same pairs of landmarks.
 // Both projected excursions must fall by at least half. Eye line also
 // has an absolute bound. Physical 3D length was checked above.
 if(eyes>.007||eyes>.01410*.5||width>.02545*.5)return 8;
 int blocks=0;
 for(int y=72;y<169;y++)for(int x=731;x<815;x++){
   auto c=skalp[0].b[y][x];
   // Empty background at both marked tips. Also search the full
   // neighbourhood for saturated red chips, ignoring mauve hair pigment.
   bool tip=(x>=754&&y<=104)||(x>=779&&y>=127&&y<=160);
   if((tip&&(c.a||torso[0].b[y][x].a))||
       (c.a>72&&c.r>max(c.g,c.b)+64))blocks++;
 }
 printf("Pixels of old red fragments or detached silhouette in marked areas: %d.\n",blocks);
 if(blocks)return 9;
 // Exercise both extreme poses at constant light, fixed camera, same
 // hair dynamics, zero hand motion. Neck must move inside the outline.
 frame=70;pose();cam.eye=cam.focus={0,0};cam.scale=1;cam.roll=0;
 auto freeze=[&](int v){
   cam.yaw=.06*v;cam.tilt=.037*v;cam.pitch=.017*v;
   hero.clear();character();
 };
 freeze(-1);master=hero;freeze(1);
 int neckDiff=0,stationary=0;
 for(int j=348;j<=478;j++)for(int i=609;i<694;i++){
   auto x=master[j][i],y=hero[j][i];
   int change=abs(x.g-y.g)+abs(x.b-y.b)+abs(x.r-y.r);
   if(i>=640&&i<=663&&j>section(0,i).jaw+4&&j<section(0,i).collar-1&&change>=4)neckDiff++;
   if(j>=422&&j<=457&&i<=689&&change>0)stationary++;
 }
 printf("Neck moving samples %d, changed independent collar pixels %d.\n",neckDiff,stationary);
 if(neckDiff<80||stationary)return 10;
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
