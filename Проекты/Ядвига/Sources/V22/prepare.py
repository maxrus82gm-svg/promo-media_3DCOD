"""Continue V21 in an isolated build directory."""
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
def old(n):return (src.parent/'V21'/n).read_text()
patch('space.hpp',('words[480]','words[432]'),
      ('+.48f*pulse(t,6.84,.11)', '+.41f*pulse(t,22.36,.11)+.32f*pulse(t,25.13,.1)+.46f*pulse(t,27.8,.15)+.34f*pulse(t,31.55,.14)+.29f*pulse(t,36.48,.14)+.27f*pulse(t,39.7,.12)+.21f*pulse(t,44.13,.14)+.26f*pulse(t,50.29,.16)+.21f*pulse(t,53.32,.12)'))
patch('city.hpp',('18.86f})','18.86f,22.36f,25.13f,27.8f,31.55f,36.48f,39.7f,44.13f,50.29f,53.32f})'),
      ('at==18.86f','at==18.86f||at==22.36f||at==27.8f||at==36.48f||at==39.7f||at==50.29f'),
      ('.67f-.023f*t','.67f-.023f*min(t,20.f)+.14f*s(20,33,t)'),
      ('1390+64*t,285+32*sinf(3*t)-14*t,.34f','1390+64*t-3760*s(21,41,t)+127*(t-38)*s(38,44,t),245+32*sinf(3*t)-14*min(4.f,t-20),.34f+.09f*s(39,49,t)'))
patch('chase.hpp',('19.63f})','19.63f,21.37f,22.36f,25.13f,27.8f,31.55f,34.15f,35.94f,36.48f,38.91f,39.7f,44.13f,46.94f,49.33f,50.29f,53.32f})'))
a,b=old('gesture.inc').split('// FACE')
move,face=use('gesture.inc').split('// FACE')
a+=move
b+=face
patch('robot.hpp',('words[clamp(frame,0,479)]','words[clamp(frame,0,431)]'),
      (' V head,body,antenna;',' V head,body,antenna,pad,wristP,tip;'),
      ('   const float u=216,',use('reach.inc')+'\n    const float u=216,'),
      ('   auto at=[&](V p)',old('hand.inc')+'\n    auto at=[&](V p)'),
      ('    auto at=[&](V p){return wrist+palm*p;};','    auto at=[&](V p){return wrist+palm*p;};\n    if(side){pad=project(at({0,44,39}));wristP=project(wrist);}'),
      ('        base=to;','        if(side&&i==0&&n==2)tip=project(to);\n        base=to;'),
      ('sinf(9.6f*(t-.66f))*bump(.34,.76,1.8,2.43,t)','sinf(12.f*(t-54.30f))*bump(54.35,54.78,55.24,55.67,t)'),
      ('    if(icon)lean=wave',a+'\n    if(icon)lean=wave'),('    helmet(t);',b+'\n    helmet(t);'))
patch('material.hpp',('V shade(int id,',old('design.hpp').replace('int k=int(o.tag);', 'int k=int(o.tag);\n    if(k>=31)return newPaint(k,x,y,z,n,nv,u-18);').replace('V showMaterial(',use('surface.hpp')+'\nV showMaterial(')+'\nV shade(int id,'),
      (' if(o.mat==BOLT){',' if(o.mat==BOLT&&o.tag>=20)return showMaterial(o,P,world,n,nv,r,occlusion);\n if(o.mat==BOLT){'),
      (' if(o.mat==HEAD&&P.z>0)', ' colour+=V(0,77,112)*(sq(sat(n.x))*.7f*s(30,280,world.x)*bump(38.31,39.08,54.09,55.34,timeSec));\n if(o.mat==HEAD&&P.z>0)'))
base=old('projection.hpp').split('float vis(')[0]
Path('projection.hpp').write_text(base+use('projection.hpp'))
Path('film.cpp').write_text(use('film.cpp'))
