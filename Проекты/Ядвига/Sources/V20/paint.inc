 // Coated red armour, luminous runner and crystalline cubes.
 if(o.mat==BOLT){
    int k=(int)o.tag;
    V base, rim(105,175,252);
    switch(k){
       case 1:base={177,7,35};rim={255,44,28};break;
       case 2:base={75,4,25};rim={244,19,80};break;
       case 3:base={26,17,45};rim={224,26,55};break;
       case 4:return V(255,29,14)+V(12,200,163)*sat(1.33f*nv);
       case 5:base={233,240,248};break;
       case 6:base={241,139,17};rim={252,190,62};break;
       case 7:base={12,39,69};break;
       case 8:return V(10,227,226)+V(170,55,51)*sq(nv);
       case 9:base={19,144,154};break;
       case 10:{V q(abs(P.x/o.r.x),abs(P.y/o.r.y),abs(P.z/o.r.z));float bevel=s(.69f,.98f,q.x+q.y+q.z-fmax3(q));return V(147,3,32)+V(94,26,24)*sat(.57f+.43f*n.y+.49f*n.x)+V(61,46,36)*bevel;}
       default:base={9,16,38};break;
    }
    V light=V(.34,.38,.52)+V(.55,.59,.57)*sun+V(.33,.22,.15)*sat(n.x*.92f)+V(.09,.16,.14)*sat(-nd);
    V clr=base*light+white*(.55f*powf(sat(dot(r,key)),34.f)+.17f*powf(sat(dot(r,fill)),51.f));
    clr+=rim*(.5f*fres+.41f*powf(sat(.71f*n.x+.70f*n.y),5));
    clr+=V(61,114,204)*(.37f*powf(sat(-.93f*n.x+.36f*n.y),4.f));
    return clr*(1-.65f*occlusion);
 }
