"""Construct one continuous 528-frame shot using the original city and rig."""
from pathlib import Path
import sys, runpy
src=Path(sys.argv[1]).resolve()
sys.argv[1]=str(src.parent/'V23')
runpy.run_path(str(src.parent/'V23/prepare.py'))
def patch(file,a,b):
    p=Path(file)
    text=p.read_text()
    if text.count(a)!=1: raise ValueError((file,a))
    p.write_text(text.replace(a,b))
patch('space.hpp','words[120]','words[528]')
patch('robot.hpp','words[clamp(frame,0,119)]','words[clamp(frame,0,527)]')
patch('robot.hpp','float t23=t-56.f;', 'float t23=t-(38.f+416.f/24);')
patch('robot.hpp','wave=.56f*bump(.475,.80,.86,1.30,t23);',
      'wave+=.56f*bump(.475,.80,.86,1.30,t23);')
patch('robot.hpp','if(!icon){\n        wave+=','if(!icon&&t23>=0){\n        wave+=')
patch('material.hpp','float sec=timeSec-56;','float sec=timeSec-(38.f+416.f/24);')
Path('film.cpp').write_bytes((src/'film.cpp').read_bytes())
