"""Use the project's V17 renderer in an isolated build directory."""
from pathlib import Path
import sys
s=Path(sys.argv[1]).absolute()
v=s.parent/'V17'

def patch(name,*edits):
    code=(v/name).read_text(encoding='utf8')
    for a,b in edits:
        if code.count(a)!=1:
            raise ValueError(f'Check V17 dependencies: {name} / {a}')
        code=code.replace(a,b)
    Path(name).write_text(code,encoding='utf8')

patch('space.hpp', ('words[180]','words[480]'),
      ('+.48f*pulse(t,6.84,.11);','+.48f*pulse(t,6.84,.11)+.54f*pulse(t,10.21,.1)+.41f*pulse(t,12.46,.12)+.65f*pulse(t,14.84,.15)+.48f*pulse(t,16.77,.105)+.44f*pulse(t,18.86,.09);'))
patch('robot.hpp', ('words[clamp(frame,0,179)]','words[clamp(frame,0,479)]'),
      ('    if(icon)lean=wave', (s/'acting.inc').read_text().split('// EXPRESSIONS')[0]+'\n    if(icon)lean=wave'),
      ('    helmet(t);',(s/'acting.inc').read_text().split('// EXPRESSIONS')[1]+'\n    helmet(t);'))
patch('material.hpp',(' switch(o.mat){', (s/'paint.inc').read_text()+'\n switch(o.mat){'))
patch('call.hpp')
town=(v/'scene.cpp').read_text().split('int main(')[0]
town=town.replace('3.55f,5.34f,6.84f','3.55f,5.34f,6.84f,10.21f,12.46f,14.84f,16.77f,18.86f')
town=town.replace('at==.47f','at==.47f||at==10.21f||at==14.84f||at==18.86f')
Path('city.hpp').write_text(town)
for name in ('chase.hpp','film.cpp'):
    Path(name).write_bytes((s/name).read_bytes())
