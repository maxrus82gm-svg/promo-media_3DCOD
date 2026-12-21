#pragma once
// Geometry lives in the 1024 px coordinate system of each supplied pose.
// One orthographic rotation acts on the complete head relief, including the
// hair and ears. The neck joint is behind the surface, near the collar.
struct Joint{P neck,skull,nose;double radius;};
constexpr Joint joints[]={
 {{630,400},{600,213},{556,357},215},{{620,476},{562,256},{519,409},241},
 {{622,500},{568,263},{546,451},251},{{603,417},{615,212},{590,346},228}
};
double elevation(int n,P v){
 const auto &j=joints[n];auto h=faces[n];
 P d=v-j.skull,z=rot(v-j.nose,-h.eyeangle);
 double u=sq(d.x/(j.radius*1.18))+sq(d.y/(j.radius*1.14));
 double dome=102*exp(-u*.89);
 double r=sq(z.x/(n==0?151.:177.))+sq((z.y+40)/157.);
 // A broad, nearly planar mask through the eyes keeps the eye line stable.
 double face=126.-.00035*(z.x*z.x+z.y*z.y);
 double base=lerp(dome,face,s(1.48,.34,r));
 double nose=23*G(z.x/21.)*G((z.y+3)/26.);
 double ridge=6*G(z.x/17.)*G((z.y+25)/39.);
 double cheeks=8*G((abs(z.x)-58)/44.)*G((z.y+12)/28.);
 return base+nose+ridge+cheeks;
}
struct Head{
 int n;P pivot,shift;V ax,ay,az;
 // Local rotation, with pitch around the neck. No per-feature scaling.
 void setup(int id){
   n=id;pivot=joints[n].neck;shift={0,cam.nod*.21};
   auto orient=[](V v){return v.ry(cam.yaw).rx(cam.pitch).rz(cam.tilt);};
   ax=orient({1,0,0});ay=orient({0,1,0});az=orient({0,0,1});
 }
 V project(P p,double z)const{
   P q=p-pivot;
   return ax*q.x+ay*q.y+az*z+V{pivot.x+shift.x,pivot.y+shift.y,0};
 }
 P apply(P p)const{
   V v=project(p,elevation(n,p));
   // Secondary motion is confined to the free ends, outside face and ear.
   P d=p-joints[n].skull;
   double w=s(154.,245.,abs(d.x))*s(-78.,98.,d.y);
   v.x+=cam.wind*w*(.72+.28*sin(d.y*.043+t*4.));
   v.y+=cam.wind*w*.39*cos(d.x*.024+t*3.);
   return {v.x,v.y};
 }
} head;
struct UV{float x,y;};
// Rasterise a tessellated relief into a local UV buffer. Sample the resulting
// position at camera resolution so close-ups only filter the artwork once.
constexpr int XS=1200,YS=730,OY=110;
UV uv[YS][XS];
void triangle(P a,P b,P c,P s0,P s1,P s2){
 P m=b-a,k=c-a;double inv=1./(m.x*k.y-k.x*m.y);
 int left=max(0,int(ceil(min({a.x,b.x,c.x})))),right=min(XS-1,int(floor(max({a.x,b.x,c.x}))));
 int top=max(-OY,int(ceil(min({a.y,b.y,c.y})))),bot=min(YS-OY-1,int(floor(max({a.y,b.y,c.y}))));
 for(int y=top;y<=bot;y++)for(int x=left;x<=right;x++){
   double u=((x-a.x)*k.y-(y-a.y)*k.x)*inv,v=((y-a.y)*m.x-(x-a.x)*m.y)*inv;
   if(u>=-1.e-7&&v>=-1.e-7&&u+v<=1.0000001){
     P r=s0+(s1-s0)*u+(s2-s0)*v; uv[y+OY][x]={float(r.x),float(r.y)};
   }
 }
}
void headMesh(int n){
 head.setup(n);memset(uv,0,sizeof uv);
 constexpr int step=5;
 P prev[220],row[220];
 for(int y=-10;y<=590;y+=step){
   for(int x=180;x<=1040;x+=step){
     int i=x/step;P p{double(x),double(y)};
     row[i]=head.apply(p);
     if(y>-10&&x>180){
       P a=p-P{step,step},b=p-P{0,step},c=p-P{step,0};
       triangle(prev[i-1],prev[i],row[i],a,b,p);
       triangle(prev[i-1],row[i],row[i-1],a,p,c);
     }
   }
   swap(row,prev);
 }
}
P headUV(P p){
 int x=int(p.x),y=int(p.y+OY);
 if(x<0||x>=XS-1||y<0||y>=YS-1)return {};
 double a=p.x-x,b=p.y+OY-y;
 const auto &s=uv[y],&r=uv[y+1];
 if(s[x].x==0||s[x+1].x==0||r[x].x==0||r[x+1].x==0)return {};
 return {lerp(lerp(s[x].x,s[x+1].x,a),lerp(r[x].x,r[x+1].x,a),b),
         lerp(lerp(s[x].y,s[x+1].y,a),lerp(r[x].y,r[x+1].y,a),b)};
}
P joint(int n){
 constexpr P anchor[]={{790,656},{354,818},{303,658},{496,432}};
 return anchor[n];
}
P turn(P p,P center,double angle){return center+rot(p-center,angle);}
constexpr P wrist={611,614},knuckle={522,555},tip={434,528};
double wristWeight(P p){return s(642,578,p.x+.16*(p.y-614));}
double digitWeight(P p){return s(530,485,p.x)*s(577,559,p.y);}
P forwardLimb(P p,int n,double a){
 if(n==0){
   p=turn(p,knuckle,.045*a*digitWeight(p));
   p=turn(p,wrist,.069*a*wristWeight(p));
   return turn(p,joint(0),-.010*a)+P{9.,-1.5}*a;
 }
 return turn(p,joint(n),a);
}
P limbUV(P p,int n,double a){
 if(n==0){
   p=turn(p-P{9.,-1.5}*a,joint(0),.010*a);
   if(p.x<654){
     P q=turn(p,wrist,-.069*a*wristWeight(p));
     p=turn(p,wrist,-.069*a*wristWeight(q));
     p=turn(p,knuckle,-.045*a*digitWeight(p));
   }
   return p;
 }
 return turn(p,joint(n),-a);
}
P placeProp(P p){return cam.id<0?P{}:cam.map(forwardLimb(p,cam.id,cam.swing));}
Matted underHead(P p,int n){
 auto suit=torso[n].at(p);
 if((n==0&&(p.y<463||p.y>744||p.x<387||p.x>887))||(n==1&&(p.x>512||p.y<480))||
    (n==2&&p.x>468)||(n==3&&(p.y<168||p.x>590||p.y>541)))return suit;
 P local=limbUV(p,n,cam.swing);
 auto q=arm[n].at(local);
 if(n==0&&p.x>472&&p.x<698&&p.y>512&&p.y<670){
   // Soft occlusion belongs to the hand. It changes brightness, not geometry.
   double shadow=arm[0].at(local-P{1,5}).alpha+arm[0].at(local-P{3,9}).alpha;
   suit.col=suit.col*(1-.089*shadow);
 }
 return q.over(suit);
}
