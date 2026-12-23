#pragma once
#include "space.hpp"
namespace Render {
struct Mascot {
 V head,body,antenna;
 M face,tilt;
 float blink=0,smile=0,worry=0,mouth=0,round=0,wide=0,gx=0,gy=0,turn=0;
 float reach[2]={},jointErr=0;
 void helmet(float t){
    auto add=[&](V q,V dim,Mat mat,float e,float e2=1.f){part(head+face*q,face,dim,mat,e,e2);};
    add({0,0,0},{302,259,236},HEAD,.811,.844);
    // Recessed, independently modelled ear discs along the local X axis.
    for(float a:{-1.f,1.f}){
      M disc=face*rz(-a*pi/2);
      auto band=[&](float d,float len,float r,Mat mat){
        part(head+face*V(a*d,-24,-3),disc,{r,len,r},mat,.38f,1,0,52);
      };
      band(278,23,121,RUBBER);band(294,21,116,BLUE);band(310,15,110,SHELL);
      band(326,12,103,BLUE);band(336,8,92,STEEL);band(343,5,78,CORE);
      band(349,6,72,TRIM);band(352,6,65,BLUE);band(355,5,48,STEEL);
      band(360,3,23,LENS);
    }
    add({0,255,0},{54,11,52},TRIM,.51);
    add({0,264,0},{39,8,39},BLUE,.6);
    add({0,272,0},{22,10,22},DARK,.68);
    V foot=head+face*V(0,272,0);V top=foot+face*unit(V(.06*sin(t*7)-.03f,1,.02))*93;
    bone(foot,top,9,STEEL,.36f);bone(foot,top*.78f+foot*.22f,6,BLUE);
    orb(top,34,BLUE);antenna=top+face*V(0,1,9);orb(antenna,30,BULB);
 }
 void arm(int side,float t,float lift,float ask,float chest){
    float sign=side?1.f:-1.f;
    V shoulder=body+tilt*V(186*sign,101,-7);
    V rest={sign*(343+10*cosf(2*t)), -542+12*sinf(t+2*sign),105};
    float wave= sinf(9.6f*(t-.66f))*bump(.34,.76,1.8,2.43,t);
    V target=side?mix(rest,V(361,-279,252),ask):mix(rest,V(-521+14*wave,-55+13*cosf(t*8),100),lift);
    if(side)target=mix(target,V(127,-374,244),chest);
    const float u=216,l=193;
    V D=target-shoulder;float d=min(len(D),u+l-1);
    D=unit(D); V wrist=shoulder+D*d;
    float k=(u*u-l*l+d*d)/(2*d);
    V pole=V(.91f*sign,-.94f,-.43f);
    V elbow=shoulder+D*k+unit(pole-D*dot(D,pole))*sqrtf(u*u-k*k);
    reach[side]=d;jointErr=max({jointErr,abs(len(elbow-shoulder)-u),abs(len(wrist-elbow)-l)});
    V up=unit(elbow-shoulder),down=unit(wrist-elbow);
    auto hum=[&](float a,float b,float r,Mat mat,float e=.4){bone(shoulder+up*a,shoulder+up*b,r,mat,e);};
    auto fore=[&](float a,float b,float r,Mat mat,float e=.4){bone(elbow+down*a,elbow+down*b,r,mat,e);};
    orb(shoulder,73,DARK);hum(6,65,76,STEEL);hum(24,72,77,SHELL,.68);
    hum(51,164,55,RUBBER);hum(65,151,61,SHELL,.61);hum(145,171,58,TRIM);
    orb(elbow,57,DARK);fore(8,53,58,BLUE);fore(29,171,70,SHELL,.62);
    fore(138,176,61,STEEL);fore(158,180,59,BLUE);fore(171,176,59,CORE);
    fore(173,202,45,DARK);orb(wrist,41,RUBBER);
    // Wave with palm forward. Bring the other hand to the heart, then
    // turn it upward towards the camera. Finger bones keep their lengths.
    float gesture=side?ask:lift;
    M palm;
    if(side){
     // Supination turns the open palm upwards as the hand comes forward.
     float delta=-2.68f-1.83f*chest-.57f*ask;
     palm=rz(delta)*rx(.22f+1.07f*ask-.15f*chest)*ry(-.37f-2.24f*chest+.40f*ask);
    }else{
     palm=rz(mix(2.68f,.14f-.28f*wave,lift))*rx(.24f-.18f*lift)*ry(.32f-.15f*lift);
    }
    auto at=[&](V p){return wrist+palm*p;};
    part(at({0,47,1}),palm,{57,56,32},PALM,.66f,.68f);
    part(at({0,43,-17}),palm,{55,52,25},STEEL,.67f,.74f);
    part(at({0,41,24}),palm,{42,39,10},TRIM,.53f,.67f);
    part(at({0,44,32}),palm,{23,24,4},STEEL,.68f,.8f);
    float relax=1-gesture;
    float spread=.9f*(gesture+chest*.31f);
    for(int i=0;i<4;i++){
      float z=i-1.5f,sz=1-.12f*abs(z-.2f);
      float width=13.3f*sz+1.45f;
      V base=at({z*26.5f*sign,87.f-4*abs(z),2});
      float curl=(.20f+relax*.85f+side*.12f-.65f*chest)+.07f*cos(t*5+i);
      M joint=palm*rz(-z*sign*(.075f+.135f*spread))*rx(.17f*curl);
      orb(base,width,DARK);
      for(int n=0;n<3;n++){
        float seg=(n==0?39.f:n==1?28.f:24.f)*sz;
        joint=joint*rx(curl*(n==1?.87f:n==2?.63f:.25f));V to=base+joint.b*seg;
        bone(base-joint.b*2,to+joint.b*1,width,n==2?PALM:BLUE,.54);
        orb(to,width*(n==2?.92f:.8f),n==2?PALM:RUBBER);
        base=to;
      }
    }
    V thumb=at({-sign*44,40,8});
    M tm=palm*rz(sign*(.68f+.45f*gesture))*rx(.52f-.29f*gesture);
    orb(thumb,21,TRIM);
    for(int j=0;j<2;j++){V nxt=thumb+tm.b*(j?34:41);bone(thumb,nxt,19,PALM,.5);orb(nxt,17,j?PALM:DARK);thumb=nxt;tm=tm*rz(-sign*.53f)*rx(.27f);}
 }
 void build(float t,bool icon=false){
    auto S=[&](float a,float b){return s(a,b,t);};
    auto B=[&](float a,float b,float c,float d){return bump(a,b,c,d,t);};
    auto P=[&](float a,float w){return pulse(t,a,w);};
    auto line=words[clamp(frame,0,179)];
    float wave=B(.17,.88,1.91,2.74),hand=B(1.72,2.51,3.25,3.88),ask=B(5.31,6.48,7.5,8.17);
    float lean=.8f*P(.92,.5)+.56f*P(2.82,.58)+1.36f*S(5.6,6.62);
    float nod=P(.97,.22)-.65f*P(1.29,.25)+P(3.07,.2)+P(4.31,.25)+P(6.52,.24);
    float attention=B(4.97,5.43,5.51,5.94);
    turn=icon?-.09f:(-.19f*(1-S(.08,.81))-.06f*wave+.07f*sinf(2.55f*t)+.38f*attention);
    float pitch=icon?.045f:(.047f-.08f*nod-.1f*(1-S(0,.6))-.056f*lean);
    float roll=icon?-.064f:(.05f*sin(t*2.03f)-.092f*wave+.069f*P(3.35,.58f)-.087f*ask);
    if(icon)lean=wave=ask=hand=nod=0;
    float rise=icon?0:8*sinf(3.65*t)+13*P(1.46,.35)-16*P(6.52,.28);
    body={-25*wave+15*hand+11*sinf(t*2),-373+rise,47*lean};
    tilt=ry(.45f*turn)*rz(roll*.36f)*rx(.068f*lean);
    V socket=body+tilt*V(0,193,0);
    face=ry(turn)*rz(roll)*rx(pitch);
    head=socket+face*V(0,270,0)+V(0,-11*nod,33*lean);
    if(icon)head={0,0,0};
    blink=icon?0:max({P(.56,.049),P(2.01,.057),P(3.46,.055),P(5.6,.062),P(7.24,.05)});
    blink=s(.05f,.87f,blink);
    smile=icon?1.f:sat(.84f+.23f*wave-.23f*S(3.38,3.89)-.57f*S(5.15,5.86)+.32f*S(6.92,7.42));
    worry=icon?0:sat(.12f+.86f*S(5.17,5.69)-.25f*S(7.,7.48));
    mouth=icon?.72f:line.open;
    round=icon?0:line.round;wide=icon?.2f:line.wide;
    gx=icon?0:-turn*.44f+.64f*B(5.01,5.22,5.37,5.76);
    gy=icon?0:.08f+.22f*attention-.17f*P(2.47,.19f);
    helmet(t);
    if(icon)return;
    part(body,tilt,{198,190,169},BODY,.83,.89);
    part(body-tilt.b*164,tilt,{166,41,145},TRIM,.68);
    part(body+tilt.b*164,tilt,{129,32,133},DARK,.56);
    part(socket,tilt,{114,22,118},BLUE,.52);
    part(socket+tilt.b*21,tilt,{99,16,105},CORE,.6);
    part(socket+tilt.b*30,tilt,{98,28,103},RUBBER,.66);
    auto badge=[&](float y,float z,float r,float dz,Mat m){part(body+tilt*V(0,y,z),tilt*rx(pi*.5f),{r,dz,r*.85f},m,.52f,.55f);};
    badge(28,157,61,19,SHELL);badge(28,172,50,11,STEEL);badge(28,178,45,9,BLUE);
    badge(28,187,38,5,CORE);
    for(int side=0;side<2;side++)arm(side,t,wave,ask,hand);
 }
} hero;
}
