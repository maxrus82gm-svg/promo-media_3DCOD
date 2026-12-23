// Local object coordinates for the two faces of the envelope and the airlock.
V newPaint(int k,float x,float y,float z,V n,float nv,float t){
   const V night(5,15,44), steel(69,127,183), orange(255,151,24);
   float a=abs(x),b=abs(y);
   float rim=sq(1-nv),lit=.72f+.39f*sat(.44f-.53f*n.x+.73f*n.y);
   if(k==31){
       V v=mix(V(73,147,215),V(219,251,255),s(-1,.86,y));
       float flap=.93f*a-.126f;
       float d=y-flap;
       float open=bump(1.03,1.46,2.42,2.87,t);
       V closed=mix(v,V(32,94,161),edge(y-(-.34f-.68f*a),.023f));
       closed=mix(closed,V(21,78,144),s(-.13f,-.018f,d));
       closed=mix(closed,V(218,251,255)+V(37,10,0)*y,s(-.012,.008,d));
       v=mix(closed,mix(v,V(29,96,171),edge(d,.022)),open);
       return v*(.77f+.23f*nv)+V(24,111,199)*s(.955,1,max(a,b));
   }
   if(k==32){
       float h=3.75*x+2*y;
       return V(244,118,6)*lit+V(9,90,53)*s(-.85,.79,y)+white*(.31*bell((h+1.5)/.45)+.34f*rim);
   }
   if(k==33)return V(8,26,55)*lit+cyan*(.47*rim+.13*s(-.8,.8,y));
   if(k==34){
       // Shutter with sliding halves. Only a small part of the lit tunnel shows initially.
       float X=239*x,Y=165*y;
       float o=s(7.12,8.36,t),gap=243*o;
       float r=max(abs(X)*.81f,abs(Y));
       if(abs(X)>gap){
           float j=abs(X)-gap, diag=abs(Y);
           V v=mix(V(12,42,77),V(53,111,165),s(156,-151,Y));
           v+=V(61,91,117)*s(0,161,diag)*s(29,174,j);
           v=mix(v,night,s(13,11,j)+.65f*edge(j-.4f*diag-106,3));
           v+=ice*(.76f*edge(j-7,2.3f)+.36f*edge(j-5,8));
           float arrow=edge(j-45-.58*diag,4)*s(62,56,diag);
           return v+gold*arrow+ice*(.32f*edge(j-157,2));
       }
       float w=(fabsf(X)*.74f+fabsf(Y))*.60f;
       float m=max(r,w);
       float sp=18+7*sinf(3*t);
       float h=wavegrid(96*logf(1+m*.025f)-47*t,sp);
       V v=night+V(6,81,124)*bell(m/150)+V(17,112,144)*edge(h,.94f);
       v+=V(82,158,192)*edge(abs(X)-1.32f*abs(Y),2.3);
       v+=V(173,251,254)*bell(X/61)*bell(Y/48);
       return v*(1-.87f*s(8.22,9.1,t));
   }
   if(k==35){
       V v=steel*lit+V(18,52,80)*rim;
       if(b<.66f&&a<.68f)v=night+V(17,65,116)*sat(y+.5f);
       if(b<.59f&&a<.38f)v+=cyan*(.5f+.31f*sinf(t*3.9f-y*12));
       if(b>.67f&&b<.92f&&a<.74f)v=mix(night,orange,sat(13*sinf(53*y+1.94f*x)));
       return v;
   }
   if(k==36){
       float X=323*x,Y=175*y;
       V v=floorPlan(X,Y,mix(11.37f,13.34f,s(13.92,16.23,t)));
       for(int i=1;i<=7;i++){
           float r=hypotf(X-path21[i].x,Y-path21[i].y);
           v=mix(v,night,s(12,9,r));
           v=mix(v,i<7?gold:mint,s(8,6,r)*s(13.75+i*.32,13.88+i*.32,t));
       }
       return v;
   }
   if(k==37){
       V v=V(9,26,59)+V(5,49,78)*bell(y+.51f);
       return v+V(66,151,202)*edge(b-.91,.026f)+cyan*(.34f*rim);
   }
   if(k==38)return mix(cyan,white,.59f)+V(51,123,111)*rim;
   if(k==39)return mix(orange,white,.40f);
   return mix(V(47,109,158),cyan,.2f)*lit;
}
