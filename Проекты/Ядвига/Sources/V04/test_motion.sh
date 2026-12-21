#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
python3 - "${1:-Resolve_V04}" <<'PY'
import json, subprocess, sys
from pathlib import Path
from scipy.io import wavfile
import numpy as np
folder=Path(sys.argv[1])
parts=sorted(folder.glob("V3_V04_Yadviga_*.mov"))
master=Path("Yadviga_V04_Irina_20s.mp4")
if parts:
    assert len(parts)==4
    master=Path("../../Exports/V04")/master
def clips(i):
    if i==3 and parts: return parts
    path,=folder.glob(f"V{i}_V04_*")
    return [path]
def probe(p,detail):
    cmd=['ffprobe','-v','error','-select_streams','v:0','-of','json']
    if detail=='packets':
        cmd+=['-show_packets','-show_data_hash','sha256','-show_entries','packet=data_hash']
    else:
        cmd+=['-show_entries','stream=width,height,pix_fmt,r_frame_rate,nb_frames,start_time,duration']
    return json.loads(subprocess.check_output(cmd+[str(p)]))[detail]
for n in range(5):
    files=clips(n) if n else [master]
    lengths=[135,108,135,102] if len(files)>1 else [480]
    for p,count in zip(files,lengths):
        v,=probe(p,'streams')
        assert (v['width'],v['height'],v['r_frame_rate'],int(v['nb_frames']))==(1920,1080,'24/1',count)
        assert float(v['start_time'])==0 and float(v['duration'])==count/24
        if n>=2:
            assert v['pix_fmt'].startswith('yuva'),v
        print(p.name,v['pix_fmt'],v['nb_frames'])
def hashes(i):
    return [q['data_hash'] for p in clips(i) for q in probe(p,'packets')]
rings=hashes(2)
assert len(set(rings[:135]+rings[243:]))==1
assert len(set(rings[135:243]))==1 and rings[135]!=rings[134]
actor=hashes(3)
assert len(actor)==480 and len(set(actor[135:243]))==108
full=Path("Resolve_V04/V3_V04_Yadviga.mov")
if parts and full.is_file():
    assert actor==[q['data_hash'] for q in probe(full,'packets')]
    print('All four segments match the 480 original ProRes frames.')
# Verify actual decoded alpha on both sides of each cut.
for f in (134,135,242,243):
    plane=subprocess.check_output(['ffmpeg','-v','error','-ss',f'{f/24:.8f}','-i',str(clips(2)[0]),
        '-vf','alphaextract,format=gray','-frames:v','1','-pix_fmt','gray','-f','rawvideo','-'])
    assert len(plane)==1920*1080
    assert (np.frombuffer(plane,dtype=np.uint8).max()>20)==(135<=f<243)
print('108 identical ring frames, moving foreground, correct in/out.')
def audio(path):
    sr,x=wavfile.read(path)
    assert sr==48000 and x.shape==(960000,2)
    return x.astype(np.int32)
stems=[audio(next(folder.glob(f'A{i}_V04_*.wav'))) for i in (1,2,3)]
assert np.array_equal(sum(stems),audio('mix.wav'))
print('Three stereo stems reproduce the original mix sample for sample.')
for name in ['mix.wav','controls.dat','face.hpp','rig.hpp']:
    old=Path('../V03')/name
    if old.is_file():
        assert Path(name).read_bytes()==old.read_bytes(),name
def soundtrack(p):
    return subprocess.check_output(['ffmpeg','-v','error','-i',str(p),'-map','0:a:0','-c:a','copy','-f','hash','-'])
previous=Path('../../Exports/V03/Yadviga_V03_Irina_20s.mp4')
if previous.is_file():
    assert soundtrack(master)==soundtrack(previous)
    print('V03 Irina and V04 have the same encoded audio stream.')
print('V04 checks passed.')
PY
