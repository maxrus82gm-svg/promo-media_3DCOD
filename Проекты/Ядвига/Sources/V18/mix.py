"""Replace the call, pickup and the speaking track only. All times in seconds."""
import sys
from pathlib import Path
import numpy as np
from scipy import signal
from scipy.io import wavfile
from scipy.ndimage import uniform_filter1d
from register import smooth, process_voice

sr=48000
src=Path(__file__).resolve().parent
out=Path(sys.argv[1])
out.mkdir(parents=True,exist_ok=True)
def read(name,seconds):
    r,a=wavfile.read(src/name)
    assert r==sr and a.shape==(round(seconds*sr),2)
    return a.astype(np.float64)/32768

def pcm(y):
    assert np.max(abs(y)) < .99
    return np.rint(y*32767).astype('<i2')

def write(name,a):
    wavfile.write(out/name,sr,a if a.dtype==np.int16 else pcm(a))

def repeat_call():
    # Only edit existing takes. Retain the original note attacks and
    # overlap the releases across both joins and the end/start boundary.
    original=read('Call.wav',8).mean(1)
    n=4*sr
    loop=np.zeros(n)
    step=n//3
    indices=np.arange(-round(.011*sr),round(1.59*sr))
    t=indices/sr
    fade=smooth(-.011,-.002,t)*smooth(1.58,1.37,t)
    for i,stamp in enumerate((4,2,6)):
        piece=original[stamp*sr+indices]*fade
        loop[(i*step+indices+round(.009*sr))%n]+=piece
    # Same acoustics at the loop point as everywhere else.
    loop+=.215*np.roll(loop,round(.125*sr))+.175*np.roll(loop,round(.25*sr))
    def rms(z,seconds):
        return np.sqrt(np.maximum(1.e-10,uniform_filter1d(z*z,round(sr*seconds),mode='wrap')))
    level=rms(loop,.079)
    gain=np.clip((.058/(level+.0004))**.61,.44,3.6)
    gain=uniform_filter1d(gain,round(.049*sr),mode='wrap')
    loop*=gain
    loop=signal.sosfiltfilt(signal.butter(2,[160,4400],btype='bandpass',fs=sr,output='sos'),
                             np.tile(loop,3))[n:2*n]
    loop*=.055/np.std(loop)
    return np.repeat(loop[:,None],2,axis=1)

call=repeat_call()
dry=read('Kvant.wav',7.5).mean(1)
voiced=process_voice(dry,sr)
voice=np.repeat(voiced[:,None],2,axis=1)
score=read('A2.wav',7.5)
battle=read('A3.wav',7.5)
t=np.arange(len(battle))/sr
# Remove the old acceptance chirp. Keep the background action and music
# sample-identical after the connection. No extra alert before the voice.
battle*=smooth(.505,.546,t)[:,None]
tail=call[:round(.165*sr)]*smooth(.165,0,t[:round(.165*sr)])[:,None]
battle[:len(tail)]+=tail
total=voice+score+battle
begin=read('Break.wav',4)
master=np.zeros((round(19.5*sr),2),dtype='<i2')
master[:4*sr]=np.rint(begin*32768).astype('<i2')
master[8*sr:12*sr]=pcm(call)
master[12*sr:]=pcm(total)
write('Master.wav',master)
write('A3_Call_V18_4s.wav',call)
write('A1_Voice_V18_7s5.wav',voice)
write('A2_Score_V18_7s5.wav',np.rint(score*32768).astype('<i2'))
write('A3_FX_V18_7s5.wav',battle)
write('ME_Kvant_V18_7s5.wav',score+battle)
print('PCM peak',round(20*np.log10(np.max(abs(master))/32768),2),'dBFS')
print('Loop end/start step',round(abs(call[-1,0]-call[0,0]),7))
print('Minimum 50ms call level',round(20*np.log10(np.std(call[:,0].reshape(-1,2400),axis=1).min()),1),'dBFS')
