    // extend the palm to present a free-floating projection
    float u0=t-20.f;
    float present=bump(.19f,1.36f,12.93f,14.04f,u0);
    float route=bump(10.18,10.93,11.33,12.9,u0);
    float offer=bump(14.2f,15.2f,16.45f,17.62f,u0);
    if(side){
        target=mix(target,V(528-109*route+21*sinf(u0*2),-278+47*route+17*cosf(u0*3.2f),146+83*route),present);
        target=mix(target,V(435,-257,216),offer);
    }
