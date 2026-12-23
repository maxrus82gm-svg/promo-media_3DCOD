"""Verify the release before handing it to the editor. Run from build.sh."""
from pathlib import Path
import json, sys, subprocess, hashlib, base64, re
import numpy as np
from scipy.io import wavfile

root,out=map(Path,sys.argv[1:3])
edit=out/'Editing/V21'
movie=out/'Exports/V21/Kvant_V21_18s.mp4'
clean=edit/'Kvant_V21_Clean_18s.mp4'
old=root/'Exports/V20/Kvant_V20_20s.mp4'
def probe(p,*opts):
    return json.loads(subprocess.check_output(['ffprobe','-v','error',*opts,'-of','json',p]))
def frames(p):
    data=probe(p,'-select_streams','v:0','-show_packets','-show_data_hash','sha256',
                '-show_entries','packet=pts,dts,duration,data_hash')['packets']
    return [(r['pts'],r['dts'],r['duration'],r['data_hash']) for r in data]
def audio(p):
    return np.frombuffer(subprocess.check_output(['ffmpeg','-v','error','-xerror','-i',p,
                        '-vn','-ar','48000','-ac','2','-f','f32le','-']),'<f4').reshape(-1,2)
def read(p,n=864000):
    sr,w=wavfile.read(p)
    assert (sr,w.shape,w.dtype)==(48000,(n,2),np.int16)
    return w.astype(np.int32)
for p in (movie,clean):
    st=probe(p,'-show_streams')['streams']
    v=st[0]
    assert (v['width'],v['height'],v['r_frame_rate'],v['color_space'],v['codec_name'])==(1920,1080,'24/1','bt709','h264')
    assert len(st)==1+(p==movie) and int(v['nb_frames'])==432
    assert all(float(a['duration'])==18 and float(a['start_time'])==0 for a in st)
    if p==movie:assert (st[1]['codec_name'],st[1]['sample_rate'],st[1]['channels'])==('aac','48000',2)
    subprocess.run(['ffmpeg','-nostdin','-v','error','-xerror','-i',p,'-f','null','-'],check=True)
full=frames(movie)
assert full==frames(clean)==frames("pass.mp4")
assert sorted(k[0] for k in full)==list(range(0,432*512,512))
voice,music,fx,bed=[read(edit/(k+'_Kvant_V21_18s.wav')) for k in ('A1','A2','A3','ME')]
master=read('Master.wav')
assert np.array_equal(music+fx,bed) and np.array_equal(voice+bed,master)
assert not voice[:6500].any() and not voice[847200:].any()
for i,(at,start,stop) in enumerate([(.14,.18,3.45),(3.9,3.94,6.565),(7.12,7.12,9.415),(9.76,9.8,12.91),(13.53,13.53,17.49)]):
    sr,source=wavfile.read(root/f'Sources/V21/L{i}.wav')
    assert sr==48000 and np.array_equal(voice[round(at*sr):round(at*sr)+len(source),0],source)
    slot=slice(round(start*sr),round(stop*sr))
    diff=20*np.log10(np.std(voice[slot])/np.std(bed[slot]))
    print('Voice over bed',start,round(diff,1),'dB')
    assert diff>9
decoded=audio(movie)[:864000]
assert abs(decoded).max()<.97 and np.corrcoef(decoded.ravel(),master.ravel())[0,1]>.94
assert len(audio(edit/'A1_Kvant_V21_18s.mp3'))==864000
a=np.loadtxt('joints.tsv')
assert a.shape==(432,17) and np.isfinite(a).all() and (a[:,0]==np.arange(432)).all()
assert a[:,7].max()<.001 and a[:,4].min()>560 and a[:,5:7].max()<=408.01
assert a[:,16].max()==0, 'Object touched silhouette'
assert a[22:57,9].max()>.6 and a[271:310,10].min()<0 and a[398:409,9].max()<.18
assert np.max(abs(np.diff(a[:,1:3],axis=0)))<21
assert np.max(abs(np.diff(a[:,14:16],axis=0)))<52
print('Kinematics and masks:',a[:,7].max(),'joint error;',int(a[:,-1].sum()),'overlapping pixels')
def thumbnail(path,seek):
    raw=subprocess.check_output(['ffmpeg','-v','error','-ss',seek,'-i',path,'-vf','scale=480:270','-pix_fmt','rgb24','-frames:v','1','-f','rawvideo','-'])
    return np.frombuffer(raw,np.uint8).reshape(270,480,3).astype(float)
err=np.abs(thumbnail(old,'19.958')-thumbnail(movie,'0'))
print('V20 cut: mean absolute difference', round(err.mean(),3))
assert err.mean()<6.5
page=(edit/'Show_V21.html').read_text(encoding='utf8')
clips=[(edit/item).resolve() for item in re.findall('src="([^"]+)"',page)]
assert len(clips)==4 and clips[-1]==movie.resolve() and all(p.is_file() for p in clips)
assert clips[2].read_bytes()==old.read_bytes()
assert page.split("atob('")[1].split("'")[0]==(root/'Editing/V20/Show_V20.html').read_text().split("atob('")[1].split("'")[0]
files=[movie,movie.with_name('Kvant_V21_10.jpg'),clean,edit/'Show_V21.html',
       edit/'A1_Kvant_V21_18s.mp3']+[edit/(k+'_Kvant_V21_18s.wav') for k in ('A1','A2','A3','ME')]
lines=[hashlib.sha256(p.read_bytes()).hexdigest()+'  '+p.relative_to(out).as_posix() for p in files]
(edit/'SHA256_V21.txt').write_bytes(('\n'.join(lines)+'\n').encode('ascii'))
print('432 frames, voice, music, effects, mix, AAC and show files verified.')
