"""Check the muxed stream, call boundaries, isolated stems and the spoken pitch."""
from pathlib import Path
import numpy as np
from scipy.io import wavfile
import json,sys,subprocess
from register import track

def packets(p,s='v'):
    return subprocess.check_output(['ffprobe','-v','error','-select_streams',s,'-show_packets','-show_data_hash','sha256','-show_entries','packet=data_hash','-of','csv=p=0',p]).splitlines()
def video(p,n,has_audio=True):
    streams=json.loads(subprocess.check_output(['ffprobe','-v','error','-show_streams','-of','json',p]))['streams']
    v=streams[0]
    assert (v['width'],v['height'],v['r_frame_rate'],v['color_space'])==(1920,1080,'24/1','bt709')
    assert int(v['nb_frames'])==n and float(v['duration'])==n/24 and float(v['start_time'])==0
    assert len(streams)==1+has_audio
    if has_audio:
        a=streams[1]
        assert (int(a["sample_rate"]),a["channels"],float(a["duration"]))==(48000,2,n/24)
    return packets(p)
def audio(p):
    return np.frombuffer(subprocess.check_output(['ffmpeg','-v','error','-i',p,'-vn','-ac','2','-ar','48000','-f','f32le','-']),'<f4').reshape(-1,2)
def wav(p):
    rate,w=wavfile.read(p)
    assert rate==48000
    return w.astype('int32')

movie='Kvant_V18_19s5.mp4'
ref=sys.argv[1]
old=video(ref,468)
assert video(movie,468)==old
assert video('Yadviga_V18_Break_4s.mp4',96)==old[:96]
assert video('Kvant_V18_Call_4s.mp4',96)==old[192:288]
assert video('Kvant_V18_Intro_7s5.mp4',180)==old[288:]
assert video('Kvant_V18_Clean_7s5.mp4',180,False)==old[288:]
assert packets(ref,'a')[:373]==packets(movie,'a')[:373]
print('Unchanged picture 468/468, unchanged opening audio packets 373/373')
ring=wav('A3_Call_V18_4s.wav')
voice=wav('A1_Voice_V18_7s5.wav')
fx=wav('A3_FX_V18_7s5.wav')
score=wav('A2_Score_V18_7s5.wav')
me=wav('ME_Kvant_V18_7s5.wav')
mix=wav('Master.wav')
assert np.max(np.abs(me-fx-score))<=1 and np.max(np.abs(mix[576000:]-me-voice))<=1
assert not np.any(mix[192000:384000])
assert np.array_equal(ring,mix[384000:576000])
assert np.abs(ring[-1]-ring[0]).max()<=100
assert np.min(np.std(ring[:,0].reshape(-1,2400),axis=1))>32768*.012
for name,seconds in [('A1_Voice_V18_7s5.mp3',7.5),('A3_Call_V18_4s.mp3',4)]:
    assert abs(len(audio(name))-int(48000*seconds))<1152
movie_audio=audio(movie)
assert abs(movie_audio).max()<.96
assert abs(movie_audio[193000:383000]).max()<.0001
for cut in (audio('Kvant_V18_Call_4s.mp4')[:192000],movie_audio[384000:576000]):
    minimum=np.min(np.std(cut[:,0].reshape(-1,2400),axis=1))
    print('Call floor, 50 ms, dBFS',round(20*np.log10(minimum),2))
    assert minimum>.012
sr=48000
pickup=movie_audio[576000+12000:576000+22000].mean(axis=1)
spec=np.fft.rfft(pickup*np.hanning(len(pickup)))
freq=np.fft.rfftfreq(len(pickup),1/sr)
peak=np.max(abs(spec[(freq>13700)&(freq<16000)]))/len(pickup)
print('High pickup band, dBFS',round(20*np.log10(peak+1e-9),2))
assert peak<.0006
t,f0,reliability=track(voice.mean(1)/32768.,sr,65.,310.)
pitch=f0[reliability>.65]
print('Speech F0, 10th/50th/90th percentiles, Hz',np.percentile(pitch,[10,50,90]).round(1))
assert 92 < np.median(pitch) < 145
for left,right in [(.6,1.96),(2.15,3.2),(3.47,5.5),(5.8,7.13)]:
    assert np.std(voice[round(left*sr):round(right*sr)])>2200
print('PCM, AAC, MP3 and cue checks passed')
