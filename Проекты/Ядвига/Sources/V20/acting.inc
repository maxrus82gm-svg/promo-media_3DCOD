    // Continue the same rig from the extended hand at 07.50.
    // Turn the eyes first, then the neck and shoulders. Track the scout's arc.
    float incoming=B(9.96,10.51,11.88,12.69);
    float upLook=B(11.88,12.46,12.82,13.53);
    float streak=B(13.42,13.77,14.11,14.62);
    float resolve=B(16.84,17.65,19.4,20.42);
    float listen=B(8.25,8.77,9.36,9.75);
    float alarm=P(13.96,.3)+.56f*P(14.52,.3);
    if(!icon && t>=7.5f){
        float k=S(7.55,8.8);
        ask=1-S(7.55,8.8)+.85f*B(14.76,15.54,16.25,17.15);
        hand=.86f*B(17.10,17.75,18.04,18.85);
        lean=mix(lean,.18f+.32f*listen-.28f*alarm+.52f*resolve+.13f*sin(t*3),k);
        turn=mix(turn,-.12f*listen-.56f*incoming+.49f*B(12.24,12.83,13.,13.68)
                  -.17f*streak+.43f*P(14.54,.35f)+.08f*sinf(2.9f*t)+.08f*resolve,k);
        nod=mix(nod,.73f*P(9.36,.18)+.5f*P(11.66,.2)-.56f*upLook+1.32f*alarm+
            .87f*P(15.61,.25)+.7f*P(16.64,.22)+.9f*P(17.86,.23)+.9f*P(19.25,.20),k);
        pitch=mix(pitch,.017f-.092f*nod-.13f*upLook+.105f*alarm+.065f*incoming+.03f*sin(t*2.5f),k);
        roll=mix(roll,.047f*sinf(t*3.1f)+.12f*incoming-.08f*upLook-.11f*streak+.05f*resolve,k);
    }
    if(!icon && t>13) {
        // Anticipation, then a slight duck under the pair.
        lean-=.27f*alarm;
    }
// EXPRESSIONS
    if(!icon&&t>=7.5f){
       float k=S(7.55,8.75);
       blink=max(blink,s(.06f,.85f,max({P(7.79,.048),P(8.8,.06),P(11.47,.048),
                   P(13.98,.105),P(14.56,.064),P(16.94,.056),P(18.21,.05),P(19.69,.06)})));
       gx=mix(gx,-.75f*B(9.87,10.08,11.92,12.46)+.86f*B(12.28,12.61,12.95,13.42)
             -.79f*B(13.31,13.52,13.78,14.09)+.83f*B(14.01,14.39,14.7,15.16)-.14f*sin(t*3),k);
       gy=mix(gy,.08f+.31f*incoming+.88f*upLook+.59f*streak+.25f*P(14.53,.29)-.18f*P(17.72,.35),k);
       smile=mix(smile,.12f+.16f*incoming+.69f*S(16.92,17.74)-.15f*P(18.41,.24),k);
       worry=mix(worry,.57f+.21f*incoming+.36f*B(12.21,13.26,15.55,16.93)-.42f*S(16.97,17.79),k);
       mouth=max(mouth,.25f*P(12.98,.14)+.21f*P(8.85,.16));
    }
