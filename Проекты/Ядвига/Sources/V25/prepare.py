"""Compose the three existing rigs inside the scratch build only."""
from pathlib import Path
import sys,runpy
src=Path(sys.argv[1]).resolve()
sys.argv[1]=str(src.parent/'V22')
runpy.run_path(str(src.parent/'V22/prepare.py'))
def patch(file,a,b):
    p=Path(file)
    text=p.read_text()
    if text.count(a)!=1:raise ValueError((file,a))
    p.write_text(text.replace(a,b))
def use(n):return (src/n).read_text()
patch('space.hpp','words[432]','words[960]')
patch('robot.hpp','words[clamp(frame,0,431)]','words[clamp(frame,0,959)]')
for code,before in zip(use('acting.inc').split('// FACE'),
                       ('    if(icon)lean=wave=ask=hand=nod=0;', '    helmet(t);'),strict=True):
    patch('robot.hpp',before,code+'\n'+before)
patch('robot.hpp','    const float u=216,',"""
    float carry=bump(33.78,34.81,37.11,38.08,t-70);
    float hold=bump(34.25,35.68,36.73,37.83,t-70);
    target=mix(target,V(202*sign,-571+145*hold,224+95*hold),carry);
    const float u=216,""")
patch('robot.hpp','    auto at=[&](V p)',"""
    if(carry>.001){
       M grip=ry(-1.48f*sign)*rx(-.095f);
       palm={unit(mix(palm.a,grip.a,carry)),unit(mix(palm.b,grip.b,carry)),unit(mix(palm.c,grip.c,carry))};
    }
    auto at=[&](V p)""")
patch('robot.hpp','      M joint=palm*','      curl=mix(curl,.047f,carry);\n      M joint=palm*')
patch('robot.hpp','    orb(thumb,21,TRIM);','    if(carry>.4f)tm=palm*rz(sign*.98f)*rx(.34f);\n    orb(thumb,21,TRIM);')
patch('robot.hpp','    float wave= sinf(12.f*(t-54.30f))*bump(54.35,54.78,55.24,55.67,t);',
'    float wave=sinf(9.55f*t)*bump(107.41,107.95,109.81,110.2,t);')
pivot=' if(o.mat==BOLT&&o.tag>=20)'
patch('material.hpp',pivot,use('paint.inc')+'\n'+pivot)
patch('material.hpp','return screen(300*x,166*y,u)','return screen(300*x,166*y,3.62f)')
patch('material.hpp','c=lockMark(X*.94f,(Y-8)*.94f,c,lock,1-s(3.12,3.38,u));',"""
    float open=s(2.29,2.55,timeSec-70);
    c=lockMark(X*.94f,(Y-8)*.94f,c,lock,open);
    c+=mint*(.31*open*edge(d+6,8));""")
patch('material.hpp','V c=mix(base,mix(V(143,218,255),white,',"""h*=1-open*s(6,19,X)*s(50,23,Y);
    V c=mix(base,mix(V(143,218,255),white,""")
for n in ('film.cpp','magic.hpp','actors.hpp'):
    Path(n).write_text(use(n))
v=src.parent/'V04'
base=(v/'shot.cpp').read_text().split('#include "stage.hpp"')[0]
base=base.replace('using namespace std;', 'using namespace std;\nnamespace Kind25 {')
Path('good.cpp').write_text(base+'#include "rig.hpp"\n'+use('good.inc'))
