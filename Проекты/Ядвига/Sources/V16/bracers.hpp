#pragma once
// Cylindrical forearms. The local abscissa is measured from the new wrist
// toward the elbow. Both the exposed wrist and the cuff use that same frame.
Matted sleeved(P p,int side){
 const Chain &a=arms[side];
 P d=p-flat(a.held);
 double l=d.x*a.along.x+d.y*a.along.y;
 double y=d.x*a.across.x+d.y*a.across.y;
 double f=l/a.foreSpan;
 // Transfer the upper arm and elbow from the corresponding plate. The
 // original closed fist is completely absent in the wrist region.
 double keep=s(side?.43:.36,side?.80:.74,f);
 P uv=a.inverse(p,side);
 const Plate &pic=side?frontArm:farArm;
 Matted old;
 if(keep>0.)old=pic.at(uv);
 if(!side&&uv.y>610){
    double lip=651.5-.625*(uv.x-440.);
    old=old*lerp(1.,s(lip+1.5,lip-.75,uv.y),s(467.,443.,uv.x)*s(382.,399.,uv.x));
 }
 if(keep>=1.)return old;
 double reach=l+a.handSpan;
 if(reach< -4.||abs(y)>66.)return old*keep;
 double R0=side?33.0:29.0;
 double radius=R0+(side?17.:9.)*s(.06,.58,f)+(side?3.:1.5)*s(.55,.96,f);
 double j=y/radius;
 // Perspective on the opening, shallowest along the two silhouettes.
 double t=cuffDistance(side,l,y);
 double oldT=l+sqrt(sat(1.-sq(j)))*(side?8.:12.);
 double join=side?1.:s(15.,27.,l);
 t=side?oldT:lerp(t,oldT,join);
 radius+=2.*G((t-5.)/4.2)+1.25*G((t-17.)/4.);
 double fill=s(radius+1.,radius-.83,abs(y));
 if(!fill)return old*keep;
 double n=y/radius,lit=G((n+.51)/.51);
 double tilt=side?.035:-.18;
 double bright=(side?.70:.57)+.36*lit-.31*s(.32,1.,n);
 // Soft heel of the hand. The pad extends well under both the palm and
 // the end of the armour. It never depends on transparency in the plate.
 double centre=side?0.:a.offset(l);
 double off=y-centre+(side?1.6:-.7)*s(0.,-20.,l);
 double pad=s(1.,-.93,abs(off)-wristRadius(side,l,a.handSpan))*s(-3.,9.,reach);
 Col flesh=wristShade(side,l,y-centre,a.handSpan);
 double metal=s(-.8,.73,t);
 // Sample only unoccluded metal from the original gauntlet. Map by
 // circumference so the ridges, specular and red seams follow the arm.
 double v=clamp(n,-.96,.96);
 P tex;
 if(side){
    double x=418.+197.*f;
    tex={x,761.+.20*(x-418.)+(38.+9.*s(.05,.58,f))*v};
 }else{
    // The cuirass stays fixed. Torsion in the bracer fades by the elbow.
    double twist=.32*(angle()-.13)*s(.76,0.,f);
    v=sin(asin(v)+twist);
    tex=lerp({374.,645.},{427.,601.},f)+P{19.,20.}*v;
 }
 auto sample=pic.at(tex);
 Col coat=sample.col*(1./max(.04,sample.alpha));
 coat=mix({64.,51.,64.},coat,s(.18,.94,sample.alpha));
 coat=coat*(.56+.49*bright)+Col{21.,26.,38.}*lit;
 // Rounded gunmetal lip, elastic joint, twin raised ribs and a narrow
 // crimson inlay. Highlights track the changing tangent of the wrist.
 double shine=G((n+.63+tilt)/.18)+.46*G((n-.79)/.08);
 double edge=G((t-1.3)/.91)+.65*G((t-6.5)/.71)+.79*G((t-14.4)/1.4);
 Col graphite=(Col{33,23,33}+Col{43,42,54}*shine)*(bright*(.61+.41*G((t-3.)/3.2)));
 graphite=graphite+Col{94,83,96}*(edge*(.29+.76*shine+.19*lit));
 graphite=graphite+Col{166,12,19}*((G((t-9.8)/1.27)+.26*G((t-9.8)/3.9))*(.54+.39*lit));
 Col armour=mix(graphite,coat,s(14.5,19.,t));
 armour=armour+Col{79.,10.,6.}*(G((n+.87)/.088)*s(.7,.09,f));
 // The inside wall sits behind the skin. Overlap the cut with the
 // existing painted fabric rather than adding a separate metallic band.
 if(!side&&l<27.){
   double z=cuffDistance(0,l,y),h=G((z-2.3)/1.85);
   double reflected=G((n+.58)/.57)+.44*G((n-.72)/.26);
   double warm=G((z-5.8)/1.64);
   Col lip=coat*(.51+.49*s(1.,12.,z))+
     (Col{63,39,44}*lit+Col{42,14,12}*shine+Col{38,7,7})*h+
     Col{103,7,9}*(warm*(.47+.5*reflected));
   lip=lip*(1.-.35*G(z/1.15)-.27*G((z-8.7)/1.38));
   armour=mix(lip,armour,join);
 }
 double wm=fill*metal,wp=pad*(1.-wm);
 Matted finish={armour*wm+flesh*wp,wm+wp};
 if(!side&&l<20.){
   double wall=l+2.5+guardDepth(y);
   double a0=fill*s(-1.2,.45,wall);
   Col lining=Col{23,10,15}+Col{25,13,18}*sq(n)+
     Col{82,17,13}*(G((wall-1.8)/1.5)*(.17+.72*lit));
   finish=finish.over({lining*a0,a0});
 }
 // Carry the plate through the interior of the arm.
 // Ease only where the original limb grows into the elbow. Avoid
 // a hard cut of the tube or a fringe of the plate in empty space.
 auto joined=old.over(finish);
 auto both=finish*(1.-keep)+joined*keep;
 return both*(1.-s(.55,.74,f))+old*s(.55,.74,f);
}
