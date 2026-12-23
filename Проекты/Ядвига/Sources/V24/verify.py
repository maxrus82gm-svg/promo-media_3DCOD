"""Verify the release before handing it to the editor. Run from build.sh."""
from pathlib import Path
import json, sys, subprocess, hashlib, base64, re
import numpy as np
from scipy.io import wavfile

root,out=map(Path,sys.argv[1:3])
edit=out/'Editing/V24'
movie=out/'Exports/V24/Kvant_V24_22s.mp4'
clean=edit/'Kvant_V24_Clean_22s.mp4'
old=root/'Exports/V21/Kvant_V21_18s.mp4'
def probe(p,*opts):
    return json.loads(subprocess.check_output(['ffprobe','-v','error',*opts,'-of','json',p]))
def frames(p):
    data=probe(p,'-select_streams','v:0','-show_packets','-show_data_hash','sha256',
                '-show_entries','packet=pts,dts,duration,data_hash')['packets']
    return [(r['pts'],r['dts'],r['duration'],r['data_hash']) for r in data]
def audio(p):
    return np.frombuffer(subprocess.check_output(['ffmpeg','-v','error','-xerror','-i',p,
                        '-vn','-ar','48000','-ac','2','-f','f32le','-']),'<f4').reshape(-1,2)
def read(p,n=1056000):
    sr,w=wavfile.read(p)
    assert (sr,w.shape,w.dtype)==(48000,(n,2),np.int16)
    return w.astype(np.int32)
for p in (movie,clean):
    st=probe(p,'-show_streams')['streams']
    v=st[0]
    assert (v['width'],v['height'],v['r_frame_rate'],v['color_space'],v['codec_name'])==(1920,1080,'24/1','bt709','h264')
    assert len(st)==1+(p==movie) and int(v['nb_frames'])==528
    assert all(float(a['duration'])==22 and float(a['start_time'])==0 for a in st)
    if p==movie:assert (st[1]['codec_name'],st[1]['sample_rate'],st[1]['channels'])==('aac','48000',2)
    subprocess.run(['ffmpeg','-nostdin','-v','error','-xerror','-i',p,'-f','null','-'],check=True)
full=frames(movie)
assert full==frames(clean)==frames("pass.mp4")
assert sorted(k[0] for k in full)==list(range(0,528*512,512))
voice,music,fx,bed=[read(edit/(k+'_Kvant_V24_22s.wav')) for k in ('A1','A2','A3','ME')]
master=read('Master.wav')
assert np.array_equal(music+fx,bed) and np.array_equal(voice+bed,master)
assert not voice[:6500].any() and not voice[970000:].any()
cues=[(.16,.20,2.44),(2.74,2.78,5.655),(5.92,5.96,8.03),(8.43,8.47,10.855),
      (10.975,11.01,13),(13.4,13.44,16.235),(16.68,16.72,17.295),(416/24+1.125,18.49,19.94)]
for i,(at,start,stop) in enumerate(cues):
    sr,source=wavfile.read(root/(f'Sources/V22/L{i}.wav' if i<7 else 'Sources/V23/L0.wav'))
    assert sr==48000 and np.array_equal(voice[round(at*sr):round(at*sr)+len(source),0],source)
    slot=slice(round(start*sr),round(stop*sr))
    diff=20*np.log10(np.std(voice[slot])/np.std(bed[slot]))
    print('Voice over bed',start,round(diff,1),'dB')
    assert diff>9
decoded=audio(movie)[:1056000]
assert abs(decoded).max()<.97 and np.corrcoef(decoded.ravel(),master.ravel())[0,1]>.94
assert len(audio(edit/'A1_Kvant_V24_22s.mp3'))==1056000
a=np.loadtxt('joints.tsv')
assert a.shape==(528,30) and np.isfinite(a).all() and (a[:,0]==np.arange(528)).all()
assert a[:,7].max()<.001 and a[:,5:7].max()<=408.01
assert a[:,16].max()==0
seven=np.flatnonzero(a[:,17]==7)
sign=np.flatnonzero(a[:,19]>.001)
field=np.flatnonzero(a[:,20]>.98)
route=np.flatnonzero(a[:,21]>.98)
assert len(seven)>=32 and np.diff(seven).min()==np.diff(seven).max()==1
assert np.min(a[seven,18])>175 and np.min(sign)>seven[-1]
assert len(field)>36 and field[0]>sign[0] and route[0]>field[-1]
assert a[400:426,27].min()>200000 and not a[438:,27].any()
assert a[419:426,9].max()>.58 and a[427,8]>.36 and a[430,23]>.98
assert a[434:438,2].max()-a[427,2]>150
assert max(a[444:480,11])>.65 and max(a[417:442,11])==max(a[481:,11])==0
assert min(a[481:485,9])<-.6 and a[494,8]<-1
assert np.max(abs(np.diff(a[:417,1:3],axis=0)))<22
assert np.max(abs(np.diff(a[416:480,1:3],axis=0)))<62
assert a[-1,1]<-500 and np.all(np.diff(a[488:503,1])<0)
assert a[416:496,24].min()>180000 and a[505:,24].max()==0
assert a[:427,25].max()==a[472:515,25].max()==0 and a[[427,515,527],25].min()>200000
assert a[431:456,26].max()>50000 and a[505:,26].max()==0
assert a[424,28]>5000 and a[511,28]>5000
assert min(a[519:525,29])>6400 and np.array_equal(a[519:,28],a[519:,29]) and not a[-1,28]
print('Head drop and last visible frame',a[434:438,2].max()-a[427,2],np.flatnonzero(a[:,24])[-1])
print('Envelope run, gate, field, route, joint error',seven[0],seven[-1],sign[0],field[0],route[0],a[:,7].max())
def thumbnail(path,seek):
    raw=subprocess.check_output(['ffmpeg','-v','error','-ss',seek,'-i',path,'-vf','scale=480:270','-pix_fmt','rgb24','-frames:v','1','-f','rawvideo','-'])
    return np.frombuffer(raw,np.uint8).reshape(270,480,3).astype(float)
err=np.abs(thumbnail(old,'17.958')-thumbnail(movie,'0'))
print('V21 cut: mean absolute difference', round(err.mean(),3))
assert err.mean()<6.5
page=(edit/'Show_V24.html').read_text(encoding='utf8')
clips=[(edit/item).resolve() for item in re.findall('src="([^"]+)"',page)]
assert len(clips)==5 and clips[-1]==movie.resolve() and all(p.is_file() for p in clips)
assert clips[2].read_bytes()==(root/'Exports/V20/Kvant_V20_20s.mp4').read_bytes()
assert clips[3].read_bytes()==(root/'Exports/V21/Kvant_V21_18s.mp4').read_bytes()
assert not any('/V22/' in str(p) or '/V23/' in str(p) for p in clips)
assert "if(stage==='gate')stage='done'" in page
assert page.split("atob('")[1].split("'")[0]==(root/'Editing/V23/Show_V23.html').read_text().split("atob('")[1].split("'")[0]
files=[movie,movie.with_name('Kvant_V24_10.jpg'),clean,edit/'Show_V24.html',
       edit/'A1_Kvant_V24_22s.mp3']+[edit/(k+'_Kvant_V24_22s.wav') for k in ('A1','A2','A3','ME')]
lines=[hashlib.sha256(p.read_bytes()).hexdigest()+'  '+p.relative_to(out).as_posix() for p in files]
(edit/'SHA256_V24.txt').write_bytes(('\n'.join(lines)+'\n').encode('ascii'))
print('528 frames, voice, music, effects, mix, AAC and show files verified.')
