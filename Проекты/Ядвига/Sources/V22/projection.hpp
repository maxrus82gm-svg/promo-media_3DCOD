// The figure, the wall of the airlock and its lettering all have different depth.
float vis(float u){return s(.24f,.93f,u);}
V locator(float u){
    float steady=s(5.1,6.26,u);
    return {1369+18*sinf(u*1.9f)*(1-steady),427+14*cosf(2.1f*u)*(1-steady),0};
}
void cone(Frame&dst,float u,V pad){
    blank(dst);float a=vis(u);if(a<.002)return;
    V c=locator(u),origin(pad.x,pad.y-10,0);
    V target(c.x,c.y+251,0);
    V ring=mix(origin,target,.9f);
    float tilt=.041f*sinf(u*2.5);
    float beamOn=bump(.34,.88,15.64,16.5,u);
    glow(dst,c.x,c.y,415,336,V(0,24,57),.72*a);
    glow(dst,c.x,c.y,332,267,V(19,143,214),.36*a);
    glow(dst,target.x,target.y+41,225,26,cyan,.29*a);
    for(int k=0;k<3;k++)orbit(dst,target,(218+44*k)*a,(22+4*k)*a,u*(k==1?-2:2)+k,ice,a*(.88-.23*k),tilt,k==0?tau:4.89f);
    if(beamOn>0){
        for(int k=0;k<29;k++){
           float j=k/28.f-.5f; V dest=mix(target+V(j*451,23*sinf(k*.31),0),c,.21f);
           beam(dst,origin,dest,6,cyan,beamOn*(.049+.023*cosf(3*k+9*u)));
        }
        glow(dst,origin.x,origin.y,43,25,ice,beamOn*.9);
        beam(dst,origin,ring,2.6,ice,.25*beamOn);
    }
    for(int i=0;i<68;i++){
        float life=fmodf(u*.56f+rnd(i+101),1.f),x=(rnd(i*37)-.5)*749;
        float y=target.y-522*life;
        glow(dst,target.x+x,y,2,4,ice,a*.89f*bump(0,.16,.74,1,life));
    }
}
float envelope(int i,float t){return i?s(2.73f+.177f*i,3.13f+.177f*i,t):s(.27,1.04,t);}
float signOn(float u){return bump(6.46,6.72,12.98,13.49,u);}
float mapOn(float u){return s(13.18,13.87,u);}
float consoleOn(float u){return bump(8.43,9.05,12.86,13.28,u);}
float slotOn(float u){return bump(10.71,11.28,12.98,13.3,u);}
V numberPos[7];float numSize[7];
int countNow;float nearest;
V codePt;
void letters(Frame&dst,float u){
    for(int i=0;i<7;i++)numSize[i]=0;
    countNow=0;nearest=10000;
    if(u<.268||u>=6.50)return;
    float group=s(2.39,3.26,u);
    V c=locator(u);
    for(int i=0;i<7;i++){
        float birth=envelope(i,u);
        float sink=s(5.64f+.048f*i,6.17f+.048f*i,u);
        float q=i?1:group;
        float k=birth*mix(1.41f,.508f,q)*(1-.85f*sink);
        k*=1+.066f*pulse(u,i?3.16f+.177f*i:1.09f,.13f);
        if(birth>.97f && sink<.05f)countNow++;
        if(k<.008)continue;
        float row=i<4?-95:103;
        float col=i<4?(i-1.5f)*186:(i-5)*186;
        float X=mix(c.x+q*col,1369.f+72*(i-3),i<4?sink:s(0,.81f,sink));
        float Y=mix(c.y+q*row+(1-q)*(55+53*pulse(u,1.92f,.49f))+54*(1-birth),166.f,(i<4?sink:s(.14f,1,sink)));
        float a=.037f*sinf(u*2.84f+i)*q-.129f*(1-q)+.4f*(1-birth);
        float yaw=.21f*sinf(2.43f*u+i*.3f)*(.9f-.47f*q)+.78f*(1-birth);
        float op=i?0:bump(1.00,1.50,2.42,2.87,u);
        M turn=ry(yaw)*rz(a)*rx(-.09f*op);
        Model letter(X,Y,16,turn,k);
        letter.piece({0,0,-13},{167,112,9},22,{},.105f,68);
        letter.piece({0,0,3},{162,108,13},31,{},.109f,64);
        V center=letter.pt({0,-15,17});
        numberPos[i]=center;numSize[i]=k*(1-op)*(1-sink);
        if(!i && op>.01){
            // The card rises out of the pocket, behind the facing.
            letter.piece({0,58+53*op,-48},{124,50*op,5},33,{},.14f);
            V p=letter.pt({0,45+168*op,-36});
            float h=op*1.26f;
            Model piece(p.x,p.y,-23,rz(.05f+.2f*sinf(u*4))*ry(.45f*sinf(u*3)),h);
            piece.piece({0,0,0},{63,60,15},32,{},.18);
            piece.piece({0,63,0},{23,26,14},32,{},.84);
            piece.piece({64,-5,0},{24,24,14},32,{},.89);
            piece.piece({-60,0,11},{21,21,10},33,{},.91);
            piece.piece({0,0,15},{21,21,3},33,rz(.78),.35);
            piece.piece({0,0,19},{10,10,3},22,rz(.78),.35);
            codePt=p;
        }
    }
    for(int i=0;i<7;i++)for(int j=i+1;j<7;j++){
       if(numSize[i]>.4f&&numSize[j]>.4f)nearest=min(nearest,hypotf(numberPos[i].x-numberPos[j].x,numberPos[i].y-numberPos[j].y));
    }
}
void gate(float u){
    float appear=bump(5.86,6.55,12.98,13.55,u);
    if(appear<.007)return;
    float x=1369,y=456;
    Model door(x,y,-159,{},appear);
    door.piece({0,0,-13},{295,207,17},33,{},.16f,64);
    door.piece({0,0,3},{248,174,7},22,{},.064f);
    door.piece({0,0,13},{237,165,13},34,{},.088f,66);
    for(float side:{-1.f,1.f}){
       door.piece({side*285,-3,22},{38,207,28},35,{},.2f);
       door.piece({side*283,-181,12},{53,31,38},40,{},.29f);
       door.piece({side*244,-4,28},{4,165,6},38);
       door.piece({side*309,-3,27},{2,119,5},22);
    }
    door.piece({0,-190,61},{308,16,58},33,{},.19f);
    door.piece({0,-196,88},{240,3,34},22,{},.15f);
    door.piece({0,207,27},{340,54,25},33,{},.21f);
    door.piece({0,207,49},{329,47,11},37,{},.15f);
    for(int i=0;i<7;i++){
        float lit=s(6.04f+.048f*i,6.19f+.048f*i,u);
        door.piece({72.f*(i-3),271,20},{27,6,12},33);
        if(lit>.01)door.piece({72.f*(i-3),271,31},{24*lit,4,6},39);
    }
}
void route(float u){
    float h=mapOn(u);if(h<.004)return;
    V c=locator(u);
    Model m(c.x,c.y+24,-167,ry(-.06+.07*sinf(2.3*u))*rx(.45f*(1-h))*rz(.112f*(1-h)),h*1.042f);
    m.piece({0,0,0},{329,183,11},38,{},.12);
    m.piece({0,0,11},{324,179,6},36,{},.115f);
    Model label(c.x,212,-206,{},h);
    label.piece({0,0,-1},{312,43,13},37,{},.31f);
}
void props(Frame&dst,float u,int aa){
    blank(dst);
    init(1,0,0,aa);letters(dst,u);gate(u);route(u);
    if(!obj.empty())finish(dst);
}
void lights(Frame&dst,V lamp,V pad,float u,float scl,float voice){
    blank(dst);
    glow(dst,lamp.x,lamp.y,59*scl,59*scl,{56,199,255},.22+.08*sinf(5*(38+u))+.12*voice);
    glow(dst,lamp.x-5,lamp.y-9,77*scl,2.5f,{145,235,255},.32f*voice);
    float a=bump(.33,1.02,15.8,16.52,u);
    glow(dst,pad.x,pad.y,61,28,cyan,.55*a);
    glow(dst,pad.x,pad.y-18,34,12,ice,.73*a);
    V c=locator(u);
    for(float at:{.86f,2.58f,6.28f,8.28f,13.5f,16.26f}){
       float g=pulse(u,at,.122f);
       glow(dst,c.x,c.y-8,336,3,cyan,g*.69f);
       glow(dst,c.x,c.y-8,95,39,ice,g*.28f);
    }
    float op=bump(1.4,1.81,2.22,2.41,u);
    if(op>.002){
       glow(dst,codePt.x,codePt.y,126,86,gold,.17*op);
       for(int i=0;i<11;i++){
          float theta=6.283f*i/11;
          glow(dst,codePt.x+137*cosf(theta),codePt.y+111*sinf(theta),4.2,4.2,gold,op*(.61+.35*sinf(i*11+u*21)));
       }
    }
    if(u>5.59&&u<6.71)for(int i=0;i<7;i++){
       float sink=s(5.64f+.048f*i,6.17f+.048f*i,u);
       if(sink>.01f&&sink<.99f){
          V p=numberPos[i];p.z=0;
          glow(dst,p.x,p.y,38,27,ice,.40f);
       }
       glow(dst,1369.f+72*(i-3),177,34,13,gold,pulse(u,6.17f+.048f*i,.11f));
    }
    glow(dst,1369,455,204,132,ice,.49*pulse(u,8.19,.24));
}
void type(Draw&d,const char* str,float x,float y,float size,V col,float a){
    cairo_select_font_face(d.cr,"DejaVu Sans",0,1);
    cairo_set_font_size(d.cr,size);
    Ext e; cairo_text_extents(d.cr,str,&e);
    d.color(col,a);
    cairo_move_to(d.cr,roundf(x-e.x-e.w/2),roundf(y-e.y-e.h/2));
    cairo_show_text(d.cr,str);
}
void rectangle(Draw&d,float x,float y,float w,float h,float r,V col,float a,float weight=0){
    if(a<.001)return;
    d.color(col,a);
    cairo_new_path(d.cr);
    cairo_arc(d.cr,x+w-r,y-h+r,r,-pi/2,0);
    cairo_arc(d.cr,x+w-r,y+h-r,r,0,pi/2);
    cairo_arc(d.cr,x-w+r,y+h-r,r,pi/2,pi);
    cairo_arc(d.cr,x-w+r,y-h+r,r,pi,1.5*pi);
    cairo_close_path(d.cr);
    if(weight){cairo_set_line_width(d.cr,weight);cairo_stroke(d.cr);}else cairo_fill(d.cr);
}
void readouts(Frame&dst,float u){
    blank(dst); if(u<.28)return;
    Draw d(dst);
    for(int i=0;i<7;i++){
        float a=numSize[i];V p=numberPos[i];
        if(a<.019)continue;
        if(i==0&&u<2.5){
           float fade=1-s(1.04,1.51,u);
           d.arc(p.x,p.y,39*a,0,skyInk,fade);
           d.arc(p.x,p.y,35*a,4*a,gold,fade);
           if(a>.25)type(d,"1",p.x,p.y,43*a,white,fade);
        }else{
           d.arc(p.x,p.y,53*a,0,skyInk);
           d.arc(p.x,p.y,49*a,5*a,gold);
           if(a>.12)type(d,to_string(i+1).c_str(),p.x,p.y,67*a,white,s(.07,.24,a));
        }
    }
    float on=signOn(u),h=mapOn(u);
    if(on>0){
        float k=bump(5.86,6.55,12.98,13.55,u);
        type(d,"ЦИФРОВОЙ ШЛЮЗ",1369,456-211*k,51*k,ice,on);
    }
    float c=consoleOn(u);
    if(c>.003){
        float x=1369,y=431-21*s(10.17,10.94,u);
        float r=116-32*s(10.1,10.95,u);
        d.arc(x,y,r+12,0,skyInk,.88*c);
        d.arc(x,y,r+10,2,ice,c);
        d.arc(x,y,r-27,2,cyan,.75*c);
        for(int i=0;i<36;i++){
            float angle=i*tau/36+.32*u;
            float a=r-32,b=r-(i%3?35:41);
            d.line(x+a*cosf(angle),y+a*sinf(angle),x+b*cosf(angle),y+b*sinf(angle),2,ice,c);
        }
        for(int i=0;i<8;i++){
            float m=i*pi/4+2.94*s(8.38,10.87,u)+.55*s(10.87,11.52,u)-pi/2;
            float px=x+(r-9)*cosf(m),py=y+(r-9)*sinf(m);
            if(i%3==0) d.arc(px,py,7,3,i==0?gold:ice,c);
            else if(i%3==1) rectangle(d,px,py,6,6,1,ice,c,3);
            else{
               d.line(px-7,py+6,px,py-7,3,gold,c);d.line(px,py-7,px+7,py+6,3,gold,c);
               d.line(px+7,py+6,px-7,py+6,3,gold,c);
            }
        }
        // Key symbol. No letters from the answer are ever drawn.
        float angle=.07f-1.03f*s(8.66,10.08,u)+.94f*s(10.04,10.87,u);
        cairo_save(d.cr);cairo_translate(d.cr,x,y);cairo_rotate(d.cr,angle);
        cairo_scale(d.cr,r/113,r/113);
        d.arc(-30,0,23,12,gold,c);
        d.line(-6,0,53,0,13,gold,c);d.line(48,0,48,18,10,gold,c);d.line(27,0,27,14,9,gold,c);
        cairo_restore(d.cr);
    }
    float e=slotOn(u);
    if(e>.01){
        rectangle(d,1369,554,201,38,13,{5,17,38},e);
        rectangle(d,1369,554,201,38,13,ice,e,3);
        d.line(1197,533,1197,575,4,mint,e*(.4+.6f*sat(.64f+.75f*sinf(9*u))));
    }
    if(h>.38)type(d,"МАРШРУТНЫЙ ЛИСТ",1369,212,45*h,white,s(.38,.91,h));
}
}
