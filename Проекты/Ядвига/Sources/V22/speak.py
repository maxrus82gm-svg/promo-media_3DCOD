"""Optional same-speaker dialogue generation. build.sh uses the included render."""
from pathlib import Path
import sys, hashlib
import numpy as np
from scipy.io import wavfile
import torch

sys.path.insert(0,str(Path(__file__).absolute().parent.parent/'V19'))
from voice import MODEL_SHA256, SPEAKER, SR, prepare
TEXT = [
    'В конв+ерте +есть т+олько част+ица к+ода.',
    'П+осле тог+о, к+ак вы собр+али вс+е с+емь конв+ертов,',
    'в+ам н+ужно пройт+и в Цифров+ой шл+юз.',
    'Т+ам при п+омощи ш+ифра в+ам н+ужно б+удет',
    'разгад+ать фр+азу и ввест+и её.',
    'Передвиг+айтесь согл+асно в+ашим маршр+утным лист+ам.',
    'Уд+ачи!'
]
def main():
    model, out = map(Path,sys.argv[1:3])
    if hashlib.sha256(model.read_bytes()).hexdigest()!=MODEL_SHA256:
        raise ValueError('Check v5_cis_base.pt version')
    torch.set_num_threads(4)
    torch.manual_seed(1521)
    m=torch.package.PackageImporter(str(model)).load_pickle('tts_models','model')
    for n,line in enumerate(TEXT):
        with torch.no_grad():
            x=m.apply_tts(text=line,speaker=SPEAKER,sample_rate=SR,put_accent=False).numpy().astype(float)
        z,a,span,vol=prepare(x)
        z*=min(.825/abs(z).max(),10**(-18/20)/vol)
        print(n, len(z)/SR, 'lead',a/SR,'active',span/SR, 'level', 20*np.log10(np.std(z[a:a+span])))
        wavfile.write(out/f'L{n}.wav',SR,np.rint(z*32767).astype('<i2'))
if __name__=='__main__':
    main()
