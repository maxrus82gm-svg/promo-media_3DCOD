"""Reuse V20's call, without creating a second copy of either scene."""
from pathlib import Path
import sys
root,edit=map(Path,sys.argv[1:])
html=(root/'Editing/V20/Show_V20.html').read_text(encoding='utf-8')
def sub(a,b):
    global html
    if html.count(a)!=1: raise RuntimeError(a)
    html=html.replace(a,b)
sub('· V20 ·','· V21 ·')
sub('/　V20</small>', '/　V21</small>')
sub('Editing/V18 и Exports/V20','Editing/V18, Exports/V20 и Exports/V21')
sub('<main><section>', '''<video hidden preload="auto" playsinline src="../../Exports/V21/Kvant_V21_18s.mp4"></video>
<main><section>''')
sub('R возвращает сюда.','После ответа обе сцены Кванта идут подряд до слов «помочь всему миру». R возвращает сюда.')
sub("clips[2].addEventListener('ended',()=>{if(stage==='answer')stage='done'});",
"""clips[2].addEventListener('ended', async ()=>{
  if(stage!=='answer')return;
  const token=generation;
  stage='switching';
  const next=clips[3];
  next.muted=false;
  try{
    // Keep Kvant's last frame visible until the next clip actually plays.
    await next.play();
    if(token!==generation)return;
    show(next);stage='mission';
  }catch(e){if(token===generation)reset(true)}
});
clips[3].addEventListener('ended',()=>{if(stage==='mission')stage='done'});""")
(edit/'Show_V21.html').write_bytes(html.encode('utf-8'))
