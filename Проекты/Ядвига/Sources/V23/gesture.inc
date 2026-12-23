    // The gaze finds the shot first. The whole rig lowers, then rises partway.
    float t23=t-56.f;
    auto beat23=[&](float c,float w){return pulse(t23,c,w);};
    float protect=bump(.46f,.77f,.86f,1.32f,t23);
    float move23=s(2.71f,3.29f,t23);
    float point23=bump(.21f,.5f,.73f,1.11f,t23);
    if(!icon){
        wave=.56f*bump(.475,.80,.86,1.30,t23);
        ask=.97f*bump(1.05,1.56,2.10,2.68,t23)+.76f*bump(2.81,3.18,3.43,3.71,t23);
        hand=.4f*protect;
        turn+=.49f*point23-.07f*beat23(1.68,.28)-1.26f*move23;
        nod+=.96f*protect+.71f*beat23(1.53,.135)+.93f*beat23(2.33,.14);
        lean+=1.12f*protect+.73f*bump(.99,1.46,2.5,2.98,t23)+1.4f*move23;
        roll+=.225f*protect-.094f*beat23(1.49,.28)+.224f*move23;
        pitch+=-.12f*beat23(.44,.13)+.26f*protect-.03f*beat23(1.32,.21)
            +.052f*beat23(1.59,.12)+.051f*beat23(2.34,.126)+.115f*move23;
    }
// FACE
    if(!icon){
        gx+=.81f*bump(.114,.29,.55,.9,t23)-.31f*beat23(.91,.14)-.79f*s(2.55,2.73,t23);
        gy+=.55f*bump(.18,.38,.47,.67,t23)-.25f*protect-.31f*s(2.57,2.83,t23);
        smile*=s(.41,.14,t23);
        worry+=.89f*s(.19,.46,t23)-.23f*s(.91,1.27,t23)+.15f*move23;
        blink=max(blink,max(bump(.455,.54,.67,.85,t23),beat23(2.756f,.055f)));
    }
