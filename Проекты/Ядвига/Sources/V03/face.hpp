// Expression controls, normalised along a jaw axis for each of the two views.
struct Speech {double open,width,round,tuck,smile,amp;};
struct Acting {double gazeX,gazeY,arch,asym,blink,nod,theta,jaw,drift,drag,breath,bodyx,hand,forearm,alarm,faceTurn,lean,joy,offer;} act;
Speech sounds[480],sp;
Col point[N][N];float maskB[N][N];
Col (*tex)[N]; bool side;
inline Col lookup(double x,double y){
 int u=(int)x,v=(int)y;float dx=x-u,dy=y-v;
 return (tex[v][u]*(1-dx)+tex[v][u+1]*dx)*(1-dy)+(tex[v+1][u]*(1-dx)+tex[v+1][u+1]*dx)*dy;
}
void extras(){
 FILE*f=fopen("controls.dat","r");if(!f)exit(5);
 for(auto&q:sounds) if(fscanf(f,"%lf%lf%lf%lf%lf%lf",&q.open,&q.width,&q.round,&q.tuck,&q.smile,&q.amp)!=6)exit(6);fclose(f);
 f=fopen("point.rgb","rb");if(!f||fread(raw,1,sizeof(raw),f)!=sizeof(raw))exit(7);fclose(f);
 for(int y=0;y<N;y++)for(int x=0;x<N;x++){
   auto a=raw[y][x];point[y][x]={(float)a[0],(float)a[1],(float)a[2]};
   double v=min({a[0],a[1],a[2]}),sat=max({a[0],a[1],a[2]})-v;
   double inside=s(1.04,.85,sq((x-474)/193.)+sq((y-308)/234.));
   if(y>413)inside=max(inside,s(416,506,y)*s(455,462,x)*s(590,568,x));
   if (x>622&&x<734&&y>320&&y<475)inside=max(inside,s(41.,29.,fabs(y-437+.85*(x-666))));
   maskB[y][x]=max(inside,max(s(216,173,v),s(6,22,sat)));
 }
}
double bump(double c,double w){return G((t-c)/w);}
double gate(double a,double b,double c,double d){return s(a,b,t)*s(d,c,t);}
void perform(int frame){
 side=(frame>=135&&frame<243);
 tex=side?point:photo;
 sp=sounds[frame];
 // Articulation for three repeating digital echoes.
 for(auto interval: {pair<double,double>{18.90,.197},{19.112,.133},{19.27,.075},{19.364,.064}})
   if(t>=interval.first&&t<interval.first+interval.second)sp=sounds[int((18.228+t-interval.first)*24)];
 double alert=s(18.46,19.23,t);
 act.alarm=alert;
 // Look at the display before turning. Rest on the audience between ideas.
 double display = gate(1.19,1.34,1.56,1.77)+gate(14.21,14.38,15.04,15.24);
 double pointLook = gate(6.43,6.58,7.10,7.3)+.78*gate(7.92,8.09,8.49,8.67);
 act.gazeX=5.45*pointLook-4.9*display+.61*sin(2.31*t)+.28*sin(3.73*t)+2*bump(19.14,.155);
 act.gazeY=-1.9*pointLook-2.05*display+.27*cos(2.33*t)+1.7*bump(3.45,.25)-1.25*bump(4.54,.41)+alert*(-1.65+1.55*cos(31*t));
 act.blink=0;
 for(double b:{1.44,3.54,5.42,7.24,9.90,12.73,15.64,17.78,19.12}){
    act.blink=max(act.blink,s(b-.094,b-.002,t)*s(b+.154,b+.020,t));
 }
 act.arch=.55*sin(2.1*t)+5*bump(.64,.40)+2.6*bump(1.78,.32)+2.3*bump(2.7,.48)
         +6.1*bump(4.73,.47)+3.5*bump(5.98,.34)+3.7*bump(6.83,.37)+5.6*bump(8.25,.39)
         +3*bump(9.31,.35)+5*bump(10.84,.49)+3.8*bump(11.74,.54)+3.4*bump(13.44,.44)
         +2.5*bump(14.94,.41)+3*bump(16.19,.48)+4.6*bump(17.18,.61)+alert*7.8;
 act.asym=1.15*sin(2.04*t)+2.8*bump(7.84,.57)-3.7*bump(11.15,.65)+2.7*alert;
 act.joy=.84*bump(.72,.48)+.52*bump(2.05,.57)+.72*bump(5.03,.52)
    +.48*bump(7.12,.49)+.54*bump(9.34,.55)+1.0*bump(11.52,.81)+.68*bump(12.43,.47);
 // Anticipate the hand and the point with a small shift of weight.
 act.lean=-.012*bump(.58,.71)+.009*bump(2.46,.94)-.011*bump(4.61,.77)
    +.018*bump(6.52,.74)+.008*bump(8.13,.64)-.009*bump(9.66,.58)
    -.016*bump(11.0,.88)+.006*bump(12.6,.71)-.014*bump(14.38,.70)+.014*bump(17.48,1.04);
 act.offer=bump(2.39,.52)+.73*bump(4.60,.57)+.83*bump(10.92,.56)+bump(14.82,.68)+.62*bump(16.76,.52);
 // One nod per thought. The neck is independent of both the VU meter and visemes.
 act.nod=-1.7*bump(.57,.38)+2.5*bump(1.12,.32)-1.68*bump(1.87,.53)+2.22*bump(3.04,.54)
         -1.45*bump(4.43,.43)+2.04*bump(5.05,.37)-1.9*bump(6.14,.46)+1.9*bump(7.04,.42)
         -1.4*bump(8.17,.46)+2.25*bump(9.64,.42)-1.71*bump(10.98,.51)+2.14*bump(12.09,.5)
         -1.48*bump(13.37,.44)+1.51*bump(15.38,.50)-1.15*bump(16.96,.55)+1.68*bump(18.23,.47)-2.71*alert;
 // Turn about the skull base, with follow-through on loose locks.
 auto roll=[](double v){
    auto B=[=](double c,double w){return G((v-c)/w);};
    return -.028*B(.01,.61)+.039*B(1.75,.90)-.022*B(3.48,.63)+.017*B(4.35,.49)
        -.037*B(5.14,.51)+.067*B(6.89,.69)+.022*B(8.30,.56)-.029*B(9.53,.55)
        +.067*B(11.34,.85)-.024*B(12.97,.58)+.033*B(14.92,.9)-.009*B(15.89,.43)
        +.043*B(17.47,1.)-.037*s(18.49,19.27,v);
 };
 act.theta=roll(t);
 act.drag=roll(t-.165)-act.theta;
 act.breath=1.93*sin(1.57*t+.5)-1.34*bump(3.55,.50)-1.1*bump(12.88,.52);
 act.bodyx=3.75*sin(1.22*t-.5)-4.35*sin(.84*t)+3.0*bump(6.92,.77);
 act.drift=-3.72*bump(1.54,.55)+2.7*bump(4.91,.64)+4.8*bump(6.94,.67)
    +3.38*bump(8.48,.64)-2.40*bump(11.66,.89)-4.1*bump(14.84,.63)+1.36*sin(t*1.25-.48);
 act.faceTurn=.91*sin(1.24*t)+3.2*bump(6.87,.51)+2.7*bump(8.39,.48)-2.6*bump(1.59,.43)-3.45*bump(14.8,.62);
 act.hand=.177*sin(2*pi*1.19*t-.98)*gate(-.10,.29,1.29,2.06)-.056*s(1.91,2.98,t)
          +.074*bump(4.58,.67)+.117*bump(11.17,.82)+.118*bump(14.84,.73)-.08*alert;
 act.forearm=-.024+.044*bump(.71,.61)-.047*bump(2.93,.92)+.049*bump(4.55,.79)
          +.062*bump(11.01,.88)+.079*bump(14.62,.87)+.034*bump(16.85,.79)-.028*alert;
 auto jawAt=[=](int delta){return sounds[clamp(frame+delta,0,479)].open;};
 act.jaw=(frame>452 ? sp.open : .08*jawAt(-2)+.26*jawAt(-1)+.44*jawAt(0)+.19*jawAt(1)+.03*jawAt(2))-.70;
}
// The upper and lower edges of the aperture follow the native lips of each portrait.
double curve(const double *p,double u){
 double x=clamp1((u+1)*.5)*16;
 int i=min(15,(int)x);double m=x-i;
 return (1-m)*p[i]+m*p[i+1];
}
Col lips(double x,double y,Col orig){
 double cx=side?522.:547.,cy=side?347.:486.;
 double co=side?.97321:.97568,si=side?.22993:.21920;
 double ex=x-cx,ey=y-cy;
 double U=ex*co-ey*si,V=ey*co+ex*si;
 double rad=side?41.3:48.6;
 if(fabs(U)>rad+32||V < -20 ||V>61)return orig;
 const double upA[]={.2,3.4,5.3,5.8,6,6.1,6.3,6.4,6.0,5.61,5.43,5.29,5.0,4.6,4.2,2.6,-.35};
 const double loA[]={.8,7.1,13.3,18.2,22.1,24.2,25.6,25.9,25.8,25.3,24,22.1,19.2,15.6,11.4,5.7,.25};
 const double upB[]={.7,3.15,4.2,4.27,4.45,4.62,4.53,4.46,5.06,5.2,5.35,5.1,4.86,4.62,3.84,2.65,.38};
 const double loB[]={1.,6.2,10.5,15,18.6,21.4,23.5,24.8,25.15,25.2,24.7,23.7,21.1,17.5,13.1,7.8,1.};
 double r=sp.round,sm=min(1.,sp.smile+.129*act.joy);
 double width=clamp(sp.width,.53,1.10),off=U/rad;
 double a=clamp1((fabs(U)-rad*width)/(rad*(1-width)+23));
 double uf=U>=0?1:-1;
 double u=fabs(off)<width?off/width:uf*(1+(fabs(off)-width)*(23./(rad*(1-width)+23)));
 double f=max(0.,1-u*u);
 double y0=curve(side?upB:upA,u);
 double y1=curve(side?loB:loA,u);
 double cent=s(1.34,.85,abs(u));
 double mouth=sp.open;
 double corner=cent*( (1-sm)*7.8 + 3.65*r - 1.3 + act.alarm*3.6);
 double top=y0+corner*(1.-f)+f*((1-mouth)*3.65-1.7*r +.6*sp.tuck);
 double bottom=top+max(0.,y1-y0)*mouth*pow(max(.0001,f),.77*r);
 double sv=V;
 if(V<top){
  sv=y0+(V-top)*(1.-.12*r);
 }else if(V>=bottom){
  sv=y1+(V-bottom)*(1.-.065*r);
 }else{
  double q=(V-top)/(bottom-top);
  double segment=min(.89,.41/max(.15,mouth))-.09*r;
  double d=q<segment?q*.40/segment:.40+(q-segment)*.60/(1.-segment);
  sv=y0+(y1-y0)*d;
 }
 double mask=s(-19,-8,V)*s(57,34,V)*s(rad+22,rad+5,fabs(U));
 double su=u*rad;
 // Width decays across the cheeks, retaining the portrait's original skin texture.
 su=U+(su-U)*mask;
 double back=s(58,41,V)*s(-19,-8,V)*s(rad+21,rad+6,abs(U));
 sv=V+(sv-V)*back;
 Col result=lookup(cx+su*co+sv*si,cy-su*si+sv*co);
 double seal=s(.191,.052,mouth)*cent;
 if(seal>.001){
   double dist=V-top;
   double line=G(dist/(1.02+.56*(1.-f)));
   result=mix(result,Col{144,61,52},seal*.95*G(dist/2.72)*s(1.08,.68,fabs(u)));
   result=mix(result,Col{87,32,26},line*seal*.86);
 }
 if (r>.1&&V>top&&V<bottom)result=result*(1-.34*r);
 return result;
}
void eyes(double&x,double&y,bool right){
 double cx=side?(right?565.:450.):(right?600.:472.);
 double cy=side?(right?264.:287.):(right?385.:414.);
 double a=x-cx,b=y-cy;
 if(fabs(a)>61||fabs(b)>102)return;
 double u=.978*a-.208*b,v=.978*b+.208*a;
 if(v< -30.){
   double amount=(act.arch+(right?act.asym:-act.asym));
   double w=s(-34,-53,v)*s(-105,-80,v)*s(58.,31.,fabs(u+(right?1.:9.)));
   y+=amount*w;x+=.18*amount*w;
 }
 // Lower lid rises with a cheek smile. Leave the eyelash edge intact at rest.
 double cheek=s(48.,24.,abs(u))*s(-7.,23.,v)*s(73.,32.,v);
 y+=cheek*(3.24*act.joy-1.75*act.alarm)*(1.-act.blink);
 double irisR=side?(right?20.6:22.):(right?23.1:22.6);
 double gaze=s(irisR+10,irisR-1,hypot(a,b))*s(-24.,-14.,v)*s(25.,16.,v);
 x-=act.gazeX*gaze;y-=act.gazeY*gaze;
}
