"""Extend the previous shot in the temporary build directory only."""
import sys, runpy
from pathlib import Path
src=Path(sys.argv[1]).resolve()
sys.argv[1]=str(src.parent/'V22')
runpy.run_path(str(src.parent/'V22/prepare.py'))
def patch(n,a,b):
    p=Path(n)
    raw=p.read_text()
    if raw.count(a)!=1:raise ValueError((n,a))
    p.write_text(raw.replace(a,b))
patch('space.hpp','words[432]','words[120]')
patch('robot.hpp','words[clamp(frame,0,431)]','words[clamp(frame,0,119)]')
for code,before in zip((src/'gesture.inc').read_text().split('// FACE'),
                       ('    if(icon)lean=wave=ask=hand=nod=0;', '    helmet(t);'),strict=True):
    patch('robot.hpp',before,code+'\n'+before)
pivot=' if(o.mat==HEAD&&P.z>0)'
patch('material.hpp',pivot,'''
 float sec=timeSec-56;
 float rim=sat(.17f+n.x*.80f+n.y*.72f-n.z*.36f);
 colour+=V(145,31,20)*(sq(rim)*pulse(sec,.418f,.103f));
 colour+=V(57,169,219)*(rim*(.84f*pulse(sec,.55f,.14f)+.47f*pulse(sec,.79f,.25f)));
'''+pivot)
for name in ['film.cpp','shield.hpp']:
    Path(name).write_text((src/name).read_text())
