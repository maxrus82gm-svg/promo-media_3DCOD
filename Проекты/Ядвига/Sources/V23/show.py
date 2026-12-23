"""Preserve the existing call. Play the instructions and stop on the second impact."""
from pathlib import Path
import sys
root,edit=map(Path,sys.argv[1:])
html=(root/'Editing/V22/Show_V22.html').read_text(encoding='utf-8')
def sub(a,b):
    global html
    if html.count(a)!=1: raise RuntimeError(a)
    html=html.replace(a,b)
sub('· V22 ·','· V23 ·')
sub('/　V22</small>', '/　V23</small>')
sub('Exports/V21 и Exports/V22','Exports/V21, Exports/V22 и Exports/V23')
sub('<main><section>', '''<video hidden preload="auto" playsinline src="../../Exports/V23/Kvant_V23_5s.mp4"></video>
<main><section>''')
sub('После ответа все три сцены идут подряд. После «Удачи!» маршрут останется на экране.',
    'После ответа все четыре сцены идут подряд. После второго попадания в щит показ остановится на игру.')
sub("""clips[4].addEventListener('ended',()=>{
  // A deliberate stop. The final frame stays up during the game.
  if(stage==='gate')stage='done';
});""",
"""clips[4].addEventListener('ended',async ()=>{
  if(stage!=='gate')return;
  const token=generation;
  stage='switchingToShield';
  const next=clips[5];
  next.muted=false;
  try{
    await next.play();
    if(token!==generation)return;
    show(next);stage='shield';
  }catch(e){if(token===generation)reset(true)}
});
clips[5].addEventListener('ended',()=>{
  if(stage==='shield')stage='done';
});""")
(edit/'Show_V23.html').write_bytes(html.encode('utf-8'))
