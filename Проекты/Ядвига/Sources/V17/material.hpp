#pragma once
#include "robot.hpp"
namespace Render {
inline float boxD(float x,float y,float w,float h,float r){
 x=abs(x)-w+r;y=abs(y)-h+r;return hypotf(max(0.f,x),max(0.f,y))+min(max(x,y),0.f)-r;
}
inline float edge(float x,float radius){return s(radius+.8f,radius-.8f,abs(x));}
inline float line(float x,float y,float x0,float y0,float x1,float y1,float r){
 float dx=x1-x0,dy=y1-y0;
 float t=sat(((x-x0)*dx+(y-y0)*dy)/(dx*dx+dy*dy));
 return edge(hypotf(x-x0-t*dx,y-y0-t*dy),r);
}
V screenFace(V col,V P,V n,V ref){
 float x=P.x,y=P.y,u=abs(x),sign=x>0?1.f:-1.f;
 float dd=hypotf(powf(u/229.f,1.42f),powf(abs(y+26)/157.f,1.42f));
 float f=110*(dd-1);
 // The visor sits in a moulded gasket, with a thin chamfer.
 if(f>12){
  float seam=max(max(abs(y-191),0.f)*s(152,137,u),0.f);
  float pen=max({line(u,y,136,193,183,151,.76),line(u,y,183,151,240,151,.76),line(u,y,240,151,287,111,.76),line(u,y,34,194,136,193,.8),line(u,y,35,194,22,206,.75),line(u,y,22,206,21,254,.7)});
  pen=max(pen,max(line(u,y,4,-216,122,-218,.63),line(u,y,122,-218,185,-207,.67)));
  col=col*(1.f-.23f*pen);
  float b=hypotf(u-207,y-109);
  col=mix(col,V(52,94,154),s(8,6.5,b));col=mix(col,V(112,241,255),s(5.9,4.8,b));
  col+=V(14,38,42)*bell(b/14.f);
  return col;
 }
 col=col*(1-.28f*bell((f-3)/2.f));
 col+=white*(.18f*bell((f-6)/2.1f));
 V mask=V(12,21,43)+V(14,24,34)*s(-180,120,y)+V(16,27,43)*bell((x+145)/152.f);
 mask+=V(16,29,48)*s(76,184,u);
 mask=mix(mask,V(6,13,27),.84f*s(-12,-1,f));
 mask+=V(69,108,161)*(bell((f+3)/1.5f)*(.4f+.45f*s(80,-132,y)));
 float blink=hero.blink,anx=hero.worry;
 float dx=x-sign*121-hero.gx*30;
 float dy=y-(1.f+14*hero.gy+anx*4);
 float he=72-7*anx;
 float tilt=sign*dx;
 float lineY=dy+.0055f*dx*dx-3;
 float h=1.f-.997f*blink;
 float rad=hypotf(dx/58,dy/(h*he+.1f));
 float lid=s(1.05,.97,rad);
 // Iris with dark upper lid, electric lower arc and travelling eye glints.
 mask+=V(0,38,72)*(bell((rad-.86f)/.44f)*.6f*(1-blink));
 if(lid>0){
  float gy=dy/(he*h+.01f),gx=dx/58;
  float glow=s(.23f,-1,gy);
  float dist=hypotf(gx*1.09,(gy-.09f)*1.15f);
  float angle=atan2f(gy,gx);
  float spokes=.5f+.26f*sinf(angle*71)+.22f*sin(121*angle);
  V iris=mix(V(17,33,79),V(12,121,249),s(.85,-.64,gy));
  iris=mix(iris,V(64,239,255),glow);
  iris+=V(19,51,47)*(s(.3,1,dist)*spokes);
  iris=mix(V(6,15,48)+V(6,29,74)*glow,iris,s(.48,.75,dist));
  iris=mix(iris,V(202,252,255),.94f*bell((rad-.926f)/.042f)*(.22f+glow));
  iris=mix(iris,V(4,13,47),.77f*s(.95,1,rad));
  float gl1=hypotf(gx+.31f,gy-.47f),gl2=hypotf(gx-.19f,gy-.24f);
  iris+=V(80,126,128)*(bell(gl1/.32f)+.4f*bell(gl2/.13f));
  iris=mix(iris,white,max(s(.188,.145,gl1),s(.082,.047,gl2)));
  iris+=V(130,114,70)*bell(hypotf(gx-.35f,gy+.67f)/.09f);
  mask=mix(mask,iris,lid);
 }
 float l=s(54,48,abs(dx))*edge(lineY,6)*s(.47,.87,blink);
 mask=mix(mask,V(106,230,255),l);
 // Soft moving brow arcs.
 float browX=u-122,brY=83+6*hero.smile-anx*(browX*.36f+12)-.004f*sq(browX);
 float brow=edge((y-brY),4.5f)*s(54,33,abs(browX));
 mask=mix(mask,V(100,175,213),brow*(.1f+.86f*anx+.35f*blink));
 mask+=V(64,18,31)*(.58f*hero.smile*bell((u-153)/42.f)*bell((y+82)/15.f));
 // Mouth is drawn on the curved faceplate, local to the head, using
 // consonant closures and vowel shapes from the voice track.
 float width=42.f-20.f*hero.round+10.f*hero.wide+10.f*hero.smile;
 float xy=x/width,a=xy*xy;
 if(a<1.25f){
    float dt=hero.mouth,cap=sqrtf(max(0.f,1-a));
    float centre=-82+hero.smile*(13*a-5)+anx*(5-7*a);
    float upper=centre+cap*(2.4f+dt*(12+9*hero.round));
    float lower=centre-cap*(3.1f+dt*(31+5*hero.smile));
    float opening=s(1.05f,.96f,a)*s(upper+1,upper-1,y)*s(lower-1,lower+1,y);
    V mouth=V(31,9,25)+V(40,13,15)*dt;
    float tongue=lower+dt*19-11*sq((x-6)/30);
    mouth=mix(mouth,V(254,84,120)+V(-47,-33,-26)*s(tongue,lower,y),s(tongue+1,tongue-1,y));
    mouth=mix(mouth,V(244,253,255),s(upper-10*dt*cap-1,upper-10*dt*cap+1,y)*s(.03,.4,dt));
    mask=mix(mask,mouth,opening);
    float rim=bell((y-lower+1.7f)/1.9f)*sat(1-a);
    mask+=V(197,125,153)*rim*(.51f+.22f*dt);
    mask=mix(mask,V(161,215,245),s(.17f,.0f,dt)*opening*.86f);
 }
 float reflection=s(.06,.60,-n.x)*s(0,1,n.y);
 mask+=V(69,99,162)*(bell((y-128+x*.15f)/54.f)*(.22f+.55f*reflection)+.025f);
 mask+=V(104,148,189)*(.42f*bell((y-84+x*.12f+sq(x)*.0011f)/7)*s(28,-120,x));
 mask+=V(240,107,75)*(.37f*bell((x-228)/28.f)*(.47f+flash(timeSec)));
 return mix(col,mask,s(2,-.4f,f));
}
V shade(int id,V world,V n,float occlusion){
 const Object &o=obj[id];V P=o.m.inv(world-o.p);
 V view=unit(V(0,0,fl)-world);float nv=sat(dot(n,view));
 V r=n*(2*nv)-view;
 float fres=sq(1-nv),warm=flash(timeSec);
 V key=unit(V(-.56,.84,.74)),fill=unit(V(.49,.28,.71));
 float nd=dot(n,key),fd=dot(n,fill);
 float sun=s(-.26f,.98f,nd),back=sat(.49f-.54f*n.y);
 float amb=1-.28f*back;
 V paint(231,238,251);
 bool suit=false;
 float glossy=1;
 switch(o.mat){
 case STEEL:paint={68,111,162};glossy=1.6;break;
 case RUBBER:paint={25,39,68};glossy=.42;break;
 case DARK:paint={28,43,68};break;
 case BLUE:paint={32,82,155};glossy=1.28;break;
 case TRIM:paint={34,54,84};break;
 case PALM:paint={63,108,166};break;
 case LENS:paint={0,93,147};break;
 case MASK:paint={36,52,79};break;
 case EYE:case ENGINE:return V(255,50,44)+V(0,138,53)*sq(nv);
 case CORE:case BULB:{
  float lit=.62+.28f*sinf(timeSec*5)+.13f*hero.mouth;
  V t=mix(V(6,142,231),V(125,247,255),sat(nv*nv*1.4f+.24f*lit));
  if(o.mat==BULB)t=mix(V(4,59,183),V(71,243,255),s(.36,1,nv)*(.88f-.22f*n.y));
  return t+white*(.82f*powf(sat(dot(r,key)),13));
 }
 default:suit=true;break;
 }
 V li=V(.398,.459,.593)*amb+V(.54,.505,.431)*sun+V(.12,.14,.171)*sat(fd);
 li+=V(.05,.105,.17)*(s(-.38,.9,n.y)*s(.23,.68,-n.x));
 li+=V(.202,.071,.062)*sat(n.x)*(.91f+warm*1.1f);
 li+=V(.12,.05,.14)*sq(back);
 if(o.mat==BODY||o.mat==SHELL||o.mat==PALM){
  float shadow=s(-367,-164,world.y)*s(300,197,abs(world.x-hero.head.x))*s(340,130,world.z);
  li=li*(1-.53f*shadow);
 }
 V colour=paint*li;
 float gl=powf(sat(dot(r,key)),46.f)+.19f*powf(sat(dot(r,key)),9.f);
 float panel=bell((r.y-.60f)/.096f)*bell((r.x+.40f)/.51f)*s(-.05,.32,r.z);
 float orange=powf(sat(dot(n,unit(V(.98,.34,-.56)))),4.f);
 float blue=powf(sat(dot(n,unit(V(-1,.23,-.37)))),4.f);
 colour+=V(127,179,255)*((.46f+glossy*.27f)*blue+.17f*fres);
 colour+=V(255,125,74)*(orange*(.79f+.36f*warm));
 colour+=V(125,159,201)*((.39f*gl+.3f*panel)*glossy);
 colour+=V(35,74,114)*sat(sq(r.y)*r.y)*glossy;
 if(o.mat==HEAD&&P.z>0)colour=screenFace(colour,P,n,r);
 if(o.mat==BODY&&P.z>0){
  float x=abs(P.x),y=P.y;
  float a=line(x,y,103,32,154,83,3.8f);
  colour=colour*(1-.4f*max(a,line(x,y,2,-96,127,-96,.8f)));
  colour=mix(colour,V(55,202,246),line(x,y,104,34,143,73,2.5f));
  colour+=V(2,80,131)*bell(hypotf(x,y-29)/83);
 }
 if(o.mat==LENS)colour+=V(16,169,199)*sq(nv);
 return colour*(1-.65f*occlusion);
}
void finish(Frame&dst){
 raster();
 const int S=16;V samples[S];
 for(int t=0;t<S;t++){float r=(4+1.7f*t)*res;float a=2.4f*t;samples[t]={roundf(r*cosf(a)),roundf(r*sinf(a)),0};}
 #pragma omp parallel for schedule(dynamic,8)
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
  V color;int count=0;
  for(int x=i*res;x<(i+1)*res;x++)for(int y=j*res;y<(j+1)*res;y++){
   auto &a=zbuf[x+y*w]; if(a.id<0)continue;
   V n=unit(a.n),p=unproject((x+.5f)/res,(y+.5f)/res,a.depth);
   float oc=0;
   for(auto off:samples){
     int xx=x+int(off.x),yy=y+int(off.y);if(xx<0||xx>=w||yy<0||yy>=h)continue;
     auto &bb=zbuf[xx+yy*w];float dz=bb.depth-a.depth;
     if(dz>170||dz< -110)continue;
     V sep={off.x/res,-off.y/res,dz};float l=1/sqrtf(dot(sep,sep)+.01f);
     oc+=sat((dot(sep,n)*l-.09f))*sat(1-1/(l*142));
   }
   color+=shade(a.id,p,n,oc*(1.8f/S));++count;
  }
  dst[j*W+i]=count?rgba(color*(1.f/count),float(count)/(res*res)):RGBA{};
 }
}
}
