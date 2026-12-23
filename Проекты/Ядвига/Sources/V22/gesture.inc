    // Inherit the exact pose and velocity of V21 before beginning the new movement.
    float v=t-38.f,k=s(0,.42,v);
    auto span=[&](float a,float b,float c,float d){return bump(a,b,c,d,v);};
    auto hit=[&](float a,float w){return pulse(v,a,w);};
    float lead=span(.29,.72,2.01,2.45)+span(3.03,3.37,5.33,5.81)+span(6,6.38,7.7,8.17)
        +span(8.85,9.27,10.36,10.84)+span(11.86,12.17,12.95,13.38)+span(13.93,14.26,15.77,16.21);
    float aim=span(.12,.4,1.91,2.26)+span(2.84,3.16,5.13,5.61)+span(5.84,6.13,7.52,7.94)
        +span(8.69,9.01,10.2,10.64)+span(11.69,11.98,12.78,13.19)+span(13.79,14.05,15.55,16.01);
    float count=span(3.27,3.95,4.04,4.37)+span(4.42,4.93,5.12,5.45);
    float salute=span(15.91,16.77,17.21,17.95);
    if(!icon){
        // The far hand rises in farewell while the projecting arm settles.
        wave=salute;
        lean=mix(lean,.09f+.13f*sinf(t*2.7f)-.19f*lead+.53f*hit(2.48,.44)+.39f*hit(8.23,.5)+.63f*hit(11.07,.38)+.85f*hit(17.13,.34)+.24f*s(16.27,17.5,v),k);
        turn=mix(turn,.044f*sinf(t*2.8f)+lead*(.48f+.16f*count+.061f*sinf(v*2.6f))-.14f*hit(16.68,.26),k);
        nod=mix(nod,.68f*hit(.48,.21)+.66f*hit(1.43,.18)-.69f*hit(1.96,.26)+.76f*hit(2.52,.25)
            +.44f*hit(3.31,.2)+.47f*hit(4.31,.2)+.85f*hit(5.05,.22)-.7f*hit(6.18,.27)+.91f*hit(6.79,.24)
            +.61f*hit(7.59,.26)+.8f*hit(8.51,.23)-.63f*hit(9.15,.24)+.7f*hit(9.78,.19)+.7f*hit(10.63,.21)
            +.78f*hit(11.52,.26)+1.02f*hit(12.45,.29)+.89f*hit(13.78,.23)+.44f*hit(14.45,.23)
            +.77f*hit(15.5,.26)-.86f*hit(16.67,.27)+1.74f*hit(17.1,.19)-.3f*hit(17.47,.16),k);
        pitch=mix(pitch,.009f-.068f*nod-.076f*lead+.125f*hit(4.43,.4)+.092f*hit(12.41,.44)-.06f*lean,k);
        roll=mix(roll,-.053f*lead+.052f*sinf(v*2.55)-.08f*hit(3.9,.36)+.09f*hit(10.29,.52)-.119f*salute+.035f*s(17.28,17.85,v),k);
    }
// FACE
    if(!icon){
        blink=max(blink,s(.04f,.89f,max({hit(.36,.047),hit(2.62,.051),hit(4.24,.047),hit(5.59,.049),hit(7.97,.06),
               hit(9.04,.045),hit(10.91,.051),hit(13.23,.049),hit(15.94,.064),hit(17.095,.077)})));
        gx=mix(gx,.055f*sinf(3.14f*t)+(.69f+.18f*count+.08f*sinf(3*v))*aim,k);
        gy=mix(gy,.055f+.19f*aim+.36f*hit(1.91,.29)+.32f*hit(3.78,.34)-.49f*hit(4.57,.4)+.42f*hit(6.34,.37)
                    -.41f*hit(12.29,.46)-.28f*hit(14.3,.34)+.34f*hit(15.51,.31),k);
        smile=mix(smile,.72f-.37f*span(1,1.45,2.1,2.6)+.19f*hit(5.1,.63)-.31f*span(8.45,9.4,11.98,12.98)+.26f*s(15.89,16.48,v),k);
        worry=mix(worry,.09f+.19f*hit(1.77,.39)+.27f*span(8.33,9.2,12.12,12.96)-.075f*s(15.2,16.28,v),k);
    }
