    if(side){
        float a=present+.79f*offer;
        float roll=-2.68f-1.83f*chest-.57f*ask;
        float p=.22f+1.07f*ask-.15f*chest, q=-.37f-2.24f*chest+.40f*ask;
        palm=rz(mix(roll,-1.78f+.13f*route+.061f*sinf(t*2.7f),a))
             *rx(mix(p,.57f+.08f*offer,a))*ry(mix(q,-1.78f+.07f*route,a));
        gesture=max(gesture,a);
    }
