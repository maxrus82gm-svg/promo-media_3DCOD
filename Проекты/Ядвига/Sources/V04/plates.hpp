// V04. Rest-space silhouette for the pointing view. No animated coordinate
// ever samples a blue ribbon. The background lives in screen coordinates.
extern "C" {
void cairo_curve_to(ptr,double,double,double,double,double,double);
void cairo_close_path(ptr);
void cairo_set_fill_rule(ptr,int);
void cairo_rotate(ptr,double);
void cairo_scale(ptr,double,double);
}
using Frame=b[H][W][4];
Frame bands,actor,lettering,backdrop;
static b shape[N][N][4];
void begin_layer(b* data,int w,int h,ptr& surface){
 surface=cairo_image_surface_create_for_data(data,0,w,h,w*4);
 cr=cairo_create(surface);cairo_set_line_cap(cr,1);
}
void finish_layer(ptr surface){
 cairo_surface_flush(surface);cairo_destroy(cr);cairo_surface_destroy(surface);
}
void cutPoint(){
 ptr sf;begin_layer(&shape[0][0][0],N,N,sf);
 auto M=[](double x,double y){cairo_move_to(cr,x,y);};
 auto C=[](double a,double b,double c,double d,double e,double f){cairo_curve_to(cr,a,b,c,d,e,f);};
 auto L=[](double x,double y){cairo_line_to(cr,x,y);};
 // Hair, gap behind the neck, upper arm and hand.
 M(277,277);C(253,191,318,58,440,38);C(470,33,507,34,523,55);
 C(567,42,611,89,639,149);C(653,178,681,239,647,279);
 C(656,311,699,339,687,385);L(676,395);C(683,385,697,383,706,362);
 C(720,342,736,335,753,331);C(780,320,811,287,833,275);
 C(847,266,854,280,845,292);C(837,304,824,311,813,323);
 C(825,318,831,326,832,335);C(843,338,849,345,847,356);
 C(860,360,853,393,839,397);C(828,404,821,401,817,400);
 C(810,404,799,409,790,403);C(787,413,774,424,761,429);
 C(734,468,697,491,661,516);L(646,548);L(638,578);
 C(620,621,592,674,591,721);C(608,739,609,761,624,784);
 C(645,817,660,873,662,906);L(317,906);C(316,865,325,824,337,805);
 C(312,800,307,781,299,755);C(283,727,267,703,288,657);
 C(292,650,306,642,317,627);L(343,586);L(366,541);
 // The hanging curls at the shoulder.
 C(343,549,311,552,296,528);C(271,527,260,475,286,443);
 L(307,416);C(268,402,236,354,253,319);C(258,302,276,294,277,277);
 cairo_close_path(cr);
 M(364,690);L(397,652);C(403,667,409,702,400,722);
 C(390,723,378,734,373,734);C(368,722,370,698,364,690);cairo_close_path(cr);
 cairo_set_fill_rule(cr,1);color(0xffffff,1.);cairo_fill(cr);finish_layer(sf);
 // Filter the matte only, before any joint motion. Keep small highlights and
 // remove the old white sticker rim and cyan fragments in the hair fringe.
 for(int y=0;y<N;y++)for(int x=0;x<N;x++){
  if(shape[y][x][3]==0){maskB[y][x]=0;continue;}
  double k=0;for(int j=-1;j<=1;j++)for(int i=-1;i<=1;i++)
   k+=shape[y+j][x+i][3]*(j==0?2:1)*(i==0?2:1);
  double cov=k/4080.;
  Col q=point[y][x];double light=min({q.r,q.g,q.b});
  bool curls=(x<372&&y<519)||(y<152)||(y<275&&(x<333||x>635))||(x>619&&x<693&&y<387);
  double edge=curls?s(250.,210.,light)*s(15.,-3.,q.b-q.r):1.;
  if(curls && y>321 && x>640 && y>390-.5*(x-665))edge=1;
  if(y>276&&y<510&&x<368 && q.b>q.r+12)edge=0;
  if(y>483&&y<551&&x<367&&q.r>210&&q.g>204&&q.b>190)edge*=s(241.,200.,q.b);
  if(x>708&&y<408 && q.r>q.b+9)edge=s(251.,202.,q.b);
  if(cov<.99)edge*=s(250.,204.,light);
  maskB[y][x]=cov*edge;
 }
}
// Draw the ribbon once. All 108 frames in view B use these exact samples.
struct XY{double x,y;};
XY ribbon(double u,bool loose){
 if(loose){
   double a=1-u;
   return {527*a*a*a+3*a*a*u*76+3*a*u*u*26+u*u*u*467,
           539*a*a*a+3*a*a*u*569+3*a*u*u*789+u*u*u*823};
 }
 double w=2*pi*u;
 return {525+414*cos(w)+6*sin(2*w),379+177*sin(w)-44*cos(w)+11*sin(2*w)-9*cos(2*w)};
}
double bandWidth(double u,bool loose){
 if(loose)return (.55+.20*sin(pi*u))*s(1.,.60,u);
 return .55+.45*abs(sin(2*pi*u));
}
void drawBand(bool loose){
 auto pt=[=](double u,double off){
  XY p=ribbon(u,loose),d=ribbon(u+.00005,loose);
  double angle=atan2(d.y-p.y,d.x-p.x),r=off*bandWidth(u,loose);
  return XY{p.x-r*sin(angle),p.y+r*cos(angle)};
 };
 auto path=[&](double off,double width,int col,double alpha){
    for(int j=0;j<28;j++){
     double f=(j+.5)/28;
     color(col,alpha*(loose?s(1.,.59,f):(.87+.12*sin(4*pi*f-.7))));
     cairo_set_line_width(cr,width*bandWidth(f,loose));
     for(int i=0;i<=24;i++){
      XY p=pt((j+i/24.)/28.,off);
      if(i)cairo_line_to(cr,p.x,p.y);else cairo_move_to(cr,p.x,p.y);
     }
     cairo_stroke(cr);
    }
 };
 path(0,66,0x5deaff,.055);path(-1,49,0x1fc9fd,.08);
 path(0,36,0x36c7ff,.12);path(3,16,0x009dff,.30);
 path(-17,3,0x4acfff,.57);path(-9,4,0x06b7f8,.40);
 path(16,2.5,0x0dbbf6,.58);path(12,1.45,0xedffff,.98);
 path(21,1.1,0x43d5ff,.74);path(-13,1.3,0xfbffff,.89);
 int count=loose?149:277;
 for(int i=0;i<count;i++){
   double f=(i+.5)/count; XY p=pt(f,3),q=pt(f+.00008,3);
   double a=atan2(q.y-p.y,q.x-p.x),k=bandWidth(f,loose);
   if(k<.15)continue;
   double scale=.58+.38*abs(cos(a));
   bool bit=(i*14113%43)>22;
   if(i%17!=0){
    cairo_save(cr);cairo_translate(cr,p.x,p.y);cairo_rotate(cr,a);cairo_scale(cr,scale,k);
    if(bit){ln(0,-5,0,4.8,1.3,0xf2ffff,.85);ln(-1.9,-3.3,0,-5,1.,0xeeffff,.77);}
    else{color(0xeeffff,.72);cairo_set_line_width(cr,1.24);cairo_move_to(cr,-2.1,-4);
     cairo_line_to(cr,2.1,-4);cairo_line_to(cr,2.1,4.6);cairo_line_to(cr,-2.1,4.6);
     cairo_close_path(cr);cairo_stroke(cr);}
    cairo_restore(cr);
   }
   if(i%5==0){XY d=pt(f,-31-(i*101%32));dot(d.x,d.y,1.2+(i*3%7)*.27,0x3fcfff,.66);}
   if(i%23==8){XY d=pt(f,-17);dot(d.x,d.y,6.1,0x02beff,.17);dot(d.x,d.y,2.95,0xffffff,.95);}
 }
}
// Seal only the enclosed gaps in reflective armour. The background between
// the torso and arm remains connected to the exterior of the image.
void cutFront(){
 static bool outside[N][N];
 vector<int> queue{0};outside[0][0]=true;
 for(int y=0;y<N;y++)for(int x=0;x<N;x++){
  Col q=photo[y][x];
  if(y>804&&x>620&&x<735){
   double left=632.+.536*abs(y-907.);
   double right=686.6+.251*(y-805.);
   alpha0[y][x]*=1.-s(left-2.,left+1.,x)*s(right+2,right-1,x);
  }
  if(x>315&&y<640){
   double d=min({q.r,q.g,q.b});
   double ink=max(s(239.,211.,d),s(9.,33.,q.r-q.b));
   if(x<401||x>670||y<222)alpha0[y][x]=min<double>(alpha0[y][x],ink);
  }
 }
 for(size_t n=0;n<queue.size();n++){
  int i=queue[n]%N,j=queue[n]/N;
  for(int k=0;k<4;k++){
   int x=i+(k==1)-(k==0),y=j+(k==3)-(k==2);
   if(x<0||x>=N||y<0||y>=N||outside[y][x]||alpha0[y][x]>.62)continue;
   outside[y][x]=true;queue.push_back(y*N+x);
  }
 }
 for(int y=490;y<950;y++)for(int x=118;x<850;x++)
   if(!outside[y][x]&&(y>656||(x>443&&x<732))){
    if(y>804&&x>620&&x<735){
     double left=632.+.536*abs(y-907.),right=686.6+.251*(y-805.);
     if(x>=left-2&&x<=right+2)continue;
    }
    alpha0[y][x]=1;
   }
}
void buildPlates(){
 cutFront();cutPoint();ptr sf;begin_layer(&bands[0][0][0],W,H,sf);
 cairo_translate(cr,514.-1.217*506.,349.-1.217*279.);cairo_scale(cr,1.217,1.217);
 drawBand(true);drawBand(false);finish_layer(sf);
}
inline void rgba(b *out,Col c,double a){
 out[0]=clamp(c.b*a+.5,0.,255.);out[1]=clamp(c.g*a+.5,0.,255.);
 out[2]=clamp(c.r*a+.5,0.,255.);out[3]=clamp(a*255+.5,0.,255.);
}
inline void over(b *dst,b *src){
 if(!src[3])return;
 for(int k=0;k<3;k++)dst[k]=min(255,src[k]+(dst[k]*(255-src[3])+127)/255);
}
void flatten(){
 #pragma omp parallel for num_threads(6)
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
   auto p=pixels[j][i];memcpy(p,backdrop[j][i],4);
   if(side)over(p,bands[j][i]);over(p,actor[j][i]);over(p,lettering[j][i]);
 }
}
void straighten(Frame& f){
 #pragma omp parallel for num_threads(6)
 for(int j=0;j<H;j++)for(int i=0;i<W;i++){
   auto p=f[j][i];if(p[3]&&p[3]<255)
    for(int c=0;c<3;c++)p[c]=min(255,(p[c]*255+p[3]/2)/p[3]);
 }
}
