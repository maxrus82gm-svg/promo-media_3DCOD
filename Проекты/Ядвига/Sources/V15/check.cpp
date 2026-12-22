#include "world.hpp"
#include "character.hpp"
#include "discharge.hpp"
bool testContact(){
 using namespace Grasp;
 double bone=0,axisError=0,knuckle=0,alpha=1;
 double bend[2]={},span[2]={},axisSlip=0,wristAlpha=1,armLen=0;
 double minFlex=180.,maxFlex=0.,handError=0.,last=-1.,jump=0.;
 double lowElbow=180.,highElbow=0.;
 int pixels=0;
 // Verify all four visible finger ridges as well as opposition of the
 // thumb. Use the same 3D depth map that shades the actual hand.
 using namespace Knuckles::GuardHand;
 for(int i=0;i<4;i++){
   auto a=Knuckles::GuardHand::path[i];
   if(!(a[1].x<-18.&&a[1].z<=0.&&a[4].x>0.&&a[3].z>18.))return false;
   if(i&&a[2].y<Knuckles::GuardHand::path[i-1][2].y+12.)return false;
   int y=lround((a[2].y-29.)*N),x=lround((a[2].x+43.)*N);
   for(int j=0;j<5;j++)if(j!=i&&field[j][y][x].z>=field[i][y][x].z)return false;
 }
 if(Knuckles::GuardHand::path[4][0].x<=18.||Knuckles::GuardHand::path[4][5].x>=0.)return false;
 for(int i=0;i<2;i++){
   int y=(59+10*i-29)*N,x=(43+4-6*i)*N;
   double z=field[i][y][x].z;
   if(z<18.||field[4][y][x].z<z+1.)return false;
 }
 puts("Upper grip: 4 outer knuckles, thumb over index and middle, depth verified.");
 P elbow0[2],fist0[2];
 // Test both integration phases of each exposure as well as the centre.
 for(frame=291;frame<339;frame++)for(double sampleOffset:{-.105,0.,.105}){
   pose(sampleOffset);solve();
   for(int i=0;i<2;i++){
     auto a=arms[i];
     auto p=moveWithGrip(contact[i]);
     if(frame==291){elbow0[i]=flat(a.bent);fist0[i]=p;}
     auto length2=[](P q){return hypot(q.x,q.y);};
     bend[i]=max(bend[i],length2(flat(a.bent)-elbow0[i]));
     span[i]=max(span[i],length2(p-fist0[i]));
     axisError=max(axisError,length2(cam.map(p)-swordPos({-gripOffset[i],0.})));
     auto q=gripUV(p);
     knuckle=max(knuckle,length2(q-contact[i]));
     alpha=min(alpha,Knuckles::at(q,{}).alpha);
     // Test each hand and sleeve on its own, with neither handle, torso
     // nor opposite limb able to cover a hole. Sample a 25 px strip from
     // inside the palm to 70% of the distance from wrist to elbow.
     P joint=flat(a.held),direction=flat(a.bent)-p;
     if(!i){
       V u=delta(a.gripped,a.held),v=delta(a.held,a.bent),w=delta(a.bent,a.shoulder);
       auto between=[](V a,V b){return acos(clamp(Palm::dot3(a.norm(),b.norm()),-1.,1.))*180/pi;};
       double flex=between(u,v),elbow=between(v,w);
       if(!isfinite(flex)||!isfinite(elbow))return false;
       minFlex=min(minFlex,flex);maxFlex=max(maxFlex,flex);
       lowElbow=min(lowElbow,elbow);highElbow=max(highElbow,elbow);
       if(last>=0.)jump=max(jump,abs(last-flex));
       last=flex;
       handError=max(handError,length2(gripUV(joint)-flat(a.wrist)));
     }else axisSlip=max(axisSlip,abs((joint.x-p.x)*direction.y-(joint.y-p.y)*direction.x)/length2(direction));
     armLen=max(armLen,abs(length(delta(a.held,a.gripped))-a.handLength));
     for(int v=-12;v<=12;v+=2)for(int k=0;k<=100;k++){
       P point=a.centre(.01*k*(a.handSpan+.70*a.foreSpan))+a.across*v;
       auto base=sleeved(point,i);
       if(k*.01*(a.handSpan+.70*a.foreSpan)<a.handSpan)base=Knuckles::at(gripUV(point),base);
       wristAlpha=min(wristAlpha,base.alpha);pixels++;
     }
     bone=max(bone,abs(length(delta(a.bent,a.shoulder))-length(delta(a.elbow,a.shoulder))));
     bone=max(bone,abs(length(delta(a.held,a.bent))-length(delta(a.wrist,a.elbow))));
     if(!isfinite(bone)||!isfinite(a.bent.z))return false;
   }
 }
 printf("Sword: 48 frames, 144 samples. Axis %.8f, knuckle UV %.8f, min coverage %.4f, bone error %.8f. Hand excursions %.2f / %.2f, elbows %.2f / %.2f.\n",
   axisError,knuckle,alpha,bone,span[0],span[1],bend[0],bend[1]);
 printf("Guard wrist flex %.3f to %.3f deg, largest step %.3f. Elbow flex %.3f to %.3f. Wrist grip error %.8f.\n",minFlex,maxFlex,jump,lowElbow,highElbow,handError);
 if(maxFlex>=21.||maxFlex-minFlex<3.||jump>3.0||lowElbow<70||highElbow>125.||handError>1.e-6)return false;
 printf("Pommel joint, max off axis %.7f, wrist-to-grip change %.7f. Independent wrist strips %d, minimum alpha %.5f.\n",axisSlip,armLen,pixels,wristAlpha);
 if(axisSlip>1.e-6||armLen>1.e-6||wristAlpha<.985)return false;
 if(bone>1.e-7||knuckle>1.e-6||axisError>1.e-6||alpha<.98||min(bend[0],bend[1])<.1||min(span[0],span[1])<10)return false;
 double extreme=100.,thumb=100.;
 for(frame=119;frame<192;frame++){
   pose();
   for(int i=0;i<4;i++){
     auto f=Palm::poseDigit(i,t);
     V fwd=Palm::F*cos(Palm::rays[i].fan)+Palm::T*sin(Palm::rays[i].fan);
     double prev=0;
     for(int k=0;k<3;k++){
       V d=delta(f.point[k+1],f.point[k]);
       double flex=atan2(Palm::dot3(d,Palm::N),Palm::dot3(d,fwd));
       extreme=min(extreme,flex-prev);prev=flex;
     }
   }
   auto a=Palm::poseDigit(4,t);
   thumb=min(thumb,Palm::dot3(delta(a.point[1],a.point[0]),Palm::T));
 }
 double reach=orbitRig[1][0].a.x-435.9;
 printf("Palm: minimum forward flexion %.3f degrees, thumb base radial offset %.2f. Far corner moved inward %.2f px. Eye span %.2f px.\n",extreme*180./pi,thumb,reach,distant.length);
 if(extreme<=0.||thumb<12.||reach<9.||distant.length>=60.)return false;
 double drift=0,colour=0;int checks=0;
 for(frame=387;frame<439;frame++){
   pose();
   if(cam.id!=3)return false;
   auto guide=vo;
   for(int i=-18;i<=18;i+=2)for(int j=-14;j<=7;j++){
     P p=joints[3].nose+P{double(i),double(j)};
     vo.jaw=0;vo.width=.6;auto d=expression(p,3).uv;
     auto c=Speech::shade(sample(3,d.x,d.y),p,3,Speech::shape(3));
     vo.jaw=1.20;vo.width=1.14;auto z=expression(p,3).uv;
     auto contrast=Speech::shade(sample(3,z.x,z.y),p,3,Speech::shape(3))-c;
     drift=max(drift,hypot(z.x-d.x,z.y-d.y));
     colour=max(colour,max({abs(contrast.r),abs(contrast.g),abs(contrast.b)}));
     ++checks;
   }
   vo=guide;
 }
 printf("Throw: %d nose samples closed vs open. Max displacement %.8f px. Max channel change %.5f.\n",checks,drift,colour);
 return drift<1.e-7&&colour<.1;
}
bool testPortrait(){
 double shortest=999,boneError=0,canthus=0,minAlpha=1;
 for(frame=119;frame<192;frame++){
   pose();Palm::build(t);
   auto a=orbitRig[1][0],b=orbitRig[1][1];
   for(auto pair:{make_pair(a.a,b.b),make_pair(a.b,b.a)}){
     P v=fellow(distant.local(pair.first))-pair.second;
     canthus=max(canthus,hypot(v.x,v.y));
   }
   auto length=[](V a,V b){V v=a+b*(-1.);return hypot(v.x,v.y,v.z);};
   for(int i=0;i<5;i++){
     auto f=Palm::poseDigit(i,t),r=Palm::rest[i];
     V v=f.point[3];
     double alpha=Palm::replace({v.x,v.y},{}).alpha;
     minAlpha=min(minAlpha,alpha);
     for(int j=0;j<i;j++){
       auto g=Palm::poseDigit(j,t);V q=g.point[3];
       shortest=min(shortest,hypot(v.x-q.x,v.y-q.y)-f.radius[3]-g.radius[3]);
     }
     for(int j=1;j<=3;j++)
       boneError=max(boneError,abs(length(f.point[j],f.point[j-1])-length(r.point[j],r.point[j-1])));
   }
 }
 printf("Cube eye corner mismatch %.6f. Five fingers over 73 frames, min tip clearance %.3f, min alpha %.3f, max bone error %.7f.\n",canthus,shortest,minAlpha,boneError);
 if(canthus>1e-7||shortest<1||minAlpha<.99||boneError>1e-7)return false;
 double small=1e5,large=0,prior=0,old=0,peak=0;
 int beats=0;
 for(frame=592;frame<=615;frame++){
   pose();if(cam.id!=0)return false;
   auto m=Speech::shape(0);
   small=min(small,2*m.half);large=max(large,2*m.half);
   double oldWidth=faces[0].lipwidth*(.81+.21*vo.width-.21*vo.round+.136*cam.grin+.112*min(1.24,vo.jaw));
   old=max(old,2.*(oldWidth+1.8+2.25*cam.grin+5.1*laughter()));
   for(int i=-50;i<=50;i++){
     auto u=Speech::profile(m,i/50.,0);
     if(u.up>u.down||u.top>u.up||u.down>u.base||!isfinite(u.dental))return false;
   }
   auto c=Speech::profile(m,0.,0);
   double gap=c.down-c.up;
   if(gap>=11&&prior<11)beats++;
   peak=max(peak,gap);prior=gap;
 }
 printf("Laugh frames 592..615, mouth width in face coordinates %.2f..%.2f (V08 max %.2f), max gap %.2f, beats %d.\n",small,large,old,peak,beats);
 return large<old*.8&&large-small<1.&&beats==3;
}
bool testRevision(){
 int shut=0,animated=0,off=0;
 double worst=0;
 for(frame=119;frame<192;frame++){
   pose();
   double k=lidMotion(1,0);
   if(k>.95)shut++;
   if(k>.001)animated++;
   if(k<0||k>1||lidMotion(1,1)!=k||cam.id!=1)return false;
 }
 for(int n=0;n<4;n++)for(int side=0;side<2;side++){
   auto eye=orbitRig[n][side];
   for(int i=0;i<=50;i++){
     double u=i/50.;
     double prior=1e6;
     for(int j=0;j<=50;j++){
       Lid l=aperture(n,side,u,j/50.);
       double gap=l.lower-l.upper;
       if(gap< -1e-9||gap>prior+1.e-8)return false;
       prior=gap;
       if(i==0||i==50){
         double h=i?eye.b.y:eye.a.y;
         worst=max({worst,abs(l.lower-h),abs(l.upper-h)});
       }
       if(j==50)worst=max(worst,abs(gap));
     }
   }
 }
 printf("Cube 73 frames. Moving or closed %d, >95%% closed %d, synchronous lids. Canthus or closure error %.7f.\n",animated,shut,worst);
 if(shut!=1||animated!=4||worst>1e-8)return false;
 auto clearArea=[&](int n,int x0,int y0,int x1,int y1){
   for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++)
     if(torso[n].b[y][x].a||arm[n].b[y][x].a)off++;
 };
 clearArea(0,840,420,960,588);
 clearArea(1,45,260,244,559);
 clearArea(1,249,554,386,613);
 clearArea(2,0,0,260,593);
 int oldBlade=0;
 for(auto &row:arm[2].b)for(auto v:row)oldBlade+=v.a!=0;
 printf("Suit and hand foreground pixels in witness areas %d. Old sword layer %d.\n",off,oldBlade);
 if(oldBlade||off)return false;
 int mobile=0,expiring=0;
 for(int i=0;i<28;i++){
   bool bright=false,dark=false,shift=false;
   for(int k=0;k<48;k++){
     auto e=release(0,0,i,k/24.);
     if(e.opacity>.2)bright=true;
     if(bright&&e.opacity<.01)dark=true;
     if(e.opacity>.2&&hypot(e.dir.x,e.dir.y)>1)shift=true;
   }
   mobile+=shift;expiring+=dark;
 }
 int changed=0;
 for(int x=64;x<522;x+=4)for(int y=40;y<115;y+=4)
   changed+=abs(fireGas(x,y,.2,.5).alpha-fireGas(x,y,.41,.5).alpha)>.2;
 double grip=0;
 for(frame=291;frame<339;frame++){
   pose();P d=swordPos({0,0})-cam.map(joint(2));
   grip=max(grip,hypot(d.x,d.y));
 }
 printf("Shoulder emitters moving %d/28, fading %d/28. Evolving flame samples %d, grip shift %.8f.\n",mobile,expiring,changed,grip);
 return mobile==28&&expiring==28&&changed>150&&grip<1e-7;
}
// Measure actual projected landmarks, test the inverse lookup and render an
// identical crop twice with the hand at its two extremes. The only difference
// between passes is the limb control. There is no camera or lighting change.
double dist(P a,P b){return hypot(a.x-b.x,a.y-b.y);}
bool testGazeAndHands(){
 double maximum=0,aim=0,gap=0,corner=0,alpha=1,closure=0,roll=0,clearance=1;
 double fraction=0,left=0,right=0;
 int samples=0,opaque=0,shut=0,seen=0,all=0;
 P last[2];
 double inward=0,back=0;
 for(frame=0;frame<624;frame++){
   pose();int n=cam.id;
   if(n<0)continue;
   double phase=n==1?.068:n>=2?.105:.124;
   for(double moment:{-phase,0.,phase}){
     pose(moment);head.setup(n);++all;
     double c=lidMotion(n,0);
     closure=max(closure,abs(c-lidMotion(n,1)));
     if(c<0||c>1.)return false;
     if(n==2){
       if(c>.99&&moment==0)shut++;
       if(frame>=325&&c!=0)return false;
       Grasp::solve();
       for(P a:Grasp::contact){
         auto b=Grasp::gripUV(Grasp::moveWithGrip(a));
         auto skin=Grasp::Knuckles::at(b,{});
         clearance=min(clearance,skin.alpha);
       }
       auto m=Speech::shape(2);
       auto sec=Speech::profile(m,0,2);
       if(sec.top>=sec.up||sec.up>sec.down||sec.down>sec.base)return false;
       P nose=joints[2].nose;
       P axis=rot(Speech::patches[2].pos-nose,-Speech::patches[2].tilt);
       gap=max(gap,axis.y+sec.top);
       auto ctrl=vo;
       for(int j=-7;j<=4;j++)for(int i=-12;i<=12;i+=2){
         P p=nose+P{double(i),double(j)};
         vo.jaw=0;vo.width=.7;auto a=expression(p,n).uv;
         Col x=Speech::shade(sample(n,a.x,a.y),p,n,Speech::shape(n));
         vo.jaw=1.2;vo.width=1.15;auto b=expression(p,n).uv;
         Col y=Speech::shade(sample(n,b.x,b.y),p,n,Speech::shape(n));
         fraction=max({fraction,dist(a,b),abs(x.r-y.r),abs(x.g-y.g),abs(x.b-y.b)});
         seen++;
       }
       vo=ctrl;
     }
     if(n!=1)continue;
     ++samples;
     P d[2],onScreen[2];
     for(int i=0;i<2;i++){
       P q=eyeCentre(1,1,!i),p=i?q:fromFellow(q);
       // Compare after undoing the actual mirrored shading basis, then
       // separately after camera scale, roll and head relief projection.
       d[i]=(p-restGaze[i])*(1./perspective[i]);
       onScreen[i]=(cam.map(head.apply(p))-cam.map(head.apply(restGaze[i])))*(1./perspective[i]);
       if(frame!=119&&moment==0.){
          double step=d[i].x-last[i].x;
          if(i==0){left=step;inward=min(step,inward);back=max(step,back);}
          if(i==1){right=step;if(left*right< -1.e-12)return false;}
       }
       if(moment==0.)last[i]=d[i];
       for(int x=-10;x<=10;x+=2)for(int y=-8;y<=8;y+=2){
          alpha=min(alpha,skalp[1].at(p+P{double(x),double(y)}).alpha);opaque++;
       }
       for(int a=1;a<20;a++){
         double u=a*.05;
         const auto edge=aperture(1,1,u,c),rest=aperture(1,1,u,0.);
         double k=(edge.lower-edge.upper)/(rest.lower-rest.upper);
         corner=max(corner,abs(k-(1.-c)));
       }
     }
     maximum=max(maximum,dist(d[0],d[1]));
     aim=max(aim,dist(onScreen[0],onScreen[1]));
     if(dist(onScreen[1],{})>.15){
       double angle=atan2(onScreen[0].y,onScreen[0].x)-atan2(onScreen[1].y,onScreen[1].x);
       roll=max(roll,abs(remainder(angle,TAU))*180./pi);
     }
   }
 }
 printf("Gaze: %d exposures, intrinsic error %.9f. Projected mismatch %.5f px, %.5f deg. Steps %.4f to %.4f. Iris substrate %d samples, min alpha %.5f.\n",samples,maximum,aim,roll,inward,back,opaque,alpha);
 printf("Lids: %d exposures. Closure error %.8f, shape error %.8f. Sword blink closed %d frames.\n",all,closure,corner,shut);
 printf("Grip skin coverage %.6f. Sword nose %d samples, max shift or RGB delta %.7f, maximum projected upper lip distance %.3f.\n",clearance,seen,fraction,gap);
 return closure<1.e-9 && corner<1.e-9 && maximum<1.e-8 && aim<.08 && roll<.6 && inward<-.25 && back>.2 && samples==219 && alpha>.995 && shut==1 && clearance>.99 && gap<27 && fraction<.01;
}
int main(){
 load();
 if(!testGazeAndHands())return 14;
 if(!testContact())return 13;
 if(!testPortrait())return 12;
 if(!testRevision())return 11;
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
     double x0=arm[0].at(reachUV(limbUV(v,0,0))).alpha,x1=arm[0].at(reachUV(limbUV(v,0,1))).alpha;
     if(x0>0||x1>0){covered++;continue;}
     if(p.a==255&&q.a==255)seen++;
     if(different)changed++;
   }
   if(x>=431&&x<=501&&y>488&&y<555&&different)gesture++;
 }
 printf("Fixed camera, full stroke. Identical opaque control samples %d, changed in three control regions %d. Changed near finger %d.\n",seen,changed,gesture);
 printf("Control pixels occluded by the wrist/finger: %d.\n",covered);
 if(seen<30000||changed||gesture<750)return 3;
 // The rest landmark at the base of the index is moved along with the
 // wrist. The fingertip and elbow are fixed in the relaxed gesture.
 P base={505.,550.};
 double ratio=dist(base,tip)/dist(knuckle,tip);
 printf("Index rest length %.3f -> %.3f, ratio %.4f, MCP registration %.6f.\n",
    dist(knuckle,tip),dist(base,tip),ratio,dist(reachUV(base),knuckle));
 if(dist(reachUV(base),knuckle)>1.e-6||dist(reachUV(tip),tip)>1.e-6||
    dist(reachUV(joint(0)),joint(0))>1.e-6||ratio<.77||ratio>.84)return 16;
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
