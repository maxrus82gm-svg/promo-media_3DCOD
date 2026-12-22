#pragma once
// A separate oral cavity in the head's rest coordinates. Phonemes move the
// mandible and the two lips. Upper incisors stay attached to the skull.
namespace Speech {
struct Patch {P pos; double tilt,rx,ry,half,rise,thickness;};
constexpr Patch patches[]={
 {{571.,380.2},-.092,24.5,12.,18.8,12.9,1.},
 {{555.,428.},-.438,48.,17.3,32.45,16.8,1.28},
 {{573.5,469.0},-.407,46.,32.5,34.4,15.9,1.32},
 {{601.8,378.1},-.012,45.,36.,32.0,23.2,1.24}
};
double field(int n,P d){
 const auto &h=patches[n];
 // The corner of the smile is higher than the centre on pose B.
 if(n==2){
   // The sword drawing came with a clenched jaw. The neutral plate
   // includes the old teeth, both red lip rims and the nasolabial fold.
   P p=h.pos+rot(d,h.tilt);
   double mouth=sq((d.x-1.5)/h.rx)+sq((d.y-8.7)/h.ry);
   double under=sq((d.x-2.)/29.)+sq((d.y-28.)/14.);
   double cheek=sq((p.x-583.)/36.)+sq((p.y-448.-.26*(p.x-580.))/22.);
   double left=sq((p.x-547.)/14.)+sq((p.y-473.)/11.8);
   double tip=sq((p.x-539.)/20.)+sq((p.y-443.)/16.7);
   return max(min({mouth,under,cheek,left}),2.-tip);
 }
 if(n==3){
   // Inpaint both the original vowel and the bright cheek fold from
   // that expression together. Keep the nostrils above the upper border.
   double oval=sq((d.x-5.5)/h.rx)+sq((d.y-5.5)/(d.y<5.5?29.:33.));
   double cheek=sq((d.x-16.0)/19.)+sq((d.y+19.5)/17.7);
   double k=sat(.5+.5*(oval-cheek)/.35);
   double mouth=lerp(oval,cheek,k)-.35*k*(1.-k);
   double left=sq((d.x+24.)/14.)+sq((d.y+11.)/11.);
   return min(mouth,left);
 }
 return sq(d.x/h.rx)+sq((d.y+(n==1?4.*sq(d.x/38.):0.))/h.ry);
}
Col neutral[4][128][128];
void prepare(){
 // Continue cheek and chin tones behind the mouth so there can be just
 // one lip line even at full closure. Boundary samples stay fixed.
 for(int n=0;n<4;n++){
   auto h=patches[n];auto &tab=neutral[n];
   vector<pair<int,int>> fill;
   for(int j=0;j<128;j++)for(int i=0;i<128;i++){
     P d={i-64.,j-64.},p=h.pos+rot(d,h.tilt);
     auto &v=tab[j][i];v=sample(n,p.x,p.y);
     if(field(n,d)<1.07){
       fill.emplace_back(i,j);
       v={146,84,74};
     }
   }
   for(int k=0;k<142;k++)for(auto [i,j]:fill){
     auto &v=tab[j][i];
     v=mix(v,(tab[j-1][i]+tab[j+1][i]+tab[j][i+1]+tab[j][i-1])*.25,1.76);
   }
 }
}
Col ground(P d,int n){
 auto &a=neutral[n];
 double i=d.x+64,j=d.y+64;int x=i,y=j;
 auto upper=mix(a[y][x],a[y][x+1],i-x);
 auto lower=mix(a[y+1][x],a[y+1][x+1],i-x);
 return mix(upper,lower,j-y);
}
struct Shape {double half,opening,smile,skew,round,teeth,press,ha;};
Shape shape(int n){
 auto &h=patches[n];
 double ha=laughter(),open=clamp(vo.jaw,0.,1.20);
 double smile=clamp(cam.grin*.63+vo.smile*.31,0.,1.);
 double round=sat(vo.round),pressed=sat(vo.tuck);
 // Mouth corners anticipate vowels gently. They never scale with the
 // vertical displacement of the jaw. The three 'ha' beats have a hold.
 double half=h.half*(1.+.18*(vo.width-.94)+.124*smile-.225*round);
 half=lerp(half,22.65+.20*beat(25.05,.37),ha);
 double openY=h.rise*pow(sat((open-.038)/1.13),.86);
 openY=lerp(openY,14.45*pow(sat((open-.02)/1.18),.77),ha);
 if(n==2)openY*=.92;
 if(n==3)openY*=1.06;
 double rise=(n==0?2.7:n==1?3.65:n==2?3.45:1.25)*(1.-.49*round);
 double bow=rise*(.1+.88*smile)+1.05*ha;
 double asym=n==0?1.30*smile:n==1?1.13*smile:0.;
 if(n==2){
   // A held, slightly asymmetric smile even on a closed consonant.
   bow+=1.43*(1.-.46*round);
   asym=.98+.32*smile;
 }
 double show=n==0?2.1+1.3*smile+1.15*ha:n==1?3.5+.84*smile:n==2?3.52:3.5;
 return {half,openY,bow,asym,round,show,pressed,ha};
}
struct Section {double up,down,dental,top,base,body;};
Section profile(const Shape &m,double u,int n){
 double a=abs(u),h=patches[n].thickness;
 double cap=max(0.,1.-u*u);
 double body=pow(cap,.64);
 double corners=s(.45,1.,a);
 double centre=.34*h*G(u/.24)-.24*h*G((a-.32)/.29);
 double mid=centre*body-m.smile*(.51*u*u+.49*corners)-m.skew*u*(.37+.63*corners);
 double upper=mid-(.24-.092*m.ha)*m.opening*body-.52*m.ha*body;
 double lower=upper+m.opening*pow(cap,.61-.19*m.round);
 // A thin upper vermilion with a bow. Soft, fuller lower lip rolls in
 // on labiodental consonants. Both taper before they meet the cheeks.
 double crown=(3.0+1.48*G((a-.25)/.20)-.44*G(u/.13)+.65*m.round)*h*pow(cap,.82);
 double lowerLip=(5.23+.76*m.round-.8*m.ha)*h*(1.-.58*m.press)*pow(cap,.82);
 // Upper row disappears behind the lips. Its curvature and tooth widths
 // are specified in facial units, independent of the vowel opening.
 double toothY=m.teeth-2.38-.65*m.ha-(n==3?1.02:1.52)*sq(u*m.half/23.);
 return {upper,lower,toothY,upper-crown,lower+lowerLip,body};
}
Col shade(Col col,P p,int n,const Shape& m){
 auto h=patches[n];
 if(abs(p.x-h.pos.x)>64.||abs(p.y-h.pos.y)>59.)return col;
 P d=rot(p-h.pos,-h.tilt);
 double x=d.x,y=d.y;
 if(abs(x)>57||abs(y)>51)return col;
 double neutralMask=s(1.06,.86,field(n,d));
 double grain=.53*sin(p.x*3.+sin(p.y*4.1))+.56*sin(p.y*4.+p.x*3.3);
 auto skin=mix(col,ground(d,n)+Col{1.,.7,.6}*grain,neutralMask);
 if(n==2){
   // Stays anchored to the mid-face when the eyes are shut. No shadow
   // from the previous lip should read as a second jaw under this one.
   double skinWeight=s(1.12,.59,field(2,d));
   double chin=G((x-1.)/23.)*G((y-29.)/10.);
   double inside=G((x+7.)/13.)*G((y+9.)/9.);
   double ridge=G((x-3.5)/3.0)*G((y+8.)/6.3);
   skin=skin+(Col{16.,9.,7.}*chin+Col{6.,4.,3.}*inside+Col{7.,4.,3.}*ridge)*skinWeight;
   skin=skin*(1.-.058*G((x+1.)/3.4)*G((y+10.)/5.2)*skinWeight);
   double beneath=m.opening*.53;
   skin=skin*(1.-.100*G((x-2.)/15.5)*G((y-13.-beneath)/4.4)*skinWeight);
 }
 if(n==3){
   double wing=G((p.x-601.+.57*(p.y-346.))/2.3)*G((p.y-346.)/3.7);
   double pit=G((p.x-594.+.28*(p.y-356.))/3.5)*G((p.y-358.)/6.);
   double shade=G((p.x-595.)/15.)*G((p.y-351.)/4.);
   skin=skin*(1.-.219*wing-.062*pit-.074*shade);
   skin=skin+Col{10.,6.,4.}*(G((p.x-589.)/3.6)*G((p.y-359.)/4.6));
 }
 double u=x/m.half,a=abs(u),v=clamp(u,-1.,1.);
 auto z=profile(m,v,n);
 double dx=abs(x)-m.half;
 double mask=s(1.02,-.91,dx);
 // Recess at the mouth corner, short folds into the cheeks, lip shadow.
 double corner=G((dx-.05)/2.6)*G((y-z.up+.45)/1.48);
 double furrow=G((dx-1.3)/3.5)*G((y-z.up+.49*dx)/1.15);
 double dim=.22*corner+.11*furrow*s(-.4,2.,m.smile);
 skin=skin*(1.-dim-.115*G((y-z.base-.6)/2.25)*z.body*G(u/.68));
 if(dx>=.85)return skin;
 double height=max(.001,z.down-z.up);
 double rel=(y-z.up)/height;
 double inner=s(z.up-.38,z.up+.45,y)*s(z.down+.49,z.down-.52,y)*s(0.,.85,height);
 Col lipBase=mix({123,55,54},skin,.32);
 double high=s(z.top-.83,z.top+.62,y)*s(z.up+.72,z.up-.53,y);
 double low=s(z.down-.57,z.down+.63,y)*s(z.base+1.10,z.base-1.10,y);
 double r=sat((y-z.top)/max(.1,z.up-z.top));
 double q=sat((y-z.down)/max(.1,z.base-z.down));
 double spec=G((q-.53)/.18)*G((u-.02)/.41);
 double crease=sin(48*u+1.9*q)+.50*cos(105*u-1.1*q+2.*sin(8.*u));
 Col lipUp=mix(lipBase,{82,30,34},.30+.47*r);
 lipUp=lipUp+Col{21.,13.,12.}*(G((r-.07)/.27)*G((a-.28)/.35));
 Col lipLo=mix(skin,{179,82,82},.59)+Col{32,22,18}*(spec*(.81+.19*sin(u*27)));
 lipLo=lipLo*(.94+.096*G((q-.47)/.32)-.19*a-.075*G(q/.16)+.018*crease);
 if(n==2){
   lipUp=mix(lipUp,Col{161,74,75}*(1.-.38*r),.31);
   lipLo=lipLo+Col{8,5,5}*G(u/.62);
 }
 Col tone=mix(skin,lipUp,.78*high*mask);
 tone=mix(tone,lipLo,.91*low*mask);
 if(inner>.001){
   double side=s(.50,1.,a);
   double h0=height;
   Col cavity=mix({32,8,14},{78,15,26},sat(.86*rel))*(1.-.52*side);
   double tongueLine=z.down-h0*(.25+.08*G((u+.05)/.31))*s(3.6,12.,h0);
   double tongue=s(tongueLine-.7,tongueLine+1.25,y)*s(.93,.42,a)*s(4.3,9.,h0);
   double pad=G((y-tongueLine-1.1)/2.8);
   cavity=mix(cavity,Col{128,33,51}+Col{49,29,22}*(pad*(.86-.15*G(u/.12))),tongue*.91);
   // Incisors have a fixed pitch, a shallow scallop and a soft contact shadow.
   double pitch=h.thickness*5.30;
   double norm=x/pitch;
   double valley=G((frac(norm+.5)-.5)/.087);
   double edge=z.dental-.19*valley;
   double tooth=s(edge+.53,edge-.41,y)*s(.94,.61,a)*s(2.2,5.6,h0)*(1.-.83*m.round);
   double enamelLight=.64+.35*s(.0,2.,y-z.up);
   Col enamel=mix({250,215,196},{167,103,92},.59*pow(a,1.65));
   enamel=enamel*((n==3?.89:1.)*enamelLight*(1.-.073*valley-.15*side));
   cavity=mix(cavity,enamel,tooth);
   if(n>=2){
     double edge2=z.down-(n==2?1.75:1.65)*z.body;
     double enamel2=s(edge2-.51,edge2+.49,y)*s(.86,.62,a)*s(5.,10.,h0);
     cavity=mix(cavity,Col{174,124,109}*(1.-.11*valley-.5*a*a),enamel2*.78);
   }
   tone=mix(tone,cavity,inner*mask);
 }
 double stroke=.81+.19*m.ha;
 double line=G((y-z.up)/(stroke*h.thickness));
 double ink=.79-.42*s(.7,4.,height);
 tone=mix(tone,{46,10,15},line*mask*ink);
 tone=mix(tone,{73,18,23},G((y-z.down)/.86)*.32*mask);
 return tone;
}
}
