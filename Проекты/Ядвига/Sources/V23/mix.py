"""Render the last line and 48 kHz stems, all timed from the answer."""
import sys
from pathlib import Path
import numpy as np
from scipy import signal
from scipy.io import wavfile

src=Path(sys.argv[1]).absolute()
prev=src.parent/'V20'
edit=src.parent.parent/'Editing'
hz=48000
n=hz*5
def ix(x):return int(round(hz*x))
def source(p):
    sr,w=wavfile.read(p)
    if sr!=hz or w.dtype!=np.int16:raise ValueError(p)
    if w.ndim==1:w=np.repeat(w[:,None],2,axis=1)
    return w.astype('float64')/32768
def ramp(x,a,b):
    z=np.clip((x-a)/(b-a),0,1)
    return z*z*(3-2*z)
def gate(t,a,b,c,d):
    return ramp(t,a,b)*ramp(t,d,c)
def mono(w):
    return w.mean(axis=1)
def band(x,low,high):
    return signal.sosfilt(signal.butter(2,[low,high],btype='bandpass',fs=hz,output='sos'),x,axis=0)
def add(dest,clip,start,level,pan=0,endpan=None,attack=.008,release=.03,limit=.24):
    z=mono(clip)
    d=len(z)/hz
    u=np.arange(len(z))/hz
    vel=gate(u,0,attack,d-release,d)
    z=z*vel
    if np.std(z)<1.e-6:raise ValueError('empty cue')
    z*=min(10**(level/20)/np.std(z),limit/max(abs(z)))
    v=pan if endpan is None else pan+(endpan-pan)*ramp(u,.05*d,d*.93)
    a=ix(start)
    dest[a:a+len(z),0]+=z*np.sqrt(1-v)
    dest[a:a+len(z),1]+=z*np.sqrt(1+v)
def slice_(x,a,b):return x[ix(a):ix(b)]
a1,a2,air,glass=(np.zeros((n,2)) for _ in range(4))
# The accepted voice runs at native pitch and speed.
start=1.125
x=source(src/'L0.wav')
a1[ix(start):ix(start)+len(x)]=x
t=np.arange(n)/hz
score=source(edit/'V18/A2_Score_V18_7s5.wav')
for at in [0,2.76]:
    v=slice_(score,3.44,min(6.94,3.44+5-at))
    u=np.arange(len(v))/hz
    a2[ix(at):ix(at)+len(u)]+=v*(.83*gate(u,0,.34,u[-1]-.48,u[-1]))[:,None]
arena=band(source(prev/'Arena.wav'),90,9100)[ix(8):ix(13)]
air+=arena*(10**(-38/20)/np.std(arena))
hits=source(prev/'Sparks.wav')
rng=np.random.default_rng(2323)
def effect(at,level,x,pan=0,end=None,limit=.19):
    add(glass,np.repeat(x[:,None],2,axis=1),at,level,pan,end,attack=.002,release=.054,limit=limit)
def strike(at,side,k):
    a=np.arange(ix(.415))/hz
    # Chirp accelerates across the stage. A descending overtone catches the rebound.
    phase=2*np.pi*k*(590*a+500*a*a)
    v=gate(a,0,.25,.326,.415)
    effect(at-.364,-27,v*(np.sin(phase)+.43*np.sin(1.996*phase)+.22*np.sin(.38*phase)),side,0)
    add(air,band(slice_(hits,.03,.47),330,6400),at-.374,-30,side,0,limit=.112)
    a=np.arange(ix(.835))/hz
    noise=band(rng.normal(size=len(a)),202,6700)
    thump=np.sin(2*np.pi*k*(63*a+6*(1-np.exp(-a*39))))
    effect(at,-22,(thump+noise*.94)*np.exp(-a*8.4),.08*side,limit=.315)
    add(air,band(slice_(hits,1.485,2.28),90,4200),at,-25,.02,.4*side,limit=.19)
    # Elastic shield, pitched metal resonance and an expanding stereo ring.
    for i,f in enumerate([183.8,369.9,551,932,1473,2022]):
        wave=np.sin(2*np.pi*k*f*(a+.022*(1-np.exp(-a*8.3))))
        effect(at,-31-i*1.65,wave*np.exp(-a*(4.8+i*.7)),0,(-1)**i*.86)
    effect(at,-32,band(noise,2400,5800)*np.sin(59*a)**6*np.exp(-a*4),.15*side,-.88*side)
strike(11/24,.84,1.12)
strike(99/24,-.85,.91)
add(air,band(slice_(hits,2.69,3.64),164,4800),1.69,-41,-.59,limit=.049)
# A small motor whines as Kvant leaves the field of view.
a=np.arange(ix(.9))/hz
v=gate(a,0,.47,.52,.9)
effect(2.81,-28,v*(band(rng.normal(size=len(a)),120,2600)+.28*np.sin(2*np.pi*(331*a-101*a*a))),0,-.93)
effect(2.92,-32,v*np.sin(2*np.pi*(179*a-47*a*a)),.04,-.8)
air*=(gate(t,0,.14,4.78,5)*(1-.50*gate(t,.85,1.12,2.58,2.86)))[:,None]
glass*=gate(t,0,.05,4.79,5)[:,None]
a3=air+glass
def save(name,x):
    w=np.rint(x*32768).astype(np.int32)
    if abs(w).max()>=32760:raise ValueError(name+' overload')
    wavfile.write(name+'.wav',hz,w.astype('<i2'))
    return w
v=save('A1',a1);m=save('A2',a2);e=save('A3',a3)
save('ME',(m+e)/32768)
save('Master',(v+m+e)/32768)
save('Battle',air); save('Shield',glass)
# Lip closures, rounded and broad vowels anchored to the recorded consonants.
def peak(time,anchors,width):
    return max(np.exp(-((time-p)/width)**2) for p in anchors)
with open('mouth.txt','w') as f:
    for frame in range(120):
        u=(frame+.73)/24
        a=a1[max(0,ix(u-.032)):ix(u+.032),0]
        op=ramp(np.sqrt(np.mean(a*a)),.003,.105)**.61
        q=u-start
        print(op*(1-.93*peak(q,[.28,.71,1.115],.024)),op*peak(q,[.78,.93,1.047],.051),
              op*peak(q,[.21,.34,.49,1.17,1.29],.066),file=f)
