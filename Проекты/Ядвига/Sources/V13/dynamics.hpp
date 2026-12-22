#pragma once
#include "locks.hpp"
// Guide dynamics at 96 Hz. The damped response to motion of the root is
// evaluated once per cut and cached, even for random-access renders.
constexpr int hz=96,nt=624*4,cap=52;
double angles[nt][cap];
P guide(Guide g,double u){
 double v=1-u;
 return g.a*(v*v*v)+g.b*(3*v*v*u)+g.c*(3*v*u*u)+g.d*(u*u*u);
}
void prepareHair(){
 int prev=-1;double phi[cap]={},speed[cap]={};P pos[cap],vel[cap];int saveframe=frame;
 for(int f=0;f<nt;f++){
   frame=f/4;pose((f%4)*.25);int n=cam.id;if(n<0)continue;
   head.setup(n);
   int i=0;
   for(auto g:hairGuides[n]){
    int id=i+53*n;
    P root=head.apply(g.a),v=(root-pos[i])*hz,acc=(v-vel[i])*hz;
    if(prev!=cut){acc=v={};phi[i]=speed[i]=0;}
    pos[i]=root;vel[i]=v;
    P dir=g.d-g.a;
    double len=max(34.,hypot(dir.x,dir.y));
    double swing=(dir.x*acc.y-dir.y*acc.x)/len;
    double rate=11.2+6.5*R(id*17+5),seed=R(42+id)*TAU;
    double wind=.112*sin(4.45*t+seed)+.071*sin(7.2*t+id)+.045*sin(3.5*t+g.a.x*.02);
    double blast=beat(13.36,.46)+1.4*beat(17.28,.55);
    double windX=.31*blast+.067*sin(4*t+1.2)+.10*beat(1.48,.48)+.165*beat(6.56,.44);
    double target=(wind-windX*dir.y/len)*(g.width<9?.71:1.);
    if(g.d.x>434&&g.d.x<650&&g.d.y<350)target*=.58;
    if(prev!=cut)phi[i]=target*.8;
    speed[i]+=(rate*rate*(target-phi[i])-1.15*rate*speed[i]-.85*clamp(swing/len,-42.,42.))/hz;
    phi[i]+=speed[i]/hz;
    angles[f][i]=clamp(phi[i],-.31,.31);
    ++i;
   }
   prev=cut;
 }
 frame=saveframe;
}
double sway(int i,double delay=0){
 double v=max(4.*cuts[cut],4*tick-delay);
 int j=clamp(int(v),0,nt-1);
 return lerp(angles[j][i],angles[min(j+1,nt-1)][i],frac(v));
}
constexpr int segments=19;
struct Lock{
 P line[segments+1],normal[segments+1];
 void solve(int n,Guide g,int i){
   P pos=g.a;V root=head.project(pos,elevation(n,pos));
   line[0]=cam.map({root.x,root.y});
   for(int k=1;k<=segments;k++){
     double u=k/double(segments);P x=guide(g,u);
     V step={x.x-pos.x,x.y-pos.y,elevation(n,x)-elevation(n,pos)};
     // Rigid rotations along the tangent preserve 3D arc length.
     double follow=sway(i,u*9.5);
     V q=step.rz(follow*s(0.,.74,u)*1.37+.031*sin(6*t+i+3*u)*u).rx(.079*sin(3.7*t+i+2*u)*u);
     root=root+head.ax*q.x+head.ay*q.y+head.az*q.z;
     line[k]=cam.map({root.x,root.y});pos=x;
   }
   for(int k=0;k<=segments;k++){
     P dir=line[min(k+1,segments)]-line[max(k-1,0)];
     normal[k]=P{-dir.y,dir.x}*(1/max(.1,hypot(dir.x,dir.y)));
   }
 }
};
void animateHair(int n){
 constexpr int dark[]={0x473835,0x58413b,0x765f51,0x493f40,0x383030};
 constexpr int light[]={0xc5a083,0xeac6a5,0xe7d4b9,0xbba99e,0xc4ad96};
 int i=0;
 bind(hero);
 for(auto g:hairGuides[n]){
   int id=i*43+n*1703;Lock lock;
   lock.solve(n,g,i);
   auto &p=lock.line;
   double dx=p[0].x,dy=p[0].y;
   if(dx< -750||dx>W+750||dy< -750||dy>H+750){i++;continue;}
   auto &axis=lock.normal;
   double w=g.width*cam.scale;
   int count=15+int(g.width*.44);
   for(int j=-2;j<count;j++){
     bool core=j<0;int seed=id+j+12;
     double offset=core?j*.08:R(seed)-.5;
     double fan=core?0:R(2573+seed)-.5;
     double curl=R(49+seed)*TAU;
     bool fine=j>count-5;
     double width=w*(core?(j==-2?.53:.29):fine?.017:.037+.034*R(seed*13+67));
     double opacity=core?(j==-2?.26:.37):fine?.41:.51;
     int tone=g.tint;
     double val=core?(j==-2?.14:.31):.04+.79*pow(R(seed*5+3),1.60);
     int c=blend(dark[tone],light[tone],val);
     if(g.d.x>640&&g.d.y<240)c=blend(c,0x796b60,.28);
     if(g.d.x>490&&g.d.x<610&&g.d.y<375)c=blend(c,0xb39978,.28);
     if(g.d.x>755&&R(seed+243)>.82)c=blend(c,0xaaaabf,.25);
     P edge[segments+1];
     int tail=core?17:fine?19:16+int(4*R(53+seed));
     for(int k=0;k<=tail;k++){
       double u=k/double(tail);
       double spread=offset*(.41+.65*sin(2.9*u))+(fine?1.16:.58)*fan*u*u;
       spread+=core?0:.107*sin(5*u+curl)+.12*u*sin(4*u+curl+1.8*t)+.20*u*u*cos(3*t+seed);
       if(!core)spread+=.049*sin(12*u+seed*1.4)*u;
       P x=p[k]+axis[k]*(w*spread);
       double thick=width*(.19+.81*s(0,.26,u))*pow(1-u*u,.83);
       P l=x+axis[k]*thick;
       edge[k]=x-axis[k]*thick;
       if(!k)cairo_move_to(cr,l.x,l.y);else cairo_line_to(cr,l.x,l.y);
     }
     for(int k=tail;k>=0;k--)cairo_line_to(cr,edge[k].x,edge[k].y);
     cairo_close_path(cr);
     ptr grad=cairo_pattern_create_linear(dx,dy,p[tail].x,p[tail].y);
     stop(grad,0,c,0);stop(grad,.27,c,opacity*.50);
     stop(grad,.51+.17*R(seed+33)+.067*sin(t*3.+i),blend(c,light[tone],core?.07:.18),opacity);
     stop(grad,1,c,opacity*.38);
     cairo_set_source(cr,grad);cairo_fill(cr);cairo_pattern_destroy(grad);
   }
   ++i;
 }
 done();
}
