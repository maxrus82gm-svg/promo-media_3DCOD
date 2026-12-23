 if(o.mat==BOLT&&o.tag>=50){
    int id=int(o.tag);
    V base;
    switch(id){
       case 50:base={255,162,24};break;
       case 51:base={13,131,213};break;
       case 52:base={54,217,241};break;
       case 53:base={251,238,255};break;
       case 54:base={151,70,233};break;
       case 55:base={255,112,206};break;
       case 56:base={43,19,85};break;
       case 57:base={244,161,191};break;
       case 58:base={81,203,251};break;
       case 59:base={255,48,51};break;
       default:base={255,244,224};break;
    }
    float m=id==50?1:.13;
    V light=V(255,247,213)*powf(sat(dot(unit(V(-.29,.71,.83)),r)),19);
    V gloss=V(101,196,255)*powf(sat(dot(unit(V(.67,.32,.77)),r)),35);
    V c=base*(.43+.52*sun+.25*sat(fd))+V(12,16,42)*(1-sun)+V(97,147,210)*fres;
    c+=(light+gloss)*(.28f+.71f*m);
    if(id==50)c+=V(51,66,12)*(bell((n.y-.31)/.18f)+.4*bell((n.y-.69)/.11f));
    if(id==59)c+=V(97,6,9);
    return c*(1-.44f*sat(occlusion));
 }
