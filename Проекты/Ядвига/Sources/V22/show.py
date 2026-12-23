"""Preserve the existing call. Play the instructions and hold on the completed route."""
from pathlib import Path
import sys
root,edit=map(Path,sys.argv[1:])
html=(root/'Editing/V21/Show_V21.html').read_text(encoding='utf-8')
def sub(a,b):
    global html
    if html.count(a)!=1: raise RuntimeError(a)
    html=html.replace(a,b)
sub('· V21 ·','· V22 ·')
sub('/　V21</small>', '/　V22</small>')
sub('Editing/V18, Exports/V20 и Exports/V21','Editing/V18, Exports/V20, Exports/V21 и Exports/V22')
sub('<main><section>', '''<video hidden preload="auto" playsinline src="../../Exports/V22/Kvant_V22_18s.mp4"></video>
<main><section>''')
sub('После ответа обе сцены Кванта идут подряд до слов «помочь всему миру».',
    'После ответа все три сцены идут подряд. После «Удачи!» маршрут останется на экране.')
sub("clips[3].addEventListener('ended',()=>{if(stage==='mission')stage='done'});",
"""clips[3].addEventListener('ended', async ()=>{
  if(stage!=='mission')return;
  const token=generation;
  stage='switchingToGate';
  const next=clips[4];
  next.muted=false;
  try{
    await next.play();
    if(token!==generation)return;
    show(next);stage='gate';
  }catch(e){if(token===generation)reset(true)}
});
clips[4].addEventListener('ended',()=>{
  // A deliberate stop. The final frame stays up during the game.
  if(stage==='gate')stage='done';
});""")
(edit/'Show_V22.html').write_bytes(html.encode('utf-8'))
