"""Continue the scene of V20 in an isolated build directory."""
from pathlib import Path
import sys, runpy
src=Path(sys.argv[1]).resolve()
sys.argv[1]=str(src.parent/'V20')
runpy.run_path(str(src.parent/'V20/prepare.py'))
def patch(name,*pairs):
    p=Path(name)
    txt=p.read_text()
    for a,b in pairs:
        if txt.count(a)!=1: raise ValueError((name,a))
        txt=txt.replace(a,b)
    p.write_text(txt)
def use(n):return (src/n).read_text()
patch('space.hpp',('words[480]','words[432]'),
      ('+.48f*pulse(t,6.84,.11)', '+.41f*pulse(t,22.36,.11)+.32f*pulse(t,25.13,.1)+.46f*pulse(t,27.8,.15)+.34f*pulse(t,31.55,.14)+.29f*pulse(t,36.48,.14)'))
patch('city.hpp',('18.86f})','18.86f,22.36f,25.13f,27.8f,31.55f,36.48f})'),
      ('at==18.86f','at==18.86f||at==22.36f||at==27.8f||at==36.48f'),
      ('.67f-.023f*t','.67f-.023f*min(t,20.f)+.14f*s(20,33,t)'),
      ('1390+64*t,285+32*sinf(3*t)-14*t,.34f','1390+64*t-3760*s(21,41,t),245+32*sinf(3*t)-14*min(4.f,t-20),.34f'))
patch('chase.hpp',('19.63f})','19.63f,21.37f,22.36f,25.13f,27.8f,31.55f,34.15f,35.94f,36.48f})'))
a,b=use('gesture.inc').split('// FACE')
patch('robot.hpp',('words[clamp(frame,0,479)]','words[clamp(frame,0,431)]'),
      (' V head,body,antenna;',' V head,body,antenna,pad,wristP,tip;'),
      ('   const float u=216,',use('reach.inc')+'\n    const float u=216,'),
      ('   auto at=[&](V p)',use('hand.inc')+'\n    auto at=[&](V p)'),
      ('    auto at=[&](V p){return wrist+palm*p;};','    auto at=[&](V p){return wrist+palm*p;};\n    if(side){pad=project(at({0,44,39}));wristP=project(wrist);}'),
      ('        base=to;','        if(side&&i==0&&n==2)tip=project(to);\n        base=to;'),
      ('    if(icon)lean=wave',a+'\n    if(icon)lean=wave'),('    helmet(t);',b+'\n    helmet(t);'))
patch('material.hpp',('V shade(int id,',use('design.hpp')+'\nV shade(int id,'),
      (' if(o.mat==BOLT){',' if(o.mat==BOLT&&o.tag>=20)return showMaterial(o,P,world,n,nv,r,occlusion);\n if(o.mat==BOLT){'),
      (' if(o.mat==HEAD&&P.z>0)', ' colour+=V(0,77,112)*(sq(sat(n.x))*.7f*s(30,280,world.x)*bump(20.55,21.2,36.7,37.8,timeSec));\n if(o.mat==HEAD&&P.z>0)'))
for name in ('projection.hpp','film.cpp'):
    Path(name).write_text(use(name))
