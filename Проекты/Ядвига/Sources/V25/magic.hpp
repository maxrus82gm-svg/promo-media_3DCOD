// Spatial transitions stay attached to the shield, the failed cast and the skyline.
extern "C" void red_setup();
extern "C" void good_setup();
extern "C" void redActor(unsigned char*,unsigned char*,int);
extern "C" void good(unsigned char*,int);
Frame day(N),town(N),redLayer(N),kindLayer(N),prop(N),fairy(N),lights25(N);
float sec;
void gateOpen(int aa){
 float u=sec;
 init(1,0,0,aa);
 Model pc(960,735,-360,rx(.164f),1.84f+.032f*u);
 M hinge=rx(-.19f+.015f*cosf(2*u));
 pc.piece({0,-11,166},{334,13,193},26,{},.11);
 pc.piece({0,-12,168},{336,7,194},21,{},.081);
 pc.piece({0,1,166},{322,3,174},21,{},.13);
 pc.piece({0,-10,363},{63,3,2},22);
 for(int side:{-1,1})pc.piece({231.f*side,4,-4},{42,12,12},21);
 pc.piece(hinge*V(0,182,0),{326,187,13},26,hinge,.095,72);
 pc.piece(hinge*V(0,182,10),{318,181,9},30,hinge,.093,72);
 pc.piece(hinge*V(0,181,19),{303,165,3},20,hinge,.095,72);
 pc.piece(hinge*V(0,354,20),{4,4,4},22,hinge,.95);
 finish(prop);
 float move=s(1.81,2.37,u),shrink=1-s(2.08,2.45,u);
 float x=530+425*move,y=427+17*move;
 if(shrink>.006){
    init(1,0,0,aa);
    for(int i=0;i<7;i++){
       float a=.21f+.242f*i,enter=s(a-.245f,a+.075f,u);
       if(enter<.005f)continue;
       float theta=tau*i/7;
       float q=(1-enter);
       Model key(x+cosf(theta)*q*321,y+sinf(theta)*q*315,40+146*q,
           ry(-move*1.36f+q*1.6f)*rz(.32f*(move-1)+q*2.43f),shrink*(1-.46*q)*s(0,.37,enter));
       if(i<3){
          for(int l=0;l<12;l++){
            float z=tau*(i*12+l)/36;
            key.piece({-81+67*cosf(z),67*sinf(z),0},{18,9,15},50,rz(z),.55f,18);
          }
       }else{
          key.piece({12+41.f*(i-3),0,0},{21,15,14},50,{},.29);
          if(i==5||i==6)key.piece({12+41.f*(i-3),-21,0},{14,i==5?22.f:31.f,13},50,{},.29);
       }
       glow(lights25,x-107+39*i,y+13,74,69,gold,.74*pulse(u,a,.118));
    }
    finish(fairy);
    glow(lights25,x,y,229,125,gold,.21*shrink);
 }
 float hit=pulse(u,2.45,.171);
 glow(lights25,960,424,437,359,mint,.85*hit);
 glow(lights25,960,424,914,19,white,.95*hit);
 glow(lights25,960,446,190,151,white,.69*hit);
 if(u>2.34) {
    float on=s(2.38,2.67,u);
    {Draw d(front);
       rectangle(d,960,712,315,54,42,{4,21,51},.96*on);
       rectangle(d,960,712,315,54,42,mint,on,3.6);
       type(d,"ФРАЗА ПРИНЯТА",994,712,47,white,on);
       d.line(702,709,717,726,8,mint,on);d.line(717,726,747,696,8,mint,on);
    }
    for(int i=0;i<51;i++){
       float a=tau*rnd(i+97),d=(u-2.34f)*(.41f+.74f*rnd(i));
       glow(lights25,960+531*d*cosf(a),424+460*d*sinf(a),3,4,i%2?gold:ice,bump(0,.12,.57,1,d));
    }
 }
}
void breakFree(int aa){
 float u=sec;
 float wave=s(8.14,10.92,u);
 float border=-190+2320*wave;
 if(u<10.92)redActor((unsigned char*)redLayer.data(),(unsigned char*)front.data(),frame);
 if(u>8.14)good((unsigned char*)kindLayer.data(),frame);
 #pragma omp parallel for
 for(int j=0;j<H;j++){
    float edge=border-210*sq((j-459)*.001f)+22*cosf(.016*j+6.1*u);
    for(int i=0;i<W;i++){
        int z=i+j*W;float a=s(-124,113,edge-i);
        RGBA p=redLayer[z],q=kindLayer[z];
        float l=p.a*(1-a),r=q.a*a;
        if(l+r>.1)prop[z]=rgba((rgb(p)*l+rgb(q)*r)/(l+r),(l+r)/255);
        front[z].a=bt(front[z].a*(1-a));
        if(wave>.0001&&wave<.9999&&abs(i-edge)<460){
           float d=i-edge;
           float alpha=.76*bell(d/157)+.36*bell(d/335);
           over(lights25[z],rgba(mix(ice,white,bell(d/84)),sat(alpha)));
        }
    }
 }
 if(u>6.36&&u<11.47){
     init(1,0,0,aa);
     for(int i=0;i<95;i++){
        bool hand=i<53;
        float start=hand?6.46+.97*rnd(i+13):8.35+1.48*rnd(i+187);
        float a=(u-start)*(.63+.45*rnd(i+366));
        if(a<=0||a>=1)continue;
        float f=bump(0,.13,.56,1,a);
        V p=hand?V(480+248*rnd(i+55),313+192*rnd(i+87),0):V(948+657*rnd(i*11),368+655*rnd(i*57),0);
        float dir=rnd(i*6+329)*tau;
        p+=V(800*a*cosf(dir),420*a*sinf(dir)-302*a,0);
        float r=(6+15*rnd(i*7))*f;
        if(r<.34)continue;
        Model m(p.x,p.y,0,ry(i+6*a)*rz(11*a+i),1);
        m.piece({0,0,0},{r,r,r},p.x>border?59:52,{},.16,12);
        glow(lights25,p.x,p.y,r*3,r*3,p.x>border?V(255,11,22):cyan,.46*f);
     }
     finish(fairy);
 }
}
void skyline(){
 float u=sec;
 if(u<14.66){
    city(rear,u+2.21f);
    if(u>4&&u<12)Chase::tracers(rear,u+2.21f);
 }
 float r=-155+1495*s(11.67,14.62,u);
 float dark=.49f*s(4.14f,3.77f,u)+.136f*bump(3.8f,4.12f,10.7f,11.42f,u);
 if(u>=14.62)town=day;
 else{
    #pragma omp parallel for
    for(int j=0;j<H;j++)for(int i=0;i<W;i++){
        int z=i+W*j;
        float d=hypotf(i-1010,(j-541)*1.093f);
        float a=s(-113,113,r-d);
        V c=mix(rgb(sky[z])*(1-dark),rgb(day[z]),a);
        rear[z].a=bt(rear[z].a*(1-a)*(1-dark));
        if(u>11.67){
            float ring=bell((r-d)/65);
            c=mix(c,ice,.43*bell((r-d)/161));
            c=mix(c,white,.72*ring+.21*bell((r-d)/12));
        }
        town[z]=rgba(c);
    }
 }
 if(u>13.15){
    // Small starlings in the distance. Stroke angles reverse during each up-beat.
    blank(ui);{
       Draw d(ui);
       for(int i=0;i<8;i++){
          float x=-229+(u-13.25)*139-46*i,y=167+i*13+22*sinf(i*8+u*2.2);
          float h=8*cosf(19*u+.81*i);
          for(int side:{-1,1}){
             d.line(x,y,x+8*side,y-3+h*.52f,2.7,{22,56,103},.72);
             d.line(x+8*side,y-3+h*.52f,x+14*side,y-3+h,1.7,{22,56,103},.72);
          }
       }
    }over(rear,ui);
    for(int i=0;i<62;i++){
       float a=fmodf(.163*u+rnd(892+i),1.f);
       float x=rnd(449+i)*2110+29*sin(i+u)-92*a;
       float y=1156-1189*a;
       glow(rear,x,y,2.85,3.83,white,.66*bump(.1,.42,.54,.92,a)*sq(sinf(4*u+i)));
    }
 }
}
