"""Verify the release before handing it to the editor. Run from build.sh."""
from pathlib import Path
import json, sys, subprocess, hashlib, base64, re
import numpy as np
from scipy.io import wavfile

root,out=map(Path,sys.argv[1:3])
edit=out/'Editing/V23'
movie=out/'Exports/V23/Kvant_V23_5s.mp4'
clean=edit/'Kvant_V23_Clean_5s.mp4'
old=root/'Exports/V22/Kvant_V22_18s.mp4'
def probe(p,*opts):
    return json.loads(subprocess.check_output(['ffprobe','-v','error',*opts,'-of','json',p]))
def frames(p):
    data=probe(p,'-select_streams','v:0','-show_packets','-show_data_hash','sha256',
                '-show_entries','packet=pts,dts,duration,data_hash')['packets']
    return [(r['pts'],r['dts'],r['duration'],r['data_hash']) for r in data]
def audio(p):
    return np.frombuffer(subprocess.check_output(['ffmpeg','-v','error','-xerror','-i',p,
                        '-vn','-ar','48000','-ac','2','-f','f32le','-']),'<f4').reshape(-1,2)
def read(p,n=240000):
    sr,w=wavfile.read(p)
    assert (sr,w.shape,w.dtype)==(48000,(n,2),np.int16)
    return w.astype(np.int32)
for p in (movie,clean):
    st=probe(p,'-show_streams')['streams']
    v=st[0]
    assert (v['width'],v['height'],v['r_frame_rate'],v['color_space'],v['codec_name'])==(1920,1080,'24/1','bt709','h264')
    assert len(st)==1+(p==movie) and int(v['nb_frames'])==120
    assert all(float(a['duration'])==5 and float(a['start_time'])==0 for a in st)
    if p==movie:assert (st[1]['codec_name'],st[1]['sample_rate'],st[1]['channels'])==('aac','48000',2)
    subprocess.run(['ffmpeg','-nostdin','-v','error','-xerror','-i',p,'-f','null','-'],check=True)
full=frames(movie)
assert full==frames(clean)==frames("pass.mp4")
assert sorted(k[0] for k in full)==list(range(0,120*512,512))
voice,music,fx,bed=[read(edit/(k+'_Kvant_V23_5s.wav')) for k in ('A1','A2','A3','ME')]
master=read('Master.wav')
assert np.array_equal(music+fx,bed) and np.array_equal(voice+bed,master)
assert not voice[:54000].any() and not voice[132000:].any()
for i,(at,start,stop) in enumerate([(1.125,1.16,2.605)]):
    sr,source=wavfile.read(root/f'Sources/V23/L{i}.wav')
    assert sr==48000 and np.array_equal(voice[round(at*sr):round(at*sr)+len(source),0],source)
    slot=slice(round(start*sr),round(stop*sr))
    diff=20*np.log10(np.std(voice[slot])/np.std(bed[slot]))
    print('Voice over bed',start,round(diff,1),'dB')
    assert diff>9
decoded=audio(movie)[:240000]
assert abs(decoded).max()<.97 and np.corrcoef(decoded.ravel(),master.ravel())[0,1]>.94
assert len(audio(edit/'A1_Kvant_V23_5s.mp3'))==240000
a=np.loadtxt('joints.tsv')
assert a.shape==(120,19) and np.isfinite(a).all() and (a[:,0]==np.arange(120)).all()
assert a[:,7].max()<.001 and a[:,5:7].max()<=408.01
assert a[:10,9].max()>.65 and a[11,8]>.4 and a[14,12]>.98
assert a[18:22,2].max()-a[11,2]>150
assert max(a[28:64,11])>.65 and max(a[:26,11])==max(a[65:,11])==0
assert min(a[65:69,9])<-.6 and a[78,8]<-1
assert np.max(abs(np.diff(a[:64,1:3],axis=0)))<62
assert a[-1,1]<-500 and np.all(np.diff(a[72:87,1])<0)
assert a[:80,13].min()>180000 and a[89:,13].max()==0
assert a[:11,14].max()==a[56:99,14].max()==0 and a[[11,99,119],14].min()>200000
assert a[15:40,15].max()>50000 and a[89:,15].max()==0
assert a[:10,16].min()>350000 and a[21:,16].max()==0 and not a[:,17].any()
assert a[8,18]>5000 and a[95,18]>5000
print('Head drop, last visible frame, joint error:', a[18:22,2].max()-a[11,2], np.flatnonzero(a[:,13])[-1], a[:,7].max())
def thumbnail(path,seek):
    raw=subprocess.check_output(['ffmpeg','-v','error','-ss',seek,'-i',path,'-vf','scale=480:270','-pix_fmt','rgb24','-frames:v','1','-f','rawvideo','-'])
    return np.frombuffer(raw,np.uint8).reshape(270,480,3).astype(float)
err=np.abs(thumbnail(old,'17.958')-thumbnail(movie,'0'))
print('V22 cut: mean absolute difference', round(err.mean(),3))
assert err.mean()<6.5
page=(edit/'Show_V23.html').read_text(encoding='utf8')
clips=[(edit/item).resolve() for item in re.findall('src="([^"]+)"',page)]
assert len(clips)==6 and clips[-1]==movie.resolve() and all(p.is_file() for p in clips)
assert clips[2].read_bytes()==(root/'Exports/V20/Kvant_V20_20s.mp4').read_bytes()
assert clips[3].read_bytes()==(root/'Exports/V21/Kvant_V21_18s.mp4').read_bytes()
assert clips[4].read_bytes()==old.read_bytes()
assert "if(stage==='shield')stage='done'" in page
assert page.split("atob('")[1].split("'")[0]==(root/'Editing/V22/Show_V22.html').read_text().split("atob('")[1].split("'")[0]
files=[movie,movie.with_name('Kvant_V23_10.jpg'),clean,edit/'Show_V23.html',
       edit/'A1_Kvant_V23_5s.mp3']+[edit/(k+'_Kvant_V23_5s.wav') for k in ('A1','A2','A3','ME')]
lines=[hashlib.sha256(p.read_bytes()).hexdigest()+'  '+p.relative_to(out).as_posix() for p in files]
(edit/'SHA256_V23.txt').write_bytes(('\n'.join(lines)+'\n').encode('ascii'))
print('120 frames, voice, music, effects, mix, AAC and show files verified.')
