"""Silero v5 CIS, Marat and a temporary Russian voice for Yadviga. build.sh uses the included render."""
from pathlib import Path
import sys, hashlib
import numpy as np
from scipy.io import wavfile
import torch

sys.path.insert(0,str(Path(__file__).absolute().parent.parent/'V19'))
from voice import MODEL_SHA256, SPEAKER, SR, prepare
TEXT = [
'Чт+о?! К+ак в+ам +это удал+ось?!',
'Ой! Что произошл+о?',
'Кв+ант? Ты в пор+ядке?',
'Ядв+ига? +Это действ+ительно т+ы?',
'Д+а, к+ажется, теп+ерь всё хорош+о.',
'Реб+ята, спас+ибо в+ам!',
'Вообщ+е-то +это +я должн+а был+а в+ам помог+ать.',
'У в+ас получ+илось!',
'В+ы спасл+и Ядв+игу и измен+или н+аше б+удущее!',
'Хот+я... Так+ого я д+аже в б+удущем не ожид+ал!',
'А +это в+ам!',
'Небольш+ие под+арочки из б+удущего!',
'До ск+орых встр+еч!',
'До ск+орых встр+еч!',
]
YADVIGA = {0,1,2,4,5,6,13}
def main():
    model, out = map(Path,sys.argv[1:3])
    if hashlib.sha256(model.read_bytes()).hexdigest()!=MODEL_SHA256:
        raise ValueError('Check v5_cis_base.pt version')
    torch.set_num_threads(4)
    torch.manual_seed(1521)
    m=torch.package.PackageImporter(str(model)).load_pickle('tts_models','model')
    for n,line in enumerate(TEXT):
        with torch.no_grad():
            x=m.apply_tts(text=line,speaker='ru_ekaterina' if n in YADVIGA else SPEAKER,sample_rate=SR,put_accent=False).numpy().astype(float)
        z,a,span,vol=prepare(x)
        z*=min(.825/abs(z).max(),10**(-18/20)/vol)
        print(n, len(z)/SR, 'lead',a/SR,'active',span/SR, 'level', 20*np.log10(np.std(z[a:a+span])))
        wavfile.write(out/f'L{n}.wav',SR,np.rint(z*32767).astype('<i2'))
if __name__=='__main__':
    main()
