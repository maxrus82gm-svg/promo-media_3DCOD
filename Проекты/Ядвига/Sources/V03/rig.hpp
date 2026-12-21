// Rest-space attachment curves, in pixels of the original 1024x1024 plates.
// Take the most restrictive boundary wherever the shoulder overlaps the hair.
struct Knot { double x,y; };
constexpr Knot seamA[]={{0,633},{365,662},{408,643},{448,616},{496,606},{502,584},{516,573},
 {545,563},{565,579},{590,574},{625,550},{634,546},{671,555},{688,598},{725,606},{765,628},{815,678},{1024,682}};
constexpr Knot seamB[]={{0,549},{335,563},{373,526},{404,494},{447,472},{448,445},{467,432},
 {480,436},{495,441},{517,433},{544,412},{555,398},{579,404},{595,423},{621,413},{648,401},{670,390},{691,365},{715,333},{770,310},{1024,280}};
template<size_t n> double contour(const Knot (&a)[n],double x){
 int i=0;while(i<int(n)-2&&a[i+1].x<x)i++;
 return a[i].y+(a[i+1].y-a[i].y)*clamp1((x-a[i].x)/(a[i+1].x-a[i].x));
}
double seam[2][1026];
void rigInit(){
 for(int i=0;i<1026;i++){seam[0][i]=contour(seamA,i);seam[1][i]=contour(seamB,i);}
}
inline double atSeam(double x){
 int i=clamp((int)x,0,1023);
 return seam[side][i]+clamp1(x-i)*(seam[side][i+1]-seam[side][i]);
}
inline void skull(double &x,double &y){
 // A single constrained transform. The metal stays in rest space.
 double depth=atSeam(x)-y;
 if(depth<=0)return;
 double px=side?501.:582.,py=side?391.:535.;
 double wing=side?s(165.,287.,x)*s(718.,607.,x):s(310.,365.,x)*s(940.,836.,x);
 double temple=side?s(383.,475.,x)*s(630.,553.,x):s(464.,551.,x)*s(733.,636.,x);
 double neck=s(0.,side?43.:50.,depth);
 double hairLock=s(0.,side?102.:122.,depth);
 double w=wing*(temple*neck+(1.-temple)*hairLock);
 if(w<=0)return;
 double hair=(1-temple)*s(py-137.,py+65.,y);
 double angle=act.theta+act.drag*hair*.91;
 double shift=w*(act.drift*.74+hair*(act.drag*86.+.71*sin(2.41*t)));
 // The contact end of the neck is pinned even on the jaw extremes.
 double u=x-px,v=y-py;
 double sn=sin(angle),cs=cos(angle)-1.;
 x+=w*(cs*u+sn*v)-shift;
 y+=w*(cs*v-sn*u-act.nod);
}
inline void articulate(double &x,double &y){
 double clearance=atSeam(x)-y;
 if(clearance<=0.)return;
 double locked=s(0.,side?24.:29.,clearance);
 double turn=s(1.,.42,sq((x-(side?510.:540.))/155.)+sq((y-(side?280.:393.))/175.));
 x-=locked*act.faceTurn*turn;
 double jaw=s(1.,.23,sq((x-(side?530.:560.))/(side?90.:100.))+sq((y-(side?390.:536.))/(side?58.:67.)));
 double hinge=jaw*locked*act.jaw;
 y-=3.95*hinge;x-=.77*hinge;
}
