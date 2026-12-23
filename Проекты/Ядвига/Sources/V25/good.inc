// V04's head/neck and lip rig. Split out the near forearm at the elbow.
// The cuff rotates with the sleeve. Only the hand interpolates about the wrist.
static Speech takes[960];
extern "C" void good_setup(){
 setup();cutFront();rigInit();side=false;tex=photo;
 FILE *f=fopen("controls.dat","r");if(!f)exit(84);
 for(auto &a:takes)if(fscanf(f,"%lf%lf%lf%lf%lf%lf",&a.open,&a.width,&a.round,&a.tuck,&a.smile,&a.amp)!=6)exit(85);
 fclose(f);
}
inline double sleeve(double x,double y){
 double rim=304.+12.*s(716.,765.,y);
 return s(rim+5,rim-3,x)*s(873,812,y)*s(435,454,y);
}
extern "C" void good(unsigned char*dst,int f){
 t=f/24.;sp=takes[f];act={};
 double look=gate(15.94,16.24,21.08,21.65)+gate(26.32,26.57,32.36,33.45)+gate(34.08,34.42,36.29,37.14);
 double see=gate(14.12,14.48,15.76,16.10);
 double thanks=gate(23.82,24.76,25.68,26.79);
 double wave=gate(37.05,37.81,39.67,40.47);
 double rise=gate(9.3,10.3,10.71,11.81);
 double smile=gate(19.6,20.65,23.22,24.47)+s(26.41,27.04,t);
 act.jaw=sp.open-.70;act.gazeX=-5.67*look-5.2*see+.47*sin(t*2.37);
 act.gazeY=5*see+look*(.34+3.3*gate(34,34.49,36.32,36.73))+.49*cos(3*t);
 act.arch=6.1*bump(15,.28)+5.1*bump(16.7,.35)+2.8*bump(19.0,.59)+3*bump(22.71,.52)+2.1*bump(25.26,.4)+2.9*smile+4.6*wave;
 act.asym=1.7*sin(t*2)+2.4*see;act.faceTurn=-3.4*look-3*see;
 act.joy=.83*smile+.29*wave;act.drift=-5*look+1.2*sin(2.37*t);
 act.nod=3.3*see+3.1*bump(20.68,.19)-1.5*bump(20.94,.24)+3.9*bump(23.15,.29)+3.1*bump(25.04,.3)+2.7*bump(32.36,.26)+2.7*bump(38.71,.31);
 for(double k:{10.14,11.45,14.62,16.07,17.65,19.7,21.63,23.41,25.33,27.1,28.51,31.7,33.93,35.19,37.32,39.4})
    act.blink=max(act.blink,s(k-.088,k-.007,t)*s(k+.146,k+.025,t));
 auto tilt=[](double q){return .029*sin(2.02*q)-.059*s(16.19,16.64,q)*s(21.77,21.25,q)+.046*s(22.1,23.12,q)*s(24.3,23.34,q)+.043*sin(3*q)*s(37,37.88,q);};
 act.theta=tilt(t);act.drag=tilt(t-.172)-act.theta;
 double lean=-.021*look+.012*sin(t*1.84)+.018*wave;
 double size=1.245+.165*rise+.084*gate(14.42,14.97,16.6,17.45);
 double center=1396+6*sin(t*2.1)-200*rise-66*gate(14.38,14.96,16.4,17.54);
 double leave=gate(26.8,28.18,32.17,33.64);
 center+=963*leave-23*bump(26.78,.21)-21*bump(33.66,.22);
 double eyeline=445+3*sin(t*2.7)+5*see+27*rise+9*sin(leave*5*pi);
 double turn=-.19-.56*s(10.49,11.73,t)+.81*see+2.5*thanks+.44*gate(18.97,19.63,20.34,22.1)+.31*gate(21.65,22.7,23.64,24.39)+.52*gate(26.4,26.85,27.08,27.7)+.49*gate(32.15,33.51,37.12,37.73)+.84*wave+.058*sin(3.6*t)+.092*sin(t*8.9)*wave;
 double bend=.12*sin(t*2.5)+.21*sin(t*8.9-.66)*wave-.21*thanks;
 #pragma omp parallel for schedule(dynamic,12)
 for(int j=0;j<H;j++)for(int i=max(0,int(center-size*765));i<W;i++){
    double x=540+(i-center)/size,y=404+(j-eyeline)/size;
    rotate(x,y,564,839,lean);
    Col c{};double alpha=0;
    double dx=x,dy=y;
    if(x>1&&x<964&&y>1&&y<961){
       double co=1-sleeve(x,y);
       if(x<308&&y<459)co=0;
       if(x>310&&y<690)skull(x,y);
       if(x>2&&x<987&&y>1&&y<959&&co>0){
           alpha=sample(alpha0,x,y)*co;
           if(alpha>.0001){
              bool face=x>346&&x<719&&y>205&&y<616;
              double a=x,bb=y;
              if(face){articulate(x,y);a=x;bb=y;eyes(x,y,x>535);}
              Col q=lookup(x,y);
              if(face){
                 if(y>452&&y<565)q=lips(x,y,q);
                 if(act.blink>.005)eyelid(q,a,bb,a>535,act.blink);
              }
              c=q*alpha;
           }
       }
    }
    // A shaded elbow cap stays fixed under the two segments and closes the hinge.
    double ex=(dx-274)/48.,ey=(dy-817)/51.,r=ex*ex+ey*ey;
    if(r<1.08){
       double f=s(1.06,.88,r);
       Col joint=mix({51,68,110},{176,194,222},.17+.83*G((ex+.27)/.84)*G((ey+.28)/.73));
       c=c+joint*(f*(1-alpha));alpha+=f*(1-alpha);
    }
    x=dx;y=dy;
    rotate(x,y,273,825,turn);
    rotate(x,y,221,662,bend*s(684,625,y));
    // Pronation about the long axis of the right wrist. Draw the dorsal
    // surface on contact, retaining the same five hinges and a stable cuff.
    double pronate=pi*s(.035,.91,thanks);
    double mid=221-.157*max(0.,661-y),cs=cos(pronate),sn=sin(pronate);
    bool dorsal=cs<0;
    double weight=s(658,602,y);
    double k=sqrt(cs*cs+.18*sn*sn);
    double local=(x-mid)/(1-weight+weight*k);
    if(y<651) x=mid+(dorsal?-1:1)*local;
    if(x>50&&x<326&&y>440&&y<899){
       double a=sample(alpha0,x,y)*sleeve(x,y);
       Col q=lookup(x,y);
       if(y<500)a*=s(2,18,q.r-q.b);
       if(y<652){
          if(dorsal){
             Col skin=mix({179,97,68},{251,188,144},.2+.8*G((local+12)/66.)*G((y-554)/149.));
             q=mix(q,skin,.68*s(653,633,y));
             for(auto p:{XY{127,550},XY{151,505},XY{174,482},XY{211,477},XY{268,535}}){
                 double nail=sq((x-p.x)/6.)+sq((y-p.y)/8.);
                 q=mix(q,{255,209,183},.64*s(1.18,.67,nail));
             }
          }
          q=q*(1-.16*sn*sn*weight);
       }
       c=c*(1-a)+q*a;alpha+=a*(1-alpha);
    }
    if(alpha>0.004){
       auto p=dst+4*(i+W*j);
       c=c*(1/alpha);
       p[0]=clamp(c.r+.5f,0.f,255.f);p[1]=clamp(c.g+.5f,0.f,255.f);
       p[2]=clamp(c.b+.5f,0.f,255.f);p[3]=clamp(alpha*255+.5,0.,255.);
    }
 }
}
}
