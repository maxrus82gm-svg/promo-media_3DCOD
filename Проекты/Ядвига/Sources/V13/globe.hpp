#pragma once
// Geographic silhouettes for the hologram, in longitude/latitude.
constexpr int MW=1440,MH=720;
static byte8 land[MH][MW];
void continent(initializer_list<P> chain){
 vector<P> verts(chain);vector<double> scan;
 for(int j=0;j<MH;j++){
  double lat=90.-(j+.5)*180/MH;scan.clear();
  P a=verts.back();for(P b:verts){
   if((a.y>lat)!=(b.y>lat))scan.push_back(lerp(a.x,b.x,(lat-a.y)/(b.y-a.y)));
   a=b;
  }
  sort(scan.begin(),scan.end());
  for(int k=1;k<int(scan.size());k+=2){
    int lo=(180+scan[k-1])*4,hi=(180+scan[k])*4;
    for(int i=max(0,lo);i<min(MW,hi);i++)land[j][i]=1;
  }
 }
}
void continents(){
 continent({{-17,14},{-16,22},{-9,29},{-5,36},{10,37},{12,33},{19,31},{22,33},{31,31},{34,27},{36,21},{43,11},{51,12},{49,6},{43,0},{40,-4},{40,-13},{34,-19},{36,-24},{31,-31},{20,-35},{15,-28},{12,-17},{13,-12},{11,-4},{9,3},{4,6},{-8,4},{-13,8}});
 continent({{-9,36},{-10,44},{-2,44},{-1,47},{-5,49},{5,51},{8,55},{10,58},{13,54},{21,55},{29,61},{22,60},{24,65},{19,64},{17,59},{12,55},{5,59},{6,63},{15,68},{27,72},{42,68},{39,65},{46,67},{61,69},{71,74},{82,72},{104,78},{113,74},{128,71},{136,72},{145,70},{163,69},{176,70},{180,65},{168,60},{161,61},{162,57},{156,50},{155,59},{144,59},{137,54},{140,49},{132,41},{128,40},{129,35},{126,34},{124,40},{120,38},{121,30},{118,25},{114,22},{108,22},{108,16},{106,10},{102,12},{100,15},{104,2},{99,7},{97,16},{91,23},{87,22},{83,18},{80,15},{77,8},{72,18},{68,24},{62,25},{57,25},{51,28},{56,24},{59,22},{54,17},{45,13},{41,17},{35,30},{31,36},{27,36},{31,41},{22,39},{22,36},{16,45},{13,45},{17,40},{16,38},{9,44},{6,43},{3,42},{0,39}});
 continent({{-6,50},{-3,54},{-6,58},{-2,59},{0,55},{2,51}});
 continent({{-10,52},{-6,55},{-6,51}});continent({{-24,64},{-20,67},{-13,66},{-16,63}});
 continent({{49,-12},{50,-18},{46,-26},{43,-23},{44,-17}});
 continent({{111,-21},{115,-20},{127,-13},{132,-11},{139,-17},{143,-10},{146,-18},{151,-24},{154,-29},{149,-38},{143,-39},{136,-34},{132,-32},{123,-34},{114,-35}});
 continent({{130,31},{135,36},{139,37},{142,45},{145,43},{141,36},{132,32}});
 continent({{94,6},{104,0},{105,-5},{112,-7},{115,-9},{107,-9},{101,-5}});
 continent({{109,6},{117,7},{118,0},{113,-5},{109,-2}});continent({{130,-1},{140,-3},{151,-9},{143,-9},{136,-6}});
 continent({{-168,66},{-161,70},{-140,69},{-133,70},{-120,69},{-119,73},{-110,71},{-90,73},{-93,64},{-84,55},{-75,61},{-59,53},{-65,47},{-71,43},{-76,38},{-82,31},{-80,25},{-84,29},{-91,29},{-97,24},{-93,19},{-87,21},{-83,14},{-78,9},{-85,10},{-91,15},{-102,18},{-110,24},{-116,30},{-124,41},{-124,48},{-131,54},{-142,60},{-156,59},{-164,56},{-155,63}});
 continent({{-81,8},{-69,12},{-59,8},{-50,0},{-35,-6},{-40,-19},{-49,-26},{-54,-35},{-63,-41},{-65,-49},{-69,-56},{-75,-47},{-73,-30},{-71,-18},{-80,-5}});
 continent({{-74,76},{-62,83},{-25,83},{-17,77},{-20,69},{-45,60},{-55,65},{-55,75}});
}
V globePoint(double lon,double lat,double yaw){
 double a=lat*pi/180.,b=(lon-yaw)*pi/180.;
 return V{sin(b)*cos(a),-sin(a),cos(b)*cos(a)}.rz(-.195);
}
void globe(){
 bool far=cut==11;
 double z=e(19.59,22.1),w=e(22.03,23.41);
 double r=far?390-72*progress:675-258*z;
 P o=far?P{492-54*w,486+35*w}:P{990+109*(1-z),628-106*z};
 double az=80.-(t-19.62)*23.6;
 glow(o.x,o.y,r*1.71,Aqua,.5-.36*w);
 glow(o.x,o.y,r*1.43,Scarlet,.25+.56*z);
 dot(o,r,0x040f23);glow(o.x-r*.54,o.y-r*.46,r*1.39,0x1f7bc9,.49);
 glow(o.x+r*.41,o.y+r*.29,r,0x770e31,.42);
 for(int j=0;j<51;j++){
   double a=1.-j*.0021;
   arc(o,r*a,r*.003,Aqua,.16*exp(-.112*j));
 }
 auto pr=[&](V q){return o+P{q.x,q.y}*r;};
 for(int h=0;h<2;h++)for(int j=-6;j<=6;j++){
    bool active=false;
    for(int i=0;i<=110;i++){
     double a=i/110.;
     V q=h?globePoint(-180+360*a,15.*j,az):globePoint(j*30.,-90+180*a,az);
     if(q.z<=0){active=false;continue;}
     if(!active)move(pr(q));else seg(pr(q));
     active=true;
    }
    stroke(1.,0x55c5ff,.25);
 }
 for(int j=-63;j<=67;j++){
  double lat=1.29*j;
  int count=round(300*cos(lat*pi/180.));
  for(int k=0;k<count;k++){
    double lon=-180.+k*360./count;
    V q=globePoint(lon,lat,az);if(q.z<0.)continue;
    int x=clamp(int((lon+180)*4),0,MW-1),y=clamp(int((90-lat)*4),0,MH-1);
    bool island=land[y][x];
    double dist=hypot((lon-50)*.78,lat-55.);
    double f=s(dist-12,dist+3,(t-19.64)*72.);
    P p=pr(q);
    if(!island){if(k%3==0)dot(p,1,0x0cbce8,.27*q.z);continue;}
    int c=blend(0x6fdfff,0xff2949,f);
    dot(p,(.35+.65*q.z)*r*(.004+.003*R(j*137+k)),c,.62+.38*R(j*113+k*3));
  }
 }
 static P cities[]={{57,55},{37,56},{91,58},{72,25},{30,30},{13,51},{105,31},{7,35},{124,37},{-4,50},{24,-31},{-15,18},{107,9},{-50,-17},{-72,40},{-46,0},{-85,29},{-78,-9}};
 for(int i=0;i<55;i++){
   int src=i<17?0:(i*13)%18,dst=i<17?i+1:(i*17+1)%18;if(src==dst)continue;
   double phase=t-(19.63+i*.041);
   if(phase<0)continue;
   V a=globePoint(cities[src].x,cities[src].y,az),b=globePoint(cities[dst].x,cities[dst].y,az);
   double show=s(0,.37,phase);bool active=false;
   for(int j=0;j<=40;j++){
    double v=j/40.*show;
    V q=(a*(1-v)+b*v).norm()*(1.+(.06+.24*R(i+552))*sin(pi*v));
    if(q.z<0&&q.x*q.x+q.y*q.y<1){active=false;continue;}
    P p=pr(q);
    if(!active)move(p);else seg(p);
    active=true;
   }
   stroke(i<17?2.6:1.52,i%3?0xff385a:0xffb19d,.71);
   double h=frac(phase*1.85);
   V q=(a*(1-h)+b*h).norm()*(1.+(.06+.24*R(i+552))*sin(pi*h));
   if(q.z>0)dot(pr(q),3.8,White,.93);
   if(b.z>0&&i<17){P p=pr(b);flare(p,40+79*G((phase-.38)/.105),Scarlet,.99);
     arc(p,6+24*frac(phase),1.5,Fire,1.-frac(phase));dot(p,3,White);}
 }
 arc(o,r,2,Ice,.93);
 for(int k=0;k<3;k++)orbit(o,r*(1.22+.08*k),-.32-.42*k,.21+k*.07,.52, k==0?Aqua:Scarlet, t*(k%2?-.48:.74));
 flare(o+rot({r,0},-1.13+t*.58),r*.41,Scarlet,1.);
 if(far)for(int k=0;k<4;k++)neon(o+rot({r,0},(k-1.5)*.39),cam.map({163.,243.+k*93.}),1.7,Scarlet,.83);
}
