"""Continue the native 48 kHz stems. No encoded clip, resampling or retiming of dialogue."""
import subprocess,sys
from pathlib import Path
import numpy as np
from scipy.io import wavfile
from scipy import signal
src=Path(sys.argv[1]).resolve()
hz=48000
n=hz*22
step=hz//24
intro=416
at=intro*step
def section(name):
    d=Path(name)
    d.mkdir(exist_ok=True)
    s=src.parent/name
    subprocess.run([sys.executable,s/'mix.py',s],cwd=d,check=True)
    return (d/'mouth.txt').read_text().splitlines()
a=section('V22')
b=section('V23')
mouth=a[:intro]+b[:528-intro]
assert len(mouth)==528
Path('mouth.txt').write_text('\n'.join(mouth)+'\n')
def stem(folder,k):
    sr,d=wavfile.read(Path(folder)/(k+'.wav'))
    assert sr==hz and d.dtype==np.int16
    return d.astype(np.int32)
def add(k,j):
    a=stem('V22',k)
    b=stem('V23',j)
    out=np.zeros((n,2),np.int32)
    out[:len(a)]+=a
    out[at:]+=b[:n-at]
    return out
voice=add('A1','A1')
music=add('A2','A2')
bg=add('Battle','Battle')
fx=add('Projection','Shield')
# A fast, distant pass across the skyline. The sound exits left, without an impact.
u=np.arange(12*step)/(12*step)
t=.5*u
p=.85-1.73*u
ph=2*np.pi*(1095*t-655*t*t)
w=signal.sosfilt(signal.butter(2,[820,5800],btype='bandpass',fs=hz,output='sos'),
                 np.random.default_rng(1024).normal(size=len(u)))
z=(np.sin(ph)+.37*np.sin(2.016*ph)+.63*w)*np.sin(np.pi*u)**1.6
fx[-len(u):]+=np.rint(1420*z[:,None]*np.stack([np.sqrt(1-p),np.sqrt(1+p)],axis=1)).astype(np.int32)
# End in place, silent on the last sample. First cue and both shield transients unaffected.
fade=.5+.5*np.cos(np.linspace(0,np.pi,6*step))
for tr in [music,fx,bg]:
    tr[-len(fade):]=np.rint(tr[-len(fade):]*fade[:,None])
def save(name,x):
    assert np.max(np.abs(x))<32760 and len(x)==n
    wavfile.write(name+'.wav',hz,x.astype('<i2'))
save('Battle',bg)
save('Action',fx)
save('A1',voice)
save('A2',music)
save('A3',fx+bg)
save('ME',music+fx+bg)
save('Master',voice+music+fx+bg)
