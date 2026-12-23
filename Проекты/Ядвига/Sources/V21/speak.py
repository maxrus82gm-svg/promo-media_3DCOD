"""Optional same-speaker dialogue generation. build.sh uses the included render."""
from pathlib import Path
import sys, hashlib
import numpy as np
from scipy.io import wavfile
import torch

sys.path.insert(0,str(Path(__file__).absolute().parent.parent/'V19'))
from voice import MODEL_SHA256, SPEAKER, SR, prepare
TEXT = [
    'В н+есколько в+аших ноутб+уков я отпр+авил антив+ирус,',
    'но +он не сраб+отает без определённых пар+олей.',
    'Чт+обы Ядв+ига не смогл+а в+ам помеш+ать,',
    'я всё зашифров+ал и отпр+авил в в+аши аудит+ории.',
    'Сег+одня в+ам н+ужно сплот+иться по ком+андам и пом+очь всем+у м+иру!'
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
