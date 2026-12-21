// A single cut to the second portrait aligns both pairs of eyes.
b evil[998][998][3];
void open_red(){
 FILE*f=fopen("evil.rgb","rb");if(!f||fread(evil,1,sizeof(evil),f)!=sizeof(evil))exit(10);fclose(f);
}
void reveal(int frame){
 if(frame<452)return;
 double t0=s(18.79,19.59,t),recoil=1.-exp(-5.7*max(0.,t-19.37));
 double z=2.03-.32*recoil,originx=1348+7*sin(15*t)-20*recoil,originy=457+22*recoil;
 #pragma omp parallel for num_threads(6)
 for(int j=0;j<H;j++){
  double band=sin((j/33)*7.82+frame*6.42);
  double b2=sin((j/10)*1.123+frame*.45);
  double transition=s(19.32,19.49,t+.12*band+.036*b2);
  double r=max(transition,.42*bump(18.91,.053)*(band>.33)+.60*bump(19.11,.039)*(b2>-.31));
  for(int i=0;i<W;i++){
   b*p=pixels[j][i];Col curr={(float)p[2],(float)p[1],(float)p[0]};
   curr=curr*(1.-.28*t0);
   if(r<=0){pix(i,j,curr);continue;}
   double u=(i-originx)/z+561.5,v=(j-originy)/z+308.;
   double U=u,V=v;
   double scan=G((i-512)/580.)*G((j-560)/720.);
   double back=G((i-1341)/465.)*G((j-309)/430.);
   double stripe=sin(.043*j+.6*t);
   Col c={12,10,28};
   c=c+Col{72,5,11}*scan+Col{106,9,14}*back+Col{10,3,8}*(.65+.34*stripe);
   if(u>0&&u<995&&v>0&&v<995){
    int x=(int)u,y=(int)v;
    float dx=u-x,dy=v-y;
    auto grab=[](int xx,int yy){auto k=evil[yy][xx];return Col{(float)k[0],(float)k[1],(float)k[2]};};
    Col q=mix(mix(grab(x,y),grab(x+1,y),dx),mix(grab(x,y+1),grab(x+1,y+1),dx),dy);
    double red=max(0.f,q.r-max(q.g,q.b)),brightness=min(q.r,min(q.g,q.b));
    double a=s(247.,167.,brightness);
    // Remove the white field of the source while retaining the digital fragments.
    q=q+Col{.47,.04,.045}*red;
    double rim=s(73.,203.,brightness);
    q=mix(q,{255,35,57},.53*rim);
    if(u<470&&v>80&&v<667){
      double streak=G((j-232-fmod(t*552,718))/14.);
      q=q+Col{100,18,18}*streak;
    }
    c=mix(c,q,a);
    for(int k=0;k<2;k++){
     double d2=sq((U-(k?606:518))/22.)+sq((V-(k?301:317))/12.);
     if(d2<7)c=c+Col{114,6,15}*exp(-.67*d2);
    }
   }
   c=c+Col{23,3,2}*(.35*back+.25*scan)*(1.+sin(2*pi*j/5));
   pix(i,j,mix(curr,c,r));
  }
 }
}
