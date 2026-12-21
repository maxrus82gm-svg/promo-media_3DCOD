// Expression controls, normalised along a jaw axis for each of the two views.
struct Speech {double open,width,round,tuck,smile,amp;};
struct Acting {double gazeX,gazeY,arch,asym,blink,nod,theta,raise,breath,bodyx,hand,forearm,alarm,faceTurn;} act;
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
 double gesture=gate(1.05,1.14,1.39,1.50)+gate(6.64,6.78,7.26,7.45)+gate(8.10,8.20,8.43,8.57)+gate(14.37,14.49,14.96,15.10);
 act.gazeX=gesture*(side?4.9:-4.5)+.87*sin(2.31*t)+.6*sin(4.54*t)+2.6*bump(19.14,.135);
 act.gazeY=-gesture*2.1+.65*cos(2.33*t)+2*bump(3.50,.22)-1.6*bump(4.48,.29)+alert*(-1.65+1.55*cos(32*t));
 act.blink=0;
 for(double b:{1.34,3.56,5.32,7.30,9.84,11.27,12.78,15.57,17.83,19.12}){
  act.blink=max(act.blink,s(b-.092,b-.007,t)*s(b+.145,b+.022,t));
 }
 act.arch=1.2*sin(3*t)+6*bump(.65,.33)+3*bump(1.7,.26)+2.5*bump(2.5,.34)
          +6*bump(4.71,.42)+3*bump(5.99,.21)+3*bump(6.86,.26)+5*bump(8.16,.27)
          +3*bump(9.31,.32)+5*bump(10.78,.32)+4*bump(11.69,.4)+3.4*bump(13.52,.33)
          +2.5*bump(14.94,.27)+3*bump(16.09,.43)+5*bump(17.17,.45)+alert*8;
 act.asym=1.8*sin(2.44*t)+3*bump(7.68,.52)-3.6*bump(11.15,.52)+3.8*alert;
 act.nod=1.1*sin(3.25*t)+4.8*bump(.99,.16)-3.1*bump(1.74,.21)+4*bump(2.64,.19)
        +3.6*bump(4.11,.19)+5*bump(4.94,.15)+4*bump(6.70,.16)+3*bump(8.7,.2)
        +4*bump(9.53,.21)+3*bump(10.63,.15)+5.2*bump(11.87,.21)+4*bump(13.50,.16)
        -2.7*bump(15.10,.22)+4*bump(16.26,.13)+3.6*bump(17.66,.19)-3.4*alert;
 act.theta=.019*sin(2.18*t-.5)-.028*cos(.68*t)
        +.063*gate(.67,1.56,2.15,3.38)-.035*bump(4.86,.39)+.065*gate(5.4,6.56,7.4,8.10)
        -.028*bump(9.41,.37)+.094*gate(10.3,11.24,11.70,12.87)+.05*bump(14.13,.65)
        +.07*bump(16.86,.8)-.062*alert;
 act.breath=3.5*sin(2.59*t+.62)+3*bump(3.44,.5)+3.6*bump(12.91,.3)+1.15*sp.amp;
 act.raise=2.75*sin(t*1.92)+act.breath;
 act.bodyx=4.3*sin(1.32*t-.5)-5.4*sin(.84*t);
 act.hand=.218*sin(2*pi*1.34*t-.8)*gate(-.10,.30,1.59,2.12)+.03*sin(2.98*t)-.07*s(2.5,3.12,t)+.15*bump(4.76,.63)+.13*bump(11.62,.60)+.13*bump(15.55,.55)-.047*alert;
 act.forearm=.034*sin(2.22*t+.56)-.045*gate(2.52,3.6,4.34,5.31)+.054*bump(10.86,.64)+.10*bump(13.86,.7)+.044*bump(16.73,.49);
 act.faceTurn=1.7*sin(1.58*t)+gesture*(side?3.2:-2.05);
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
 double r=sp.round,sm=sp.smile;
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
 double irisR=side?(right?20.6:22.):(right?23.1:22.6);
 double gaze=s(irisR+6,irisR-3,hypot(a,b))*s(-24.,-14.,v)*s(25.,16.,v);
 x-=act.gazeX*gaze;y-=act.gazeY*gaze;
}
