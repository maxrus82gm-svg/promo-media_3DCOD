// All parts of the parcel share the robot's depth buffer.
V present(float t){
 float up=bump(34.25,35.68,36.73,37.83,t);
 float lift=bump(34.06,34.87,37.04,37.79,t);
 V origin={0,-892+390*lift+151*up,252+93*up};
 M angle=rx(.187f-.076f*up);
 auto p=[&](V a,V r,float color,M m={},float round=.11f){
   part(origin+angle*a,angle*m,r,BOLT,round,round,color,40);
 };
 p({0,-9,0},{157,99,112},51);
 p({0,74,0},{160,8,116},56);
 p({0,98,0},{164,24,119},52);
 p({0,7,0},{26,119,121},50);
 p({0,7,0},{165,119,24},50);
 for(float side:{-1.f,1.f}){
    for(int j=0;j<22;j++){
       float a=tau*j/22,dx=side*54*sinf(a),dy=23*cosf(a)+.34f*side*dx;
       V x={side*(52-54*cosf(a)),153+23*sinf(a)+.34f*(52-54*cosf(a)),2};
       p(x,{10.6f,4.87f,20},50,rz(atan2f(dy,dx)),.48f);
    }
    p({68*side,128,43},{14,4,71},50,ry(.62f*side));
    for(float y:{-66.f,32.f}) for(float x:{65.f,115.f})
       p({side*x,y,112},{5.3f,5.3f,2.2f},52,rz(pi/4));
 }
 p({0,150,4},{29,23,30},50,rz(.22),.48);
 return project(origin+angle*V(0,159,4));
}
// A galloping foal. Two independent leg pairs and delayed mane/tail motion.
void foal(int aa){
 float u=sec;if(u<28.06||u>32.61)return;
 float x=2138-613*(u-28.27),phase=(u-28.66f)*tau/.447f;
 float root=842+17*cosf(phase),stride=.95f;
 init(1,0,0,aa);
 Model m(x,root,0,ry(.093)*rz(-.06f*sinf(phase)),stride);
 auto oval=[&](V p,V dim,int mat,M angle={}){m.piece(p,dim,mat,angle,1,30);};
 auto rod=[&](V a,V b,float r,int mat){
    V d=b-a; m.piece((a+b)*.5f,{r,len(d)*.53f,r},mat,orient(d,Y),.72f,24);
 };
 oval({0,0,0},{96,55,53},53);
 oval({51,0,-1},{59,57,56},53);
 // Stance portion advances at the speed of the roof, with compressed knees.
 for(int z:{-1,1})for(int a:{-1,1}){
    float k=phase+(a==1?2.62f:.0f)+z*.674f;
    float sh=64*a;
    V hip(sh,-13,29*z);
    float lift=s(-.02,.81,-cosf(k));
    V hoof(sh+53*sinf(k),-141+17*cosf(phase)+55*lift,32*z);
    V knee=(hip+hoof)*.5f+V(a*17+16*sinf(k-.7f),6,0);
    V ankle=mix(knee,hoof,.8);
    oval(hip,{28,34,24},53);
    rod(hip,knee,19,53);oval(knee,{17,17,17},53);
    rod(knee,ankle,13,53);oval(ankle,{14,14,14},55);
    oval(hoof+V(-4,1,0),{21,14,17},56,rz(-.28*lift));
 }
 // The tail follows the hips, not the head.
 for(int j=0;j<3;j++)for(int i=0;i<11;i++){
    float q=i/10.f;
    V p(83+131*q,11+41*sinf(q*3.03f)-q*(27+16*j)+16*sin(phase-4*q),-17+16*j);
    float r=19*(1-.74*q*q);
    oval(p,{22,r,r},j==0?58:j==1?54:55,rz(.34*cosf(phase-4*q)));
 }
 float bob=9*sinf(phase+.66);
 V head(-91,89+bob,0);
 oval({-64,40,0},{43,76,42},53,rz(.39));
 oval(head,{63,60,55},53,rz(.3));
 oval(head+V(-47,-23,0),{33,26,41},57,rz(.3));
 for(float side:{-1.f,1.f}){
   oval(head+V(-67,-17,24*side),{5,4,5},56);
   oval(head+V(21,45,31*side),{16,35,14},53,rz(-.22));
   oval(head+V(16,51,38*side),{10,23,9},57,rz(-.22));
   oval(head+V(-23,7,50*side),{14,20,7},56);
   oval(head+V(-23,3,54*side),{10,13,7},58);
   oval(head+V(-25,6,60*side),{7,10,4},56);
   oval(head+V(-29,13,63*side),{4.6,4.6,3},60);
 }
 for(int i=0;i<14;i++){
   float r=14-i*.87;
   oval(head+V(-32-3.0f*i,46+5.4f*i,6),{r,10,r},50,rz(.51));
 }
 for(int j=0;j<3;j++)for(int i=0;i<10;i++){
    float d=i/9.f;
    V p=head+V(-7+130*d,59-81*powf(d,1.55f)-13*j+9*sinf(phase-3*d)*d,5+14*j);
    float r=19-12*sq(d);
    oval(p,{22,r,r},j==0?58:j==1?54:55,rz(-.47));
 }
 finish(fairy);
 glow(rear,x,982,154,23,{37,26,65},.5);
 V tip=m.pt(head+V(-71,116,0));
 glow(fairy,tip.x,tip.y,41,28,gold,.44);
 glow(fairy,tip.x,tip.y,32,2,white,.9);
 for(int i=0;i<78;i++){
    float life=fmodf(u*.93f+rnd(i*7),1.f);
    float sx=x+147+609*life,sy=root-64+125*rnd(i+333)+106*life*life;
    float r=5*(1-life)+1;
    V col=i%3==1?gold:i%3==2?ice:V(255,165,240);
    glow(fairy,sx,sy,r*2,r*2,col,.64*(1-life));
    glow(fairy,sx,sy,2,r*2,white,.96*(1-life));
 }
}
V robot25(int aa){
    float u=sec;
    float peek=s(16.68,18.03,u);
    float enter=s(25.39,26.93,u);
    float greet=bump(34.18,35.64,36.83,37.85,u);
    float sc=.742f+.12f*enter+.078f*greet;
    float x=-365+750*peek+129*enter+33*greet+69*s(37.36,38.12,u);
    float y=208-109*peek-111*enter+10*greet+18*pulse(u,31.86,.28);
    init(sc,x-960,y,aa);
    auto& k=Render::hero;
    k.build(70+u,false);
    V top;
    if(u>34.06&&u<37.79)top=present(u);
    finish(heroLayer);
    V lamp=project(k.antenna);
    glow(lights25,lamp.x,lamp.y,53,52,cyan,.28+.28*k.mouth);
    glow(lights25,lamp.x,lamp.y,22,17,ice,.43+.33*k.mouth);
    if(greet>.26&&top.x>0){
       glow(lights25,top.x,top.y,152,63,gold,.17*greet);
       for(int i=0;i<46;i++){
          float d=fmodf(.8*u+rnd(i+5),1.f),a=rnd(i*5+78)*tau;
          V p=top+V(214*cosf(a),121+139*sinf(a)-98*d,0);
          float w=6*sq(sinf(pi*d))*greet;
          glow(lights25,p.x,p.y,1+w*1.7,1.3,white,.88*w/6);
          glow(lights25,p.x,p.y,1.3,1+w*1.7,gold,.89*w/6);
       }
    }
    return project(k.head);
}
