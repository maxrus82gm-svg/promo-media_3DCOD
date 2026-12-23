    float a25=t-70;
    auto tock=[&](float at,float w){return pulse(a25,at,w);};
    float partner=bump(15.9,17.4,25.36,26.56,a25);
    float find=bump(29.99,30.46,30.87,31.56,a25);
    float follow=bump(31.20,31.84,32.03,32.78,a25);
    float give=bump(33.86,34.62,34.79,35.4,a25)+.5f*bump(36.88,37.44,37.68,38.07,a25);
    wave=bump(37.71,38.36,39.65,40.26,a25);
    ask=.53f*bump(19.16,19.65,20.34,20.99,a25)+.86f*bump(26.68,27.51,29.5,30.23,a25);
    hand=.65f*bump(20.68,21.42,22.48,23.07,a25);
    turn=.46f*partner-.07f*tock(18.77,.29)+.055f*sinf(2.01*a25)+.72f*find-.49f*follow;
    roll=-.164f*partner+.116f*tock(19.35,.42)+.063f*sinf(a25*3.16)+.154f*find-.16f*follow+.083f*wave;
    nod=.66f*tock(18.45,.18)+.74f*tock(20.14,.24)+.95f*tock(23.53,.21)+.58f*tock(25.62,.28)
        +.8f*tock(27.37,.19)+.78f*tock(28.72,.21)+.59f*tock(29.88,.24)+.79f*tock(32.62,.26)+.61f*tock(36.19,.27)+.66f*tock(38.72,.2);
    pitch=.058f*nod-.13f*partner+.17f*find+.16f*follow+.215f*give+.015f*cosf(4.5f*a25);
    lean=.37f*partner+.49f*tock(27.47,.72)+.42f*give+.46f*tock(35.8,.64);
// FACE
    blink=0;
    for(float b:{17.77f,18.67f,20.54f,22.79f,24.69f,26.02f,27.77f,29.48f,30.09f,31.39f,32.41f,34.14f,36.99f,37.8f,39.44f})
       blink=max(blink,s(.05,.9,tock(b,.056)));
    smile=sat(.31f+.67f*s(19.88,21.05,a25)-.61f*bump(30,30.24,31.98,32.78,a25));
    worry=sat(.61f*partner*s(22,20,a25)+.71f*bump(30.08,30.29,32.22,32.83,a25));
    gx=.73f*partner+.12f*sinf(3.4f*t)+.91f*bump(29.83,30.12,30.73,31.34,a25)-.94f*bump(31.01,31.59,31.97,32.54,a25);
    gy=.24f*partner-.6f*give-.52f*(find+follow)+.05f*cosf(3.8f*t);
    mouth=max(line.open,.39f*tock(31.26,.36));
