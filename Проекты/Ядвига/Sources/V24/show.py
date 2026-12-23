"""Use one player for everything from the first envelope to the last flyby."""
from pathlib import Path
import sys
root,edit=map(Path,sys.argv[1:])
html=(root/'Editing/V23/Show_V23.html').read_text(encoding='utf-8')
def sub(a,b):
    global html
    if html.count(a)!=1:raise ValueError(a)
    html=html.replace(a,b)
sub('· V23 ·','· V24 ·')
sub('/　V23</small>','/　V24</small>')
sub('Exports/V21, Exports/V22 и Exports/V23','Exports/V21 и Exports/V24')
sub('''<video hidden preload="auto" playsinline src="../../Exports/V22/Kvant_V22_18s.mp4"></video>
<video hidden preload="auto" playsinline src="../../Exports/V23/Kvant_V23_5s.mp4"></video>''',
    '<video hidden preload="auto" playsinline src="../../Exports/V24/Kvant_V24_22s.mp4"></video>')
sub('После ответа все четыре сцены идут подряд. После второго попадания в щит показ остановится на игру.',
    'После ответа Квант говорит одну минуту. На «Удачи!» дождитесь двух попаданий в щит. Показ остановится сам.')
a=html.index("clips[4].addEventListener('ended',")
b=html.index("});",html.index("clips[5].addEventListener('ended',",a))+3
html=html[:a]+"""clips[4].addEventListener('ended',()=>{
  if(stage==='gate')stage='done';
});"""+html[b:]
assert 'clips[5]' not in html
(edit/'Show_V24.html').write_bytes(html.encode('utf-8'))
