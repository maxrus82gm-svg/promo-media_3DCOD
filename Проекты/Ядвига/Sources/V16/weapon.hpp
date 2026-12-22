#pragma once
// One grip transform is shared by the blade, its heat field, and the flash.
// Weapon local +X points from the crossguard to the tip. The hilt drives both hands.
constexpr double weaponAngle=Grasp::bladeAngle;
constexpr double bladeLength=546.;
P swordOrigin(){return cam.map(joint(2));}
P swordPos(P p){return swordOrigin()+rot(p,cam.roll+cam.swing+weaponAngle)*cam.scale;}
void weaponSpace(){
 P o=swordOrigin();
 save(o.x,o.y,cam.roll+cam.swing+weaponAngle,cam.scale);
}
double bladeWidth(double x){
 return x<87?29.+3.*s(30.,85.,x):x<440?32.-12.*(x-87)/353.:20.*sat((bladeLength-x)/106.);
}
void facet(initializer_list<P> pts,P a,P b,int c,int d,double alpha=1.){
 move(*pts.begin());for(auto q:pts)seg(q);cairo_close_path(cr);
 gradient(a,b,c,d,alpha);cairo_fill(cr);
}
void guardArm(int dir){
 save();cairo_scale(cr,1.,dir);
 // Swept gunmetal quillons with a bevel, a red illuminated groove and
 // an inset ferrule. The hands remain behind the central socket.
 poly({{-24,-1},{-24,26},{-15,52},{2,69},{18,83},{14,96},{40,87},{32,67},{14,49},{5,30},{9,8}},0x130f1d);
 facet({{-21,16},{-12,49},{6,69},{19,79},{17,92},{35,86},{27,69},{10,53},{-1,22}},
       {13,22},{17,94},0x322635,0x8994ae);
 facet({{-21,21},{-4,37},{8,57},{22,71},{34,86},{19,80},{3,68},{-14,49}},
       {-16,46},{22,73},0x100c19,0x332035);
 facet({{-7,22},{3,22},{13,47},{31,66},{39,85},{27,70},{7,54}},
       {9,26},{14,70},0xff885f,0x7e313f);
 poly({{15,95},{18,79},{25,83},{36,85}},0x373546);
 line({-15,48},{3,68},1.8,0xb0b6cb,.77);line({3,68},{18,80},1.65,0xd4d6df,.86);
 line({18,80},{16,93},1.65,0x88768a);
 move({-9,23});seg({-1,48});seg({22,71});stroke(4.,0x300817,.94);
 move({-9,23});seg({-1,48});seg({22,71});stroke(1.42,0xff4032,.95);
 line({17,88},{29,86},1.2,0x070c19);
 for(int i=0;i<3;i++)line({2.+i*2.,35.+i*4.},{6.+i*2.,34.+i*4.},1.3,0x291822,.85);
 restore();
}
void bladeMetal(){
 if(cam.id!=2)return;
 bind(hero);weaponSpace();
 // Faceted core. Outside bevels remain legible when the fire track is off.
 poly({{0,-28},{88,-34},{439,-22},{548,0},{439,22},{88,34},{0,28}},0x431123);
 for(int side:{-1,1}){
   save();cairo_scale(cr,1,side);
   facet({{0,0},{6,30},{87,32},{440,20},{546,0}},
     {23,0},{473,23},side>0?0xb31217:0x590522,0xff4023);
   facet({{15,22},{96,25},{441,14},{544,0},{439,21},{87,33},{15,29}},
     {19,10},{381,12},0xff4f25,0xffbf75);
   poly({{52,27},{416,17},{537,1},{439,21},{88,33}},0xffd9a2,.55);
   line({86,32},{440,20},1.24,0xfff1be,.98);line({440,20},{545,0},1.6,0xffe6a3);
   poly({{24,15},{89,20},{430,10},{521,1},{403,11},{111,16}},0xff663f,.8);
   facet({{9,1},{73,23},{96,26},{145,24},{93,18},{19,2}}, {23,4},{123,23},0x351322,0xa0433b);
   line({55,12},{91,18},1.3,0xffbf7c);
   for(int j=0;j<13;j++){
     double x=117+j*21.,y=bladeWidth(x)*.51;
     double p=.2+.7*G((frac(t*1.7-j/13.)-.5)/.23);
     line({x,4.5},{x+12,y},1.25,0xffdb91,p);line({x+12,y},{x+19,y-.5},1.1,0xffb858,p);
   }
   restore();
 }
 poly({{1,0},{67,-6},{446,-2},{536,0},{446,2},{67,6}},0xff8b41);
 poly({{1,0},{78,-2.1},{540,0},{78,2.1}},0xfff9c7);
 // Heat travels along the fuller during the swing.
 for(int i=0;i<3;i++){
   double u=frac(t*1.3+i/3.);
   glow(58+450*u,0,65.,0xff8f31,.49*sin(pi*u),.23);
 }
 // Collar of the hilt, partially covered by the heavy guard.
 facet({{-44,-14},{-39,-18},{-7,-18},{-7,18},{-39,18},{-44,14}},
       {-26,-18},{-26,18},0x68444d,0x190f1c);
 line({-41.,-13.},{-41.,14.},1.9,0xb88f82,.73);
 guardArm(-1);guardArm(1);
 poly({{-41,-14},{-28,-28},{6,-36},{59,0},{6,36},{-28,28},{-41,14}},0x1b0e1b);
 facet({{-41,-14},{-28,-28},{6,-36},{55,0},{7,-22},{-29,-16}}, {-36,-16},{33,-31},0x435270,0xff836b);
 facet({{-41,14},{-28,28},{6,36},{55,0},{7,22},{-29,16}}, {-43,9},{32,27},0x171624,0x9a9bb4);
 facet({{-30,-15},{7,-26},{52,0},{7,26},{-30,15}},{7,-25},{9,26},0x7a4852,0x13101d);
 poly({{-30,0},{3,-22},{41,0},{3,22}},0x0d0c18);
 poly({{-18,0},{4,-15},{30,0},{4,15}},0xd91529);
 poly({{-17,0},{4,-15},{29,0},{2,-5}},0xff7962);
 poly({{-17,0},{3,7},{30,0},{4,15}},0x890722);
 poly({{-10,0},{5,-6},{19,0},{5,6}},0xffb75e);
 glow(4,0,46,0xff122c,.63);dot({4,0},2.9,0xfff7d2);
 for(int side:{-1,1}){
   line({-22,side*23.},{6,side*33.},1.3,0xb8bdce,.81);
   line({6,side*33.},{53,0},1.6,0xffc8a1,.9);
   dot({-18,side*18.},2.,0x23111a);dot({-18,side*18.},.9,0xb8bbc4);
 }
 restore();done();
}
