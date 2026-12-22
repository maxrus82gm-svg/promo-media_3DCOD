#pragma once
// Delineate skin from the ash-blonde bob. Painted gradients are allowed to
// go across the hairline but never into the red irises or the animated lips.
double hairAmount(int n,double x,double y){
 const P ears[]={{715,253},{702,300},{711,328},{734,310}};
 const P temples[]={{560,286},{535,335},{561,352},{611,292}};
 auto h=faces[n];P p={x,y},f=rot(p-temples[n],-h.eyeangle);
 double edge=sq(f.x/(n==0?115.:n==1?138.:145.))+sq((f.y-16)/(n==0?135.:155.));
 double ear=sq((x-ears[n].x)/46.)+sq((y-ears[n].y)/60.);
 double crown=s(h.lips.y-140.,h.lips.y-202.,y);
 return max(crown,s(.72,1.22,edge)*s(.60,1.35,ear));
}
void cheeks(){
 static Texel copy[L][L];static vector<int> values;
 const P marks[]={{647,321},{622,350},{665,402},{699,332}};
 const double angles[]={-.9,-1.1,-1.08,-.91};
 for(int n=0;n<4;n++){
   memcpy(copy,skin[n],sizeof copy);
   auto h=faces[n];auto r=marks[n];
   // Reject sparse dark strokes against the local cheek tone. Follow
   // facial landmarks so the smoothing cannot erase eyes or lips.
   for(int y=r.y-67;y<=r.y+50;y++)for(int x=r.x-74;x<=r.x+62;x++){
     P p={double(x),double(y)};P a=rot(p-r,-angles[n]);
     double k=s(1.3,.46,sq(a.x/59.)+sq(a.y/42.));
     P b=rot(p-h.re,-h.eyeangle);
     double keep=s(.96,1.38,sq(b.x/39.)+sq(b.y/17.));
     k*=keep*s(0.,.56,1.-hairAmount(n,x,y));
     if(k<.005)continue;
     auto c=copy[y][x];
     values.clear();
     for(int dy=-6;dy<=6;dy+=2)for(int dx=-6;dx<=6;dx+=2)values.push_back(copy[y+dy][x+dx].r);
     nth_element(values.begin(),values.begin()+24,values.end());
     int target=values[24];
     double weight=0;Col sum;
     for(int dy=-8;dy<=8;dy++)for(int dx=-8;dx<=8;dx++){
       auto z=copy[y+dy][x+dx];
       double w=exp(-.031*(dy*dy+dx*dx)-.0028*sq(z.r-target));
       sum=sum+Col{double(z.r),double(z.g),double(z.b)}*w;weight+=w;
     }
     auto v=mix({double(c.r),double(c.g),double(c.b)},sum*(1./max(weight,.001))+Col{2,1.6,1.3},.96*k);
     skin[n][y][x]={(byte8)lim(v.r),(byte8)lim(v.g),(byte8)lim(v.b)};
   }
 }
}
void polishLocks(int n){
 static Plate old;old=skalp[n];
 auto h=faces[n];
 for(int y=1;y<565;y++)for(int x=208;x<1016;x++){
   auto &px=skalp[n].b[y][x];if(!px.a)continue;
   double m=hairAmount(n,x,y);
   if(m<.001)continue;
   auto a=read(px);Col c=a.col*(1./a.alpha);
   double l=.28*c.r+.57*c.g+.15*c.b;
   double d=x-joints[n].skull.x;
   double outside=s(63.,166.,d)*s(h.lips.y-74,h.lips.y-232,y);
   double tips=max(s(150.,226.,abs(d)),s(h.lips.y-40,h.lips.y+27,y));
   double strength=max(outside,tips*.90);
   double sum=0,den=0;
   if(strength>0.001){
     // Integrate along the average direction of the local locks so the
     // remaining texture is tapered instead of retaining square flecks.
     double angle=d>0?.20+.99*s(84,268,y):2.01-.66*s(201,352,y);
     P axis=rot({1.,0.},angle),normal={-axis.y,axis.x};
     for(int i=-5;i<=5;i++)for(int j=-2;j<=2;j++){
       P q=P{double(x),double(y)}+axis*(i*1.45)+normal*(j*1.26);
       auto b=read(old.b[clamp(int(q.y+.5),0,L-1)][clamp(int(q.x+.5),0,L-1)]);
       double w=1./(1.+.13*i*i+.54*j*j);
       sum+=(.28*b.col.r+.57*b.col.g+.15*b.col.b)*w;den+=b.alpha*w;
     }
     double l2=sum/max(den,.01);
     l=lerp(l,l2,strength*(.58+.27*s(8.,44.,abs(l-l2))));
   }
   // Luminance drives a single ash palette. Rose and blue are soft light
   // from the set, independent of the baked red marks in the source.
   double gloss=G((l-143)/67.);
   double lift=10.+10.*gloss+6.*outside;
   double value=clamp(l*.965+lift,20.,215.);
   Col target={value*1.086+3.,value*.981,value*.915+2.4};
   target=target+Col{-4.,1.,9.}*s(26.,190.,d);
   double weight=m*(.71+.28*max(strength,s(24.,49.,c.r-c.g)));
   Col out=mix(c,target,weight);
   // Leave the natural line of the jaw untouched.
   double trim=1.;
   if(n==1&&x<553&&y>458)trim*=s(523.,466.,y+(x<440?1.:.24*(x-440)));
   if(n==0&&x<554&&y>360)trim*=s(419.,380.,y);
   if(n==1&&x>709&&y>411)trim*=s(468.,412.,y);
   double opacity=a.alpha*lerp(1.,trim,m);
   px=Matted{out*opacity,opacity}.pixel();
 }
}
