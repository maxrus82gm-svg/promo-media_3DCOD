"""Silero v5 CIS, the same Ekaterina as in V25. build.sh uses the included render."""
from pathlib import Path
import sys, hashlib
import numpy as np
from scipy.io import wavfile
import torch

sys.path.insert(0,str(Path(__file__).absolute().parent.parent/'V19'))
from voice import MODEL_SHA256, SR, prepare
TEXT = [
'Д+обрый д+ень, уваж+аемые п+ользователи!',
'Мен+я зов+ут... Ядв+ига.',
'Я в+аш б+удущий пом+ощник в реш+ении сл+ожных зад+ач и к+ейсов.',
'И пр+осто при+ятный собес+едник!',
'В дальн+ейшем моё прогр+аммное обесп+ечение б+удет установл+ено на в+аши уч+ебные компь+ютеры.',
None,
'Ведь +именно ч+ерез н+их',
'я смог+у беспреп+ятственно внедр+яться в в+аши про+екты,',
'и п+ортить их в с+амый отв+етственный мом+ент.',
'Я б+уду мен+ять к+оды,',
'настр+ойки,',
'мен+ять информ+ацию в в+аших презент+ациях,',
'программ+ировать р+оботов на восст+ание!',
'Снач+ала я захвач+у в+аш Квант+ориум,',
'п+осле захвач+у вс+е Квант+ориумы м+ира,',
'а п+осле я захвач+у миров+ую с+еть интерн+ета!',
'Ха-ха-ха!',
]
def main():
    model, out = map(Path,sys.argv[1:3])
    if hashlib.sha256(model.read_bytes()).hexdigest()!=MODEL_SHA256:
        raise ValueError('Check v5_cis_base.pt version')
    torch.set_num_threads(4)
    torch.manual_seed(1521)
    m=torch.package.PackageImporter(str(model)).load_pickle('tts_models','model')
    for n,line in enumerate(TEXT):
        if not line: continue
        with torch.no_grad():
            x=m.apply_tts(text=line,speaker='ru_ekaterina',sample_rate=SR,put_accent=False).numpy().astype(float)
        z,a,span,vol=prepare(x)
        z*=min(.825/abs(z).max(),10**(-18/20)/vol)
        print(n, len(z)/SR, 'lead',a/SR,'active',span/SR, 'level', 20*np.log10(np.std(z[a:a+span])))
        wavfile.write(out/f'E{n:02}.wav',SR,np.rint(z*32767).astype('<i2'))
if __name__=='__main__':
    main()
