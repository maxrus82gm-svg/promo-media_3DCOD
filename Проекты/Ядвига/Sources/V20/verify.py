"""Verify the release before handing it to the editor. Run from build.sh."""
from pathlib import Path
import json, sys, subprocess, hashlib, base64, re
import numpy as np
from scipy.io import wavfile

root,out=map(Path,sys.argv[1:3])
edit=out/'Editing/V20'
movie=out/'Exports/V20/Kvant_V20_20s.mp4'
clean=edit/'Kvant_V20_Clean_20s.mp4'
old=root/'Editing/V19'
def probe(p,*opts):
    return json.loads(subprocess.check_output(['ffprobe','-v','error',*opts,'-of','json',p]))
def frames(p):
    data=probe(p,'-select_streams','v:0','-show_packets','-show_data_hash','sha256',
                '-show_entries','packet=pts,dts,duration,data_hash')['packets']
    return [(r['pts'],r['dts'],r['duration'],r['data_hash']) for r in data]
def audio(p):
    return np.frombuffer(subprocess.check_output(['ffmpeg','-v','error','-xerror','-i',p,
                        '-vn','-ar','48000','-ac','2','-f','f32le','-']),'<f4').reshape(-1,2)
def read(p,n=960000):
    sr,w=wavfile.read(p)
    assert (sr,w.shape,w.dtype)==(48000,(n,2),np.int16)
    return w.astype(np.int32)
for p in (movie,clean):
    st=probe(p,'-show_streams')['streams']
    v=st[0]
    assert (v['width'],v['height'],v['r_frame_rate'],v['color_space'],v['codec_name'])==(1920,1080,'24/1','bt709','h264')
    assert len(st)==1+(p==movie) and int(v['nb_frames'])==480
    assert all(float(a['duration'])==20 and float(a['start_time'])==0 for a in st)
    if p==movie:assert (st[1]['codec_name'],st[1]['sample_rate'],st[1]['channels'])==('aac','48000',2)
    subprocess.run(['ffmpeg','-nostdin','-v','error','-xerror','-i',p,'-f','null','-'],check=True)
full=frames(movie)
assert full==frames(clean) and full[:180]==frames(old/'Kvant_V19_Intro_7s5.mp4')
assert sorted(k[0] for k in full)==list(range(0,480*512,512))
assert [k[-1] for k in full[180:]]==[k[-1] for k in frames("next.mp4")]
voice,music,fx,bed=[read(edit/(k+'_Kvant_V20_20s.wav')) for k in ('A1','A2','A3','ME')]
master=read('Master.wav')
assert np.array_equal(music+fx,bed) and np.array_equal(voice+bed,master)
assert np.array_equal(voice[:360000],read(old/'A1_Voice_V19_7s5.wav',360000))
assert voice[360000:384000].any() and not voice[384000:432000].any()
assert not voice[950400:].any()
assert np.std(read('Drop.wav')[360000:432000])>65
assert np.std(read('Flight.wav')[652000:711000])>290
for start,stop in [(.65,1.94),(2.18,3.29),(3.5,5.54),(5.81,7.24),(9.18,12.815),(13.29,16.785),(17.22,19.47)]:
    slot=slice(round(start*48000),round(stop*48000))
    diff=20*np.log10(np.std(voice[slot])/np.std(bed[slot]))
    print('Voice over bed',start,round(diff,1),'dB')
    assert diff>9
decoded=audio(movie)[:960000]
assert abs(decoded).max()<.97 and np.corrcoef(decoded.ravel(),master.ravel())[0,1]>.94
assert len(audio(edit/'A1_Kvant_V20_20s.mp3'))==960000
a=np.loadtxt('joints.tsv')
assert a.shape==(300,13) and np.isfinite(a).all() and (a[:,0]==np.arange(180,480)).all()
assert a[:,7].max()<.001 and a[:,4].min()>35 and a[:,5:7].max()<=408.01
assert (a[11:23,-1]==1).all() and not a[36:,-1].any()
assert a[65:105,9].min()<-.5 and a[118:136,9].max()>.58
assert a[113:127,10].max()>.65 and np.max(abs(np.diff(a[:,1:3],axis=0)))<25
print('Kinematics',a[:,7].max(),'maximum joint error. Reconnection after 36 frames.')
page=(edit/'Show_V20.html').read_text(encoding='utf8')
assert page.split('<script>')[1]==(old/'Show_V19.html').read_text(encoding='utf8').split('<script>')[1]
clips=[(edit/item).resolve() for item in re.findall('src="([^"]+)"',page)]
assert len(clips)==3 and clips[-1]==movie.resolve() and all(p.is_file() for p in clips)
pcm=base64.b64decode(page.split("atob('")[1].split("'")[0])
assert np.array_equal(np.frombuffer(pcm,dtype='<i2'),read(root/'Editing/V18/A3_Call_V18_4s.wav',192000)[:,0])
files=[movie,movie.with_name('Kvant_V20_10.jpg'),clean,edit/'Show_V20.html',
       edit/'A1_Kvant_V20_20s.mp3']+[edit/(k+'_Kvant_V20_20s.wav') for k in ('A1','A2','A3','ME')]
lines=[hashlib.sha256(p.read_bytes()).hexdigest()+'  '+p.relative_to(out).as_posix() for p in files]
(edit/'SHA256_V20.txt').write_bytes(('\n'.join(lines)+'\n').encode('ascii'))
print('V19 intro, looping call, timing, A1, A2, A3, M&E, AAC and all 480 frames verified.')
