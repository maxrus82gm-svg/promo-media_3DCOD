    // Independent of the camera pan. Angles and finger spread use the accepted V21 setup.
    float u0=t-38.f;
    float present=bump(.08f,.99f,15.72f,16.68f,u0);
    float route=bump(4.8,5.92,6.62,7.82,u0)+.88f*bump(10.3,11.34,12.41,13.72,u0);
    float offer=0;
    if(side){
        float sweep=62*s(3.0f,4.87f,u0)-41*s(5.84,6.79,u0)+52*s(13.72,16.08,u0);
        target=mix(target,V(468+sweep-100*route+19*sinf(u0*1.91f),-271+13*cosf(2.24f*u0)+39*pulse(u0,2.08,.32f)+24*route,179+74*route),present);
    }
