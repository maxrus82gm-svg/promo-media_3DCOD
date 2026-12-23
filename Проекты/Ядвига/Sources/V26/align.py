import sherpa_onnx as so
from pathlib import Path
import sys,subprocess,numpy as np
d=next(Path(sys.argv[1]).glob('sherpa-onnx-nemo-ctc-giga-am-v3-*'))
r=so.OfflineRecognizer.from_nemo_ctc(model=str(d/'model.int8.onnx'), tokens=str(d/'tokens.txt'),num_threads=3)
for p in sys.argv[2:]:
    a=np.frombuffer(subprocess.check_output(['ffmpeg','-v','error','-i',p,'-ac','1','-ar','16000','-f','f32le','-']),dtype='<f4')
    s=r.create_stream()
    s.accept_waveform(16000,a)
    r.decode_stream(s)
    print(Path(p).stem,s.result.text,file=sys.stderr,flush=True)
    print(Path(p).stem,' '.join('%d-%s'%(int(round(u*1000)),t if t!=' ' else '_') for u,t in zip(s.result.timestamps,s.result.tokens)),flush=True)
