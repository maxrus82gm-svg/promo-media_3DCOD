"""Check the two playback files. With a staging directory, check timing and stems too."""
from pathlib import Path
import sys, subprocess as sp, json, hashlib
import numpy as np
from scipy.io import wavfile
root,out=map(lambda x:Path(x).resolve(),sys.argv[1:3])
names=['01_До_игры.mp4','02_После_игры.mp4']
assert sorted(p.name for p in out.iterdir())==names
def run(*args):
    return sp.check_output(list(args))
def info(p,*options):
    return json.loads(run("ffprobe","-v","error",*options,"-of","json",p))
def wav(p):
    sr,w=wavfile.read(p)
    assert sr==48000 and w.dtype==np.int16 and w.ndim==2
    return w.astype(np.int32)
def samples(p):
    return np.frombuffer(run('ffmpeg','-v','error','-xerror','-i',p,'-map','0:a','-f','f32le','-'),'<f4').reshape(-1,2)
def aac(p):
    return run('ffmpeg','-v','error','-xerror','-i',p,'-map','0:a','-c:a','copy','-f','hash','-')
def region(start,end):return slice(round(48000*start),round(48000*end))
for name,dur,master in zip(names,[114,40],['Sound.wav','end/Master.wav']):
    p=out/name
    v,a=info(p,'-show_streams')['streams']
    assert (v['codec_name'],v['pix_fmt'],v['color_space'],v['width'],v['height'])==('h264','yuv420p','bt709',1920,1080)
    assert (v['r_frame_rate'],v['avg_frame_rate'],int(v['nb_frames']))==('24/1','24/1',dur*24)
    assert (a['codec_name'],a['sample_rate'],a['channels'])==('aac','48000',2)
    assert all(float(s['start_time'])==0 and float(s['duration'])==dur for s in (v,a))
    for track,step in (('v',512),('a',1024)):
        pkt=info(p,'-select_streams',track+':0','-show_entries','packet=pts,dts,duration','-show_packets')['packets']
        pts=sorted(q['pts'] for q in pkt)
        assert pts[0]==(0 if track=='v' else -1024)
        assert np.all(np.diff(pts)==step) and np.all(np.diff([q['dts'] for q in pkt])==step)
    sp.run(['ffmpeg','-nostdin','-v','error','-xerror','-i',p,'-f','null','-'],check=True)
    decoded=samples(p)[:dur*48000]
    assert len(decoded)==dur*48000 and abs(decoded).max()<1
    if dur==114:
        # Only the live host is heard in the four-second blackout.
        black=run('ffmpeg','-v','error','-xerror','-ss','46','-i',p,'-an','-frames:v','96','-vf',
                  'signalstats,metadata=print:file=-','-f','null','-').decode().splitlines()
        # Test native studio-range components. No resize or range conversion.
        for component,value in [('Y',16),('U',128),('V',128)]:
            for measure in ('MIN','MAX'):
                assert black.count(f'lavfi.signalstats.{component}{measure}={value}')==96
        assert np.max(abs(decoded[region(46.03,49.97)]))<.0001
        assert decoded[region(50.02,53.9)].std()>.01 and decoded[region(54.65,56)].std()>.03
    else:
        prev=root/'Exports/V25/Final_V25_40s.mp4'
        if prev.exists():assert aac(p)==aac(prev)
    print(name,p.stat().st_size,hashlib.sha256(p.read_bytes()).hexdigest(),len(decoded),'stereo samples')
    if Path(master).exists():
        reference=wav(master)
        assert reference.shape==decoded.shape
        corr=np.corrcoef(reference.ravel(),decoded.ravel())[0,1]
        print('AAC correlation',round(corr,6))
        assert corr>.985
if not Path('end/joints.tsv').is_file():
    print('Playback checks passed.')
    sys.exit(0)
v=wav('Voice.wav')
m=wav('ME.wav')
assert np.array_equal(v+m,wav('Sound.wav'))
assert not v[region(46,54)].any() and not m[region(46,50)].any()
assert np.array_equal(m[region(50,54)],wav(root/'Editing/V18/A3_Call_V18_4s.wav'))
for ver,start,dur in ((20,54,20),(21,74,18),(24,92,22)):
    for stem,track in (('A1',v),('ME',m)):
        old=wav(root/f'Editing/V{ver}/{stem}_Kvant_V{ver}_{dur}s.wav')
        assert np.array_equal(track[region(start,start+dur)],old)
for part,offset,frames in [('intro',0,480),('evil',20,624)]:
    keys=np.loadtxt(part+'/controls.dat')
    assert keys.shape==(frames,6) and np.isfinite(keys).all()
    assert np.min(keys[:,0])<.04 and np.max(keys[:,0])>.8
    sound=v[region(offset,offset+frames/24),0].reshape(frames,2000)
    assert np.corrcoef(keys[:,5],np.clip(np.std(sound,axis=1),0,3600))[0,1]>.68
assert np.array_equal(wav('end/A1.wav')+wav('end/ME.wav'),wav('end/Master.wav'))
assert np.array_equal(wav('end/Kvant.wav')+wav('end/Yadviga.wav'),wav('end/A1.wav'))
k=wav('end/Kvant.wav')
a=np.loadtxt('end/joints.tsv')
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
mouth=np.loadtxt('end/mouth.txt')[:,0]
assert np.max(abs(a[430:712,6]-mouth[430:712]))<.001
assert np.max(abs(a[791:,6]-mouth[791:]))<.001
end=np.flatnonzero(abs(k[:,0])>70)[-1]/48000
lip_end=(np.flatnonzero(a[:,6]>.05)[-1]+1)/24
assert abs(end-lip_end)<.1 and a[int(np.ceil(end*24)):,6].max()<.05
print('Voice and mouth end (s)',round(end,3),round(lip_end,3))
assert np.all(a[-1,14]==1920*1080)
print('Stereo stems, saved call and dialogue, 960 poses and animation keys passed.')
