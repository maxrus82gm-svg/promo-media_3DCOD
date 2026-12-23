// Procedural materials in object coordinates. Local +Y points up the laptop lid.
const V ice(93,241,255),cyan(18,183,251),gold(255,178,35),mint(74,255,191),skyInk(9,29,69);
float wavegrid(float x,float p){return abs(remainderf(x,p));}
V lockMark(float x,float y,V base,float a,float open){
    float X=x,Y=y-5;
    float shank=hypotf(X,max(0.f,Y-18-open*23))-31;
    float h=edge(shank,8)*s(-9.f,3,Y)*s(6+open*32,9+open*32,Y+26);
    V c=mix(base,mix(V(143,218,255),white,s(-27,19,Y)),h);
    float d=boxD(x,y+19,55,42,10);
    c=mix(c,V(75,45,13),s(6,1,d));
    V metal=mix(V(255,123,16),V(255,230,89),s(-51,11,y)) + white*(.4f*bell((x+23+y*.31f)/12));
    c=mix(c,mix(white,metal,s(-.2,-4,d)),s(.6,-.6,d));
    float key=min(hypotf(x,y+13)-11,boxD(x,y+27,5,14,2));
    return mix(base,mix(c,skyInk,s(.3,-.5,key)),a);
}
V screen(float x,float y,float u){
    float r=hypotf(x,y);
    V c=V(5,15,45)+V(12,96,125)*bell(r/179)+V(13,30,43)*edge(boxD(x,y,283,145,9),1);
    c+=V(17,55,77)*(.32f*edge(min(wavegrid(x,32),wavegrid(y,32)),.32));
    float phi=atan2f(y,x);
    float motion=s(1.24,2.77,u);
    for(int k=0;k<3;k++){
        float rad=117+8*k+6*cosf(u*1.97+k);
        float dashed=k==1?float(sinf(5*phi+3.7*u)<.2):1;
        c+=cyan*(motion*dashed*edge(r-rad,k==1?2:1)*.46f);
    }
    float cols=abs(x),v=y+3;
    if(cols>153&&cols<263&&abs(v)<114){
        int row=floor((v+130)/13),col=int(cols/7);
        float z=rnd(row*333+col+int(7*u+3*rnd(row))*23+(x<0));
        c+=cyan*(s(1,3,u)*s(.24,.81,z)*edge(wavegrid(v,13),1.2)*.53f);
    }
    // Shield. Its lower edge narrows to a point and the top rises in the middle.
    float a=s(1.35f,2.49f,u),p=1/(.14+.86*a);
    float X=x*p,Y=(y-mix(0.f,17.f,s(4.18,4.83,u)))*p;
    float ax=abs(X);
    float w=91.f*(1-sq(sat((2-Y)/121.f))*.86f);
    float d=max(ax-w,max(Y-109+ax*.32f,-Y-120+ax*.24f));
    V shield=mix(V(19,77,178),V(12,211,236),s(-98,87,Y)) +V(55,50,89)*s(-2,.6,-X);
    shield=shield*(.78f+.22f*s(-20,51,Y));
    shield=mix(shield,V(11,50,131),edge(d+11,3));
    shield+=V(58,178,213)*edge(d+3,3);
    float cut=1-s(9.34,10.22,u);
    c+=V(19,115,177)*(.41f*bell(d/18)*a*cut);
    c=mix(c,shield,a*cut*s(1,-1,d));
    float lock=s(2.42,3.03,u)*cut;
    c=lockMark(X*.94f,(Y-8)*.94f,c,lock,1-s(3.12,3.38,u));
    if(u>4.27&&u<10){
        float box=boxD(x,y+116,109,22,17);
        V row=mix(ice,V(10,25,55),s(.4,-3.1,box));
        for(int k=0;k<5;k++){
           float z=hypotf(x-36*(k-2),y+116);
           row+=gold*(edge(z-7,1.5)+s(5.35+.135*k,5.47+.135*k,u)*s(7.5,6,z));
        }
        c=mix(c,row,s(.75,-.6,box)*bump(4.27,4.61,9.3,9.74,u));
    }
    for(int i=0;i<2;i++){
        float scan=(u-1.52f-7.9f*i)*241-149;
        c+=mint*(edge(scan-y,2)*.73f+bell((scan-y)/23)*.19f);
    }
    // Briefly show the cipher as rows of light, without showing the quest answer.
    if(u>9.23){
      int i=int((x+350)/17),j=int((y+165)/18);
      float b=rnd(i*57+j*112+int(u*12));
      c+=mint*(s(9.23,10,u)*edge(wavegrid(x,17),3.9)*edge(wavegrid(y,18),5.1)*b);
    }
    return c+V(22,56,79)*bell((x-124+.34*y+90*sinf(u))/55);
}
const V path21[]={{-240,-80,0},{-133,-80,0},{-133,47,0},{15,47,0},{15,-32,0},{138,-32,0},{138,96,0},{237,96,0}};
V trailPoint(float t){t=sat(t)*6.99999f;int i=int(t);return mix(path21[i],path21[i+1],t-i);}
float mailProgress(float u){return s(11.37,13.34,u);}
V floorPlan(float x,float y,float u){
    V c=skyInk+V(9,65,86)*bell(hypotf(x,y)/330);
    c+=V(7,23,31)*edge(min(wavegrid(x,17),wavegrid(y,17)),.5);
    for(int i=0;i<6;i++)for(int j=0;j<3;j++){
       float d=boxD(x-(i-2.5f)*100,y-101*(j-1),44,44,6);
       c+=V(23,63,83)*(.4f*s(0,-3,d)+edge(d+1,1.4));
    }
    float u1=mailProgress(u)*7;
    for(int i=0;i<7;i++){
       V a=path21[i],b=path21[i+1],e=mix(a,b,sat(u1-i));
       c=mix(c,V(5,24,63),line(x,y,a.x,a.y,b.x,b.y,10));
       c=mix(c,V(56,156,199),line(x,y,a.x,a.y,b.x,b.y,3.7));
       if(u1>i)c=mix(c,gold,line(x,y,a.x,a.y,e.x,e.y,5.3));
    }
    for(int i:{0,3,7}){
       float r=hypotf(x-path21[i].x,y-path21[i].y);
       c=mix(c,i==7?mint:ice,edge(r-14,3.4f)+.8f*s(8,6,r));
       c+=ice*(.44f*edge(r-fmodf(u*51,45),1.4f));
    }
    return c;
}
// Low resolution land silhouettes on a sphere, latitude and longitude in degrees.
bool land21[360][180]={};
void coast(initializer_list<pair<int,int>> points){
  for(int x=0;x<360;x++)for(int y=0;y<180;y++){
    bool yes=false;
    auto l=*(points.end()-1);
    for(auto h:points){
       if((h.second>y-90)!=(l.second>y-90)&&x-180<(l.first-h.first)*(y-90-h.second)/float(l.second-h.second)+h.first)yes=!yes;
       l=h;
    }
    land21[x][y]|=yes;
  }
}
void makeEarth(){
  coast({{-18,15},{-8,34},{12,36},{19,31},{32,32},{43,12},{51,11},{42,-2},{34,-17},{35,-26},{20,-35},{11,-19},{12,1},{-9,5}});
  coast({{-10,36},{-9,43},{0,46},{-4,49},{7,55},{16,54},{7,61},{20,71},{29,69},{26,58},{42,67},{57,71},{71,68},{97,76},{116,72},{134,67},{158,70},{178,64},{163,56},{158,51},{148,59},{138,53},{130,44},{124,40},{119,26},{108,20},{105,8},{97,18},{89,22},{79,7},{69,23},{56,27},{53,18},{43,12},{32,32},{36,40},{21,41},{17,45},{16,38},{10,43},{2,43},{-4,36}});
  coast({{-168,64},{-143,70},{-116,68},{-97,74},{-88,71},{-95,57},{-79,61},{-59,52},{-75,43},{-81,31},{-83,23},{-87,30},{-96,28},{-94,17},{-78,9},{-99,16},{-121,38},{-124,54},{-149,61},{-161,57}});
  coast({{-80,10},{-62,9},{-47,0},{-35,-6},{-51,-23},{-58,-37},{-71,-54},{-76,-35},{-72,-21},{-81,-5}});
  coast({{112,-21},{127,-12},{139,-18},{144,-11},{154,-26},{148,-37},{126,-32},{115,-34}});
  coast({{-60,78},{-28,83},{-18,73},{-44,59},{-50,70}});coast({{-8,50},{-5,59},{1,52}});
  coast({{43,-15},{50,-12},{45,-25}});coast({{131,31},{144,44},{141,34}});coast({{97,4},{115,5},{118,-8},{106,-6}});
}
V showMaterial(const Object&o,V p,V world,V n,float nv,V r,float ao){
    float u=timeSec-20.f,x=p.x/o.r.x,y=p.y/o.r.y,z=p.z/o.r.z;
    int k=int(o.tag);
    float rim=sq(1-nv),gloss=powf(sat(dot(unit(V(-.47,.57,.74)),r)),22);
    V c;
    if(k==20&&z>.1)return screen(300*x,166*y,u)+ice*(.08f*rim);
    if(k==21&&y>.4){
        float a=315*x,b=174*z;
        if(abs(a)<284&&b<58&&b>-148){
            float d=boxD(wavegrid(a,37),wavegrid(b+6,34),16,14,3);
            return mix(V(37,84,146),V(8,22,47),s(0,-1,d))+ice*(.53f*edge(d+8,1.3f));
        }
        if(abs(a)<98&&b>74&&b<156)return V(51,104,157)+ice*(.8f*edge(abs(a)-93,2));
    }
    if(k==23&&z>.12){
       float a=x*160,b=y*109;
       V col=mix(V(84,179,244),white,s(-107,107,b));
       float border=abs(a)*.64f-9;
       col=mix(col,V(41,104,168),edge(border-b,4)+.74f*edge(-58-b-.5f*(abs(a)-107),3));
       if(b>border)col=V(209,247,255)+V(26,7,0)*y;
       float m=hypotf(a,b+9);
       col=mix(col,skyInk,s(44,39,m));
       col=lockMark(a*2.09,(b+6)*2.09,col,1,0);
       return col*(.8f+.2f*nv);
    }
    if(k==24&&z>.11)return floorPlan(323*x,175*y,u);
    if(k==25){
       float lon=atan2f(x,z)*180/pi+180,lat=asinf(clamp(y,-1.f,1.f))*180/pi+90;
       float grid=edge(min(wavegrid(lon,15),wavegrid(lat,15)),.17);
       float g=land21[int(lon)%360][min(179,int(lat))];
       c=mix(V(12,80,185),V(62,235,188),g);
       c=c*(.42f+.64f*sat(.5f+.68f*n.y-.4f*n.x)) + V(45,188,255)*(2.18*rim+.39f*grid);
       return c+white*(.65f*gloss);
    }
    if(k==30)return skyInk*(.9f+.12f*nv);
    if(k==22)return ice*(.87f+.35f*nv);
    if(k==28)return gold+V(45,51,137)*nv;
    c=k==26?V(226,243,255):k==27?gold:k==29?V(16,186,172):(k==20||k==23||k==24)?V(14,45,102):V(133,186,237);
    return (c*(.58+.43*sat(.4f+.68f*n.y-.47f*n.x))+ice*(.68f*rim)+white*.6f*gloss)*(1-.7f*ao);
}
