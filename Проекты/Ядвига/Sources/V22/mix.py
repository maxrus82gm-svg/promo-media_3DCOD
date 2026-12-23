"""Render the seven lines and 48 kHz stems, all timed from the answer."""
import sys
from pathlib import Path
import numpy as np
from scipy import signal
from scipy.io import wavfile

src=Path(sys.argv[1]).absolute()
prev=src.parent/'V20'
edit=src.parent.parent/'Editing'
hz=48000
n=hz*18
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
for i,at in enumerate([0.16,2.74,5.92,8.43,10.975,13.4,16.68]):
    x=source(src/f'L{i}.wav')
    a1[ix(at):ix(at)+len(x)]=x
t=np.arange(n)/hz
# The recording continues from the quieter background at the end of V21.
score=source(edit/'V18/A2_Score_V18_7s5.wav')
for at in [0,2.76,5.51,8.28,11.02,13.78,16.52]:
    v=slice_(score,3.44,min(6.94,3.44+18-at))
    u=np.arange(len(v))/hz
    a2[ix(at):ix(at)+len(u)]+=v*(.74*gate(u,0,.45,u[-1]-.6,u[-1]))[:,None]
arena=band(source(prev/'Arena.wav'),90,9100)
arena=np.concatenate([arena[ix(8):],arena[:ix(6)]])
air+=arena*(10**(-41.5/20)/np.std(arena))
hits=source(prev/'Sparks.wav')
for i,at in enumerate([.64,1.46,5.89,8.66,11.05,12.03,15.11]):
    cue=slice_(hits,*[(.41,.97),(1.48,2.37),(.03,.47)][i%3])
    cue=signal.resample_poly(cue,[114,91,97,85,117,91,105,112][i],100,axis=0)
    side=(-.65 if i%2==0 else .6)
    add(air,band(cue,180,3900),at,[-37,-39,-37,-39,-39,-41,-42][i],side,side*.4,limit=.082,release=.1)
add(air,band(slice_(hits,2.71,4.51),80,3100),8.74,-41,.59,release=.23,limit=.095)
air*=((1-.46*ramp(t,11.8,16.6))*gate(t,0,.14,17.79,18))[:,None]
# Projected items have their own position and short, voiced resonances.
rng=np.random.default_rng(1721)
def sound(at,freq,level,span=.37,pan=.49,sweep=.12,lift=0,stem=glass):
    dt=np.arange(ix(span))/hz
    phase=2*np.pi*freq*(dt + sweep*(dt-span*(1-np.exp(-dt/span)))+.016*np.sin(9*dt))
    env=(1-np.exp(-dt/(.006+lift)))*np.exp(-4*dt/span)
    pulse=env*(np.sin(phase)+.26*np.sin(2.003*phase)+.07*np.sin(3.03*phase))
    add(stem,np.repeat(pulse[:,None],2,axis=1),at,level,pan,pan*.81,release=.060,limit=.081)
def airlift(at,span,level,pan):
    dt=np.arange(ix(span))/hz
    v=band(rng.normal(size=(len(dt),2)),810,3990)
    env=np.sin(np.pi*dt/span)**2
    add(glass,v*env[:,None],at,level,pan-.25,pan,limit=.075)
airlift(.34,.74,-40,.53)
sound(.64,349,-39,.48)
sound(.91,523,-37,.5)
airlift(1.03,.60,-41,.4)
sound(1.51,784,-37,.6)
sound(1.59,1174,-42,.47)
airlift(2.38,.81,-43,.19)
# Envelope 1 is already on the screen. The others arrive with a short rising phrase.
for i,f in enumerate([392,494,523,587,660,784]):
    sound(3.21+i*.177,f,-39,.237,[.35,.51,.64,.25,.36,.52][i],.015)
for i in range(7):sound(6.15+i*.048,1046-80*i,-43,.114,.19+.08*i,-.31)
sound(6.51,264,-36,.37,.45,-.47)
sound(6.61,523,-38,.412,.4,.004)
airlift(7.09,1.36,-35,.55)
sound(7.23,148,-37,.97,.55,-.51,.025)
sound(8.07,659,-38,.63,.39,0)
sound(8.17,784,-37,.63,.56,0)
for i in range(8):sound(8.92+i*.19,539+110*(i%2),-42,.10,.34+.08*(i%3),-.73)
sound(10.96,523,-40,.26)
sound(11.11,784,-38,.4)
airlift(12.93,.87,-41,.33)
for i,f in enumerate([330,392,440,494,523,587,659]):
    sound(14.08+i*.322,f,-41,.209,.21+.06*i,.01)
# Let the last two syllables stand clear. A soft resolution bridges to the held map.
for i,f in enumerate([130.813,195.998,261.626,329.628,392]):
    sound(15.72+.16*i,f,-44,1.64,-.46+.22*i,0,.28,a2)
for i,f in enumerate([523.25,659.25,784]):
    sound(17.24+.09*i,f,-36,.51,.39-.22*i,0)
a2*=gate(t,0,.06,17.84,18)[:,None]
glass*=gate(t,0,.04,17.82,18)[:,None]
a3=air+glass
def save(name,x):
    w=np.rint(x*32768).astype(np.int32)
    if abs(w).max()>=32760:raise ValueError(name+' overload')
    wavfile.write(name+'.wav',hz,w.astype('<i2'))
    return w
v=save('A1',a1);m=save('A2',a2);e=save('A3',a3)
save('ME',(m+e)/32768)
save('Master',(v+m+e)/32768)
save('Battle',air); save('Projection',glass)
# Lip closures, rounded and broad vowels anchored to the recorded consonants.
def peak(time,anchors,width):
    return max(np.exp(-((time-p)/width)**2) for p in anchors)
shut=[.19,.52,2.81,3.87,4.20,4.60,4.97,5.38,5.62,5.99,6.1,6.58,6.98,7.27,7.43,8.57,8.76,9.01,9.1,9.64,9.94,10.02,10.57,11.67,12.29,13.43,13.75,14.82,15.04,15.18,15.66,16.15]
rounds=[.40,1.20,1.4,2.20,2.9,3.26,3.39,4.13,5.22,5.58,6.32,6.48,6.69,7.36,7.48,7.84,9.07,9.16,10.24,10.43,10.63,11.97,12.93,14.36,14.72,15.47,16.8]
wide=[.56,.89,1.60,1.76,1.95,2.36,3.06,3.7,4.33,4.71,4.94,5.43,6.04,6.88,7.21,8.55,8.87,9.32,9.55,9.79,9.99,11.12,11.29,11.45,11.81,12.40,12.61,12.82,13.60,13.85,14.51,14.89,15,15.25,16.07,16.94,17.12]
with open('mouth.txt','w') as f:
    for frame in range(432):
        u=(frame+.73)/24
        a=a1[max(0,ix(u-.032)):ix(u+.032),0]
        op=ramp(np.sqrt(np.mean(a*a)),.003,.105)**.61
        print(op*(1-.945*peak(u,shut,.031)),op*peak(u,rounds,.055),op*peak(u,wide,.062),file=f)
