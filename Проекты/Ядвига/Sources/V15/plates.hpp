#pragma once
// Source-space mattes. The masks cut along occlusions, never across a visible
// contour. Straight white from the reference sheet must not leak into shadows.
// All internal texture lookups use premultiplied RGBA, including subpixel edges.
struct Matted{
 Col col;double alpha=0;
 Matted operator+(Matted b)const{return {col+b.col,alpha+b.alpha};}
 Matted operator*(double f)const{return {col*f,alpha*f};}
 Matted over(Matted b)const{return *this+b*(1-alpha);}
 Pix pixel()const{return {(byte8)lim(col.b),(byte8)lim(col.g),(byte8)lim(col.r),(byte8)lim(255*alpha)};}
};
Matted read(Pix p){return {{double(p.r),double(p.g),double(p.b)},p.a/255.};}
struct Plate{
 Pix b[L][L];
 Matted at(P p)const{
   if(p.x<0||p.y<0||p.x>=L-1||p.y>=L-1)return {};
   int i=p.x,j=p.y; double a=p.x-i,d=p.y-j;
   auto& q=b[j];auto& k=b[j+1];
   if(!(q[i].a|q[i+1].a|k[i].a|k[i+1].a))return {};
   return (read(q[i])*(1-a)+read(q[i+1])*a)*(1-d)+(read(k[i])*(1-a)+read(k[i+1])*a)*d;
 }
} torso[4],skalp[4],arm[4];
struct Matte{
 byte8 a[L][L];
 ptr surface,ctx;
 void open(){
   memset(a,0,sizeof a);
   surface=cairo_image_surface_create_for_data(&a[0][0],2,L,L,L);ctx=cairo_create(surface);
   cairo_set_source_rgba(ctx,1,1,1,1);cairo_translate(ctx,.5,.5);
 }
 void start(double x,double y){cairo_move_to(ctx,x,y);}
 void to(double x,double y){cairo_line_to(ctx,x,y);}
 void curve(double a,double b,double c,double d,double e,double f){cairo_curve_to(ctx,a,b,c,d,e,f);}
 void close(){
   cairo_close_path(ctx);cairo_fill(ctx);cairo_surface_flush(surface);cairo_destroy(ctx);cairo_surface_destroy(surface);
 }
 double value(int i,int j)const{return a[j][i]/255.;}
};
void splitHead(Matte& h,int n){
 h.open();
 if(n==0){
   h.start(298,1);h.to(886,1);h.to(954,369);h.to(813,402);h.to(772,407);h.to(718,408);
   h.to(707,405);h.to(699,384);h.to(687,361);h.to(664,358);
   h.curve(652,380,638,388,625,400);
   h.curve(615,404,606,416,591,415);h.curve(575,417,574,423,554,422);
   h.to(530,425);h.to(422,430);h.to(404,402);h.to(382,314);h.to(369,287);
   h.to(357,282);h.to(338,273);h.to(312,218);
 }else if(n==1){
   h.start(219,8);h.to(892,8);h.to(946,434);h.to(724,500);h.to(698,501);
   h.to(691,476);h.to(681,452);h.to(664,405);
   h.curve(640,435,617,469,581,481);
   h.to(562,486);h.to(555,514);h.to(520,518);h.to(475,524);h.to(421,566);
   h.to(314,555);h.to(292,478);h.to(288,368);h.to(229,315);
 }else if(n==2){
   h.start(216,8);h.to(937,7);h.to(936,411);h.to(814,489);h.to(738,489);h.to(721,480);
   h.to(710,452);h.to(686,432);h.to(667,451);h.curve(656,467,642,486,626,504);
   h.curve(616,508,609,524,586,518);h.to(548,502);h.to(532,502);
   h.to(493,516);h.to(472,536);h.to(316,532);h.to(258,461);h.to(243,351);
 }else{
   h.start(281,1);h.to(1008,1);h.to(1008,405);h.to(740,428);h.to(692,416);
   h.to(676,392);h.to(676,383);h.to(662,398);
   h.curve(632,417,627,432,602,425);h.curve(577,412,550,386,539,365);
   h.curve(494,350,469,363,450,376);h.to(418,384);h.to(397,367);
   h.to(316,354);h.to(307,275);h.to(288,226);
 }
 h.close();
}
void splitLimb(Matte& a,int n){
 a.open();
 if(n==0){
   // Tip, both borders of the index finger, curled fingers and the cuff.
   a.start(434.0,529.5);
   a.curve(434,519,450,519,462,521);a.curve(478,525,488,522,499,530);
   a.curve(511,539,522,541,540,545);a.curve(551,549,560,561,568,565);
   a.curve(585,575,593,579,602,588);
   a.curve(617,584,637,585,651,592);a.curve(679,600,697,607,730,607);
   a.curve(771,612,807,597,823,608);a.to(873,632);a.to(864,695);a.to(819,715);
   a.to(764,706);a.to(700,688);a.curve(678,681,641,664,608,656);
   a.to(594,652);a.to(583,638);a.curve(557,634,537,628,521,626);a.to(514,630);
   a.curve(503,628,502,620,499.5,614);a.curve(485,614,463,605,469,592);
   a.curve(470,588,477,585,482,586);a.curve(484,581,493,580,498,581);
   a.curve(498,570,507,567,513,562);a.curve(489,549,478,543,457,538);
   a.curve(447,534,435,535,434,529.5);
 }else if(n==1){
   a.start(20,566);a.to(158,556);a.to(180,583);a.to(209,573);a.to(302,600);
   a.to(359,751);a.curve(386,763,407,826,386,859);a.to(355,919);a.to(248,946);
   a.to(210,751);a.to(13,696);
 }else if(n==2){
   // The hand stays closed on the handle. Blade and guard pivot at the grip.
   a.start(1,73);a.to(156,82);a.to(245,358);a.to(269,497);a.to(308,580);a.to(326,528);
   a.to(368,543);a.to(377,576);a.to(344,598);a.to(336,647);a.to(319,679);
   a.to(285,693);a.to(269,701);a.to(254,743);a.to(193,749);a.to(121,592);a.to(1,299);
 }else{
   a.start(184,443);a.to(180,412);a.to(201,399);a.to(228,400);a.to(248,377);
   a.to(261,350);a.to(267,299);a.to(280,283);a.to(306,282);a.to(309,352);a.to(393,366);
   a.to(416,386);a.curve(467,390,507,393,536,440);
   a.curve(550,467,521,499,483,502);a.to(444,501);a.to(394,519);a.to(290,500);
 }
 a.close();
}
double preserve(int n,int x,int y,Texel c){
 if(x<2||y<2||x>=(n?1019:996)||y>=(n?1010:996))return 0;
 if(n==1){
   if(y<565&&x<(y<267?193:289))return 0;
   if(x<316&&x>154&&y>=565&&y<580)return 0;
   if(x<319&&y<558&&y>330&&c.r>c.g*1.57&&c.g<120)return 0;
 }
 if(n==3&&x<308&&y<441){
   if(x<181||y<282)return 0;
   if(y<400&&x<266-.84*max(0,y-347))return 0;
 }
 return 1;
}
Matted sourceMatte(int n,int x,int y,bool hair){
 auto m=skin[n][y][x];double lo=min({m.r,m.g,m.b});
 // A painted catchlight in the middle of the orbit is never background.
 // The lid and the procedural iris pass over this opaque substrate.
 if(hair&&((n==1&&sq((x-586.)/42.)+sq((y-320.)/32.)<1.)||
           (n==2&&(sq((x-604.)/36.)+sq((y-368.)/26.)<1.||
                   sq((x-494.)/26.)+sq((y-409.)/21.)<1.))))
   return {{double(m.r),double(m.g),double(m.b)},1.};
 if(!preserve(n,x,y,m)||lo>=248)return {};
 bool gloss=(n==0&&((x>542&&x<676&&y>489&&y<582)||(x>711&&x<789&&y>440&&y<492)))||
    (n==1&&((x>532&&x<662&&y>631&&y<781)||(x>736&&x<815&&y>535&&y<671)))||
    (n==2&&((x>522&&x<642&&y>602&&y<732)||(x>689&&x<790&&y>535&&y<606)||
       (x>630&&x<716&&y>641&&y<750)))||
    (n==3&&x>519&&x<713&&y>490&&y<632);
 Col q{double(m.r),double(m.g),double(m.b)};
 double a=gloss?1.:s(247,167,lo);
 if(hair&&lo>54){
   // Estimate coverage against the original off-white paper in a narrow
   // neighbourhood. Keep specular highlights inside the silhouette opaque.
   double bright=lo;
   for(int d:{1,3,6})for(int j:{-d,0,d})for(int i:{-d,0,d}){
     auto p=skin[n][clamp(y+j,0,1023)][clamp(x+i,0,1023)];
     bright=max(bright,double(min({p.r,p.g,p.b})));
   }
   double border=s(176,235,bright);
   double coverage=sat((249.-lo)/173.);
   a=lerp(a,coverage* s(249,233,lo),border);
   if(a<.007)return {};
   q=(q-Col{251,251,251}*(1-a))*(1/a);
   q={clamp(q.r,0.,225.),clamp(q.g,0.,190.),clamp(q.b,0.,202.)};
 }
 return {q*a,a};
}
// Reconstruct only material that the swinging hand can reveal. Extrapolate
// the local panel, dark sleeve, breastplate and negative space separately.
void fillGap(int n,const Matte& a){
 auto& bg=torso[n];
 for(int y=2;y<L-2;y++)for(int x=2;x<L-2;x++){
   if(!a.a[y][x])continue;
   if(n==0&&y>495&&x>430&&x<837){
     if(x>701&&y>619)continue;
     int top=y,bottom=y;
     while(top>4&&a.a[top][x])--top;
     while(bottom<L-4&&a.a[bottom][x])++bottom;
     int da=y-top,db=bottom-y;
     // Reflected boundary texels continue the armour under its moving shadow.
     int ta=top-2-min(11,da),tb=bottom+2+min(11,db);
     auto hi=read(bg.b[max(0,ta)][x]),lo=read(bg.b[min(1023,tb)][x]);
     if(x<526&&da+db<60){
       if(x<443){hi=read(bg.b[top-2][x]);lo=read(bg.b[bottom+2][x]);}
       if(x>459&&y<561&&hi.alpha<.2&&lo.alpha>.6)hi=lo;
     }
     if(y<561&&x<462){
       // The panel edge and empty space above her distant, raised arm.
       double k=s(437+.21*(y-529),434+.21*(y-529),x);
       auto panel=read(bg.b[y][432]);
       auto sleeve=read(bg.b[545][x+8])*s(542.-(x-444)*.87,545.-(x-444)*.87,y);
       hi=lo=panel*k+sleeve*(1-k);
     }
     if(x<524&&y>=554){
       auto sleeve=read(bg.b[min(590,max(y,557))][468]);
       auto breast=read(bg.b[min(555,y-19)][x+39]);
       if(x<506){
         double end=616.-(x-493)*.72;
         hi=lo=sleeve*s(end+1,end-1,y);
       }else if(x<=523&&y<623){
         double shade=s(502,531,x);
         hi=lo=sleeve*(1-shade)+breast*shade;
       }
     }
     if(x>=506&&x<549&&y>604){
       double l=510.+.37*(y-614);
       auto skirt=read(bg.b[646][x+20]);
       hi=lo=skirt*s(l-1,l+2,x);
     }
     double ratio=s(-10,10,da-db);
     auto c=hi*(1-ratio)+lo*ratio;
     if(x>702&&y>603)c=hi;
     c.col=c.col*(.90-.24*s(0,9,min(da,db)));
     bg.b[y][x]=c.pixel();
   }else if(n==1&&x>320&&y>=747&&y<900){
     double u=(y-808)/77.;
     if(sq((x-372)/49.)+u*u<1)bg.b[y][x]=Pix{35,26,39,255};
   }else if(n==2&&x>287&&y>609&&y<700){
     if(sq((x-328)/46.)+sq((y-657)/51.)<1)bg.b[y][x]=Pix{29,15,36,255};
   }else if(n==3&&x>437&&y>366){
     if(sq((x-503)/65.)+sq((y-448)/76.)<1)bg.b[y][x]=Pix{38,26,45,255};
   }
 }
}
void preparePlates(){
 static Matte h,a;
 const P necks[]={{650,406},{620,481},{628,502},{607,425}};
 for(int n=0;n<4;n++){
   splitHead(h,n);splitLimb(a,n);
   for(int j=0;j<L;j++)for(int i=0;i<L;i++){
     double k=h.value(i,j),f=a.value(i,j);
     auto q=sourceMatte(n,i,j,k>0);
     skalp[n].b[j][i]=(q*k).pixel();arm[n].b[j][i]=(q*f*(1-k)).pixel();
     if(k>0){
       // Behind the jaw: continue the shaded high collar, with a rounded top.
       P d=P{double(i),double(j)}-necks[n];
       double w=n==0?51:n==1?61:74;
       double cover=s(1.04,.93,sq(d.x/w)+sq((d.y+1)/46.));
       // Overlap behind the ear. A smooth neck mask alone would reveal
       // background between the moving hair and the diagonal jaw cut.
       double x0=n==0?652:n==1?639:n==2?670:644;
       double rear=s(x0-42,x0-19,i)*s((n==0?714:n==1?700:n==2?713:696),
                                   (n==0?705:n==1?693:n==2?704:690),i)
                   *s(-115,-82,d.y)*s(5,-14,d.y);
       cover=max(cover,rear);
       double l=s(-w*.96,w*.5,d.x);
       double shade=G((d.x-7)/(w*.81))*(.6+.37*l)+.10*R(i+j*1024);
       auto base=Matted{Col{32,10,16}+Col{49,34,28}*shade,1};
       if(n==2 || n==3)base.col=base.col*.65;
       // Match the existing soft, shaded skin behind the mandible.
       if(d.y<-8)base.col=base.col*(1.-.34*s(-8,-30,d.y));
       if(rear>0){
         // Underlay sampled from the same lock, with light fall-off.
         int u=n==0?706:n==1?694:n==2?712:723;
         auto hair=sample(n,u+fmod(i*.66,17.),clamp(j-47.,270.,448.));
         base.col=mix(base.col,hair*.61,rear*s(x0-3,x0+42,i));
       }
       torso[n].b[j][i]=(base*cover+(q*(1-k))*(1-cover)).pixel();
     }else torso[n].b[j][i]=(q*(1-f)).pixel();
   }
   // Pull a strip of the real skin and locks up under the cut. Use reflected
   // samples so a raised chin reveals the same texture at the same exposure.
   for(int x=n==0?607:n==1?582:n==2?608:567; x<(n==0?709:n==1?691:n==2?708:686);x++){
     int line=necks[n].y+26;
     while(line>necks[n].y-114&&h.a[line][x]<192)--line;
     if(line<necks[n].y-108)continue;
     for(int k=-2;k<32;k++){
       auto &bg=torso[n].b[line-k][x];
       auto q=sourceMatte(n,x,line+3+clamp(k,0,9),false);
       if(q.alpha<.96)continue;
       double u=s(30,5,k)*s(necks[n].x-39,necks[n].x+25,x);
       if(n==0&&x>649)u=s(31,10,k);
       if(n==2&&x>638)u=s(31,10,k);
       double strength=(.992-.20*s(0,14,k));
       q.col=q.col*strength;
       if(k<0){u=1;q=sourceMatte(n,x,line-k+1,false);}
       auto expanded=q*u+read(bg)*(1-u);
       bg=expanded.pixel();
     }
   }
   // Feather the interior seam at the ear. Leave the jaw contour and the
   // very outside strands sharp. Both sides here have opaque overlap.
   for(int x=0;x<L;x++){
     int edge=n==0?662:n==1?643:n==2?662:665;
     if(x<edge||x>edge+48)continue;
     int y=necks[n].y+25;
     while(y>necks[n].y-92&&h.a[y][x]<128)--y;
     if(y<=necks[n].y-92||y>necks[n].y-4)continue;
     double f=s(edge,edge+8,x)*s(edge+47,edge+33,x);
     for(int k=0;k<12;k++){
       auto &v=skalp[n].b[y-k][x];
       if(torso[n].b[y-k][x].a>253)v=(read(v)*(1-f*s(12,0,k))).pixel();
     }
   }
   fillGap(n,a);
   if(n==0){
     // Remove the last sliver of the old fingertip along the panel edge.
     for(int y=508;y<542;y++)for(int x=429;x<=462;x++){
       if(!a.a[y][x]&&!(x>430&&y>509&&y<536&&x<=448))continue;
       double u=x-(439.+.221*(y-523));
       auto glass=read(torso[n].b[y][428]);glass.col=glass.col+Col{74,54,53}*G((u+1)/1.12);
       auto back=read(torso[n].b[546][x+5])*s(540-.76*(x-448),543-.76*(x-448),y);
       torso[n].b[y][x]=(glass*s(1,-1,u)+back*s(-1,1,u)).pixel();
     }
   }
 }
}
