"""Verify the release before handing it to the editor. Run from build.sh."""
from pathlib import Path
import json, sys, subprocess, hashlib
import numpy as np
from scipy.io import wavfile

root,out=map(Path,sys.argv[1:3])
edit=out/'Editing/V25'
movie=out/'Exports/V25/Final_V25_40s.mp4'
clean=edit/'Final_V25_Clean_40s.mp4'
def probe(p,*opts):
    return json.loads(subprocess.check_output(['ffprobe','-v','error',*opts,'-of','json',p]))
def frames(p):
    data=probe(p,'-select_streams','v:0','-show_packets','-show_data_hash','sha256',
                '-show_entries','packet=pts,dts,duration,data_hash')['packets']
    return [(r['pts'],r['dts'],r['duration'],r['data_hash']) for r in data]
def audio(p):
    return np.frombuffer(subprocess.check_output(['ffmpeg','-v','error','-xerror','-i',p,
                        '-vn','-ar','48000','-ac','2','-f','f32le','-']),'<f4').reshape(-1,2)
def read(p,n=1920000):
    sr,w=wavfile.read(p)
    assert (sr,w.shape,w.dtype)==(48000,(n,2),np.int16)
    return w.astype(np.int32)
for p in (movie,clean):
    st=probe(p,'-show_streams')['streams']
    v=st[0]
    assert (v['width'],v['height'],v['r_frame_rate'],v['color_space'],v['codec_name'])==(1920,1080,'24/1','bt709','h264')
    assert len(st)==1+(p==movie) and int(v['nb_frames'])==960
    assert all(float(a['duration'])==40 and float(a['start_time'])==0 for a in st)
    if p==movie:assert (st[1]['codec_name'],st[1]['sample_rate'],st[1]['channels'])==('aac','48000',2)
    subprocess.run(['ffmpeg','-nostdin','-v','error','-xerror','-i',p,'-f','null','-'],check=True)
full=frames(movie)
assert full==frames(clean)==frames("pass.mp4")
assert sorted(k[0] for k in full)==list(range(0,960*512,512))
voice,music,fx,bed=[read(edit/(k+'_Final_V25_40s.wav')) for k in ('A1','A2','A3','ME')]
master=read('Master.wav')
assert np.array_equal(music+fx,bed) and np.array_equal(voice+bed,master)
k=read(edit/'Kvant_Final_V25_40s.wav')
y=read(edit/'Yadviga_Final_V25_40s.wav')
assert np.array_equal(voice,k+y)
assert not k[:17*48000].any() and not y[:4*48000].any()
assert not voice[int(39.49*48000):].any()
assert k[int(38.2*48000):].any() and y[int(38.2*48000):].any()
# Onsets after the leading safety margins.
levels=[]
for left,right in [(4.45,5.97),(14.9,16.03),(16.35,17.54),(17.85,20.13),(20.37,22.16),
                   (22.35,23.86),(23.97,26.56),(26.73,27.79),(27.95,31.15),(31.32,34.39),
                   (34.59,35.28),(35.57,37.84),(38.12,39.27)]:
    block=slice(round(48000*left),round(48000*right))
    levels.append(20*np.log10(voice[block].std()/bed[block].std()))
assert min(levels)>9
print('Dialogue over bed, dB',round(min(levels),1),round(max(levels),1))
a=np.loadtxt('joints.tsv')
assert a.shape==(960,15) and np.isfinite(a).all()
assert np.array_equal(a[:,0],np.arange(960))
assert a[:,3].max()<.001
assert a[96:191,10].min()>90000 and a[149,11]>27000
assert a[303,10]==0 and np.all(a[:,8]==1920*1080)
assert a[560,10]>230000 and a[560,13]>170000
assert a[710,12]>15000 and a[708,13]>160000 and a[710,10]==0
assert a[872,13]>290000 and a[930,10]>250000
assert a[709:754,4].max()>.62 and a[740:779,4].min()<-.64
assert a[437:480,6].max()>.6 and a[901:923,6].max()>.4
# Frame 941 still carries the final consonant. Derive the last viseme
# from the analysis of the actual take instead of rounding the utterance early.
mouth=np.loadtxt('mouth.txt')[:,0]
assert np.max(abs(a[430:712,6]-mouth[430:712]))<.001
assert np.max(abs(a[791:,6]-mouth[791:]))<.001
end=np.flatnonzero(abs(k[:,0])>70)[-1]/48000
lip_end=(np.flatnonzero(a[:,6]>.05)[-1]+1)/24
assert abs(end-lip_end)<.1 and a[int(np.ceil(end*24)):,6].max()<.05
print('Voice and mouth end (s)',round(end,3),round(lip_end,3))
assert np.all(a[-1,14]==1920*1080)
z=audio(movie)[:1920000].ravel()
ref=master.ravel()/32768
r=np.corrcoef(z,ref)[0,1]
print('AAC correlation',r,'maximum joint length error',a[:,3].max())
assert r>.985
files=[movie,movie.with_name('Final_V25_10.jpg'),clean,edit/'A1_Final_V25_40s.mp3']
files+=[edit/(name+'_Final_V25_40s.wav') for name in ('A1','A2','A3','ME','Kvant','Yadviga')]
lines=[hashlib.sha256(p.read_bytes()).hexdigest()+'  '+p.relative_to(out).as_posix() for p in files]
(edit/'SHA256_V25.txt').write_bytes(('\n'.join(lines)+'\n').encode('ascii'))
print('960 frames. Dialogue, music, effects, both voices, clean and reference verified.')
