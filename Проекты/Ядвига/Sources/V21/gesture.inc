    float u=t-20,blend=s(0,.48,u);
    auto U=[&](float a,float b,float c,float d){return bump(a,b,c,d,u);};
    auto beat=[&](float at,float w){return pulse(u,at,w);};
    float watch=U(.5,1.17,2.72,3.62)+U(4.99,5.54,6.13,6.91)
               +U(7.38,7.82,8.37,9.25)+U(10.08,10.73,12.98,13.76)+U(14.68,15.32,15.7,16.3);
    float glance=U(.3,.67,2.65,3.25)+U(4.85,5.14,6,6.52)+U(7.21,7.54,8.22,8.89)
                +U(9.94,10.32,12.86,13.44)+U(14.48,14.88,15.57,16.03);
    float turnNo=.18f*sinf(9.25f*(u-3.84f))*U(3.53,3.93,4.62,5.11);
    if(!icon){
        hand=U(12.93,13.73,14.06,14.67)*.87f;
        wave=0;ask=0;
        turn=mix(turn,.045f*sinf(2.38*t)+(.5f+.14f*s(11.22f,12.45f,u))*watch+turnNo-.13f*beat(13.97,.33),blend);
        lean=mix(lean,.08f+.15f*sinf(t*2)-.29f*watch+.5f*beat(8,.33)+.47f*beat(13.86,.52)+.74f*beat(16.53,.72),blend);
        nod=mix(nod,.52f*beat(.43,.2)+1.1f*beat(1.31,.24)-.65f*beat(2.26,.42)+.7f*beat(3.17,.21)
              +.88f*beat(5.38,.32)+.6f*beat(6.35,.24)-.9f*beat(7.85,.24)+.72f*beat(9.11,.22)
              +1.27f*beat(10.7,.31)+.52f*beat(11.65,.16)-.61f*beat(12.6,.28)+1.06f*beat(13.89,.26)
              +.75f*beat(14.96,.23)+.9f*beat(15.84,.22)+1.13f*beat(17.18,.22),blend);
        pitch=mix(pitch,.007f-.073f*nod-.067f*watch+.18f*beat(11.74,.42)-.052f*lean,blend);
        roll=mix(roll,-.061f*watch+.041f*sinf(t*2.3)-.11f*beat(4.4,.36f)+.12f*beat(7.9,.47)+.077f*beat(15.6,.37),blend);
    }
// FACE
    if(!icon){
        blink=max(blink,s(.05f,.84f,max({beat(.59,.044),beat(3.37,.052),beat(5.21,.049),
             beat(6.72,.055),beat(7.93,.10),beat(9.36,.049),beat(10.28,.046),beat(13.36,.064),
             beat(14.95,.055),beat(16.21,.047),beat(17.68,.052)})));
        gx=mix(gx,.80f*glance+.07f*sinf(t*4.1)-.42f*turnNo-.18f*beat(13.9,.27),blend);
        gy=mix(gy,.065f+.23f*glance-.74f*beat(11.73,.35)+.59f*beat(12.63,.34)-.11f*beat(15.8,.33),blend);
        worry=mix(worry,.1f+.43f*U(3.48,4.2,9.1,10.26)+.42f*beat(7.98,.52),blend);
        smile=mix(smile,.71f-.58f*U(3.6,4.43,9.13,10.13)+.20f*U(12.6,13.47,17.17,17.83)-.32f*beat(14.45,.52),blend);
    }
