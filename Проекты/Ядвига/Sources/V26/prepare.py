"""Assemble V26 using three existing rigs in separate build folders."""
from pathlib import Path
import sys,runpy,os
src=Path(sys.argv[1]).resolve()
v=src.parent
work=Path.cwd()
for f in ('intro','evil','end'):(work/f).mkdir(exist_ok=True)
def patch(path,a,b):
    text=path.read_text()
    if text.count(a)!=1:raise ValueError((path,a))
    path.write_text(text.replace(a,b))
# Remove the bright backing from both angles of V04 before posing.
inc='\n#include "contour.hpp"\n'
intro=work/'intro'/'intro.cpp'
intro.write_text((v/'V04/shot.cpp').read_text())
patch(intro,'#include "stage.hpp"',inc+'#include "stage.hpp"')
patch(intro,'open_red();buildPlates();','open_red();buildPlates();Contour::clean(photo,alpha0,false);Contour::clean(point,maskB,true);')
# Drive V04 mouth and echo from the new audio control stream.
patch(intro,'t=f/24.;perform(f);','t=f/24.;perform(f);sp=sounds[f];act.jaw=sp.open-.70;')
# Retime the meter and title events against the spoken words.
for a,b in [('1.31,3.57','1.15,3.57'),('2.16,3.57','1.89,3.57'),('4.34,5.625','4.54,5.625'),('7.38,10.125','7.28,10.125'),('7.85,10.125','7.73,10.125'),('8.92,10.125','8.76,10.125')]:
    patch(intro,a,b)
# The red counterpart of the V04 splice still uses the V16 drawing.
# Build V25 as before. The final voice, city, effects and action stay intact.
os.chdir(work/'end')
sys.argv[1]=str(v/'V25')
runpy.run_path(str(v/'V25/prepare.py'))
good=Path('good.cpp')
patch(good,'#include "rig.hpp"','#include "rig.hpp"'+inc)
patch(good,'setup();cutFront();rigInit();','setup();cutFront();Contour::clean(photo,alpha0,false);rigInit();')
os.chdir(work)

# Apply the same V17 transition to the newly articulated V16 frames.
v17=(v/'V17/scene.cpp').read_text()
prefix=v17.split("int main(")[0]
motion=v17.split('readat(y,pic,i);')[1].split('if(layers)save(g,interference);')[0]
(work/'evil/damage.cpp').write_text(prefix+"""
int main(){
 for(int f=0;f<624;f++){
   if(fread(pic.data(),1,bytes,stdin)!=bytes)return 1;
   if(f>=528){
     for(auto&p:pic)swap(p.r,p.b);
     int i=f-528;
     """+motion+"""
     over(pic,interference);
     for(auto&p:pic)swap(p.r,p.b);
   }
   if(fwrite(pic.data(),1,bytes,stdout)!=bytes)return 2;
 }
}
""")
