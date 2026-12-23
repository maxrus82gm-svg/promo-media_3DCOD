"""Render the five phrases and 48 kHz stems, all timed from the answer."""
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
for i,at in enumerate([.14,3.90,7.12,9.76,13.53]):
    x=source(src/f'L{i}.wav')
    a1[ix(at):ix(at)+len(x)]=x
t=np.arange(n)/hz
# Same harmonic bed and the distant city heard at the end of V20.
score=source(edit/'V18/A2_Score_V18_7s5.wav')
for at in [0,2.76,5.51,8.28,11.02,13.78,16.52]:
    v=slice_(score,3.44,min(6.94,3.44+18-at))
    u=np.arange(len(v))/hz
    a2[ix(at):ix(at)+len(u)]+=v*(.74*gate(u,0,.45,u[-1]-.6,u[-1]))[:,None]
arena=band(source(prev/'Arena.wav'),90,9100)
arena=arena[ix(1):ix(19)]
air+=arena*(10**(-38.5/20)/np.std(arena))
hits=source(prev/'Sparks.wav')
for i,at in enumerate([1.08,2.09,4.84,7.49,11.27,13.83,15.66,16.20]):
    cue=slice_(hits,*[(.41,.97),(1.48,2.37),(.03,.47)][i%3])
    cue=signal.resample_poly(cue,[114,91,97,85,117,91,105,112][i],100,axis=0)
    side=(-.65 if i%2==0 else .6)
    add(air,band(cue,180,3900),at,[-36,-38,-36,-34.5,-38,-40,-41,-40][i],side,side*.4,limit=.082,release=.1)
add(air,band(slice_(hits,2.71,4.51),80,3100),7.69,-36,.59,release=.23,limit=.095)
air*=((1-.33*ramp(t,9.2,14))*gate(t,0,.14,17.79,18))[:,None]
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
airlift(.44,.92,-40,.41)
for i,f in enumerate([349,523,698]): sound(.64+.159*i,f,-40+i*.75,.47)
sound(1.86,440,-40,.48)
sound(3.27,883,-38,.28,.39,-.22)
sound(3.33,293,-35,.34,.42,-.49)
for i in range(5):sound(5.34+i*.135,613+60*i,-40,.095,.36+.04*i)
for i in range(5):
    sound(7.58+i*.132,730-58*i,-36,.182,.69,-1.29)
    airlift(7.51+i*.132,.204,-40,.62)
airlift(9.37,1.22,-39,.47)
for i in range(8): sound(9.46+i*.084,494+71*(i%4),-43,.15,.63-.06*i)
sound(10.44,524,-36,.62);sound(10.56,784,-39,.41)
airlift(10.64,.93,-41,.35)
for i,(at,f) in enumerate([(11.44,392),(12.21,524),(13.26,658),(13.39,783)]):
    sound(at,f,-39,.37,.27+.14*i)
airlift(13.54,1.46,-41,.35)
for i,f in enumerate([392,494,587]):
    sound(14.63+i*.28,f,-38,.48,.21+.25*i)
for i,f in enumerate([130.812,195.998,261.62,329.63,392]):
    sound(14.1+.225*i,f,-46,2.55,-.45+.21*i,0,.41,a2)
for i,f in enumerate([392,523,784]): sound(17.06+.093*i,f,-39,.64,.45,-.02,.03)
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
shut=[.16,.84,1.56,1.82,2.28,2.46,3.08,4.72,5.12,5.44,6.12,7.38,7.78,8.39,8.72,8.81,8.96,9.10,9.98,10.59,10.78,11.37,11.55,11.8,11.91,14.11,14.21,14.80,15.38,15.72,16.01,16.34,16.47,16.8,17.0,17.19]
rounds=[.54,.74,1.36,1.62,1.74,2.14,3.25,4,4.18,4.79,5.42,5.79,6.30,7.27,8.46,9.05,10.12,10.71,11.25,12.35,12.60,13.82,14.43,14.62,14.94,15.46,15.66,16.41,16.55,17.06,17.38]
wide=[.38,1.06,2,2.42,2.78,3.13,4.38,4.63,4.92,5.18,5.58,6.19,6.44,7.6,7.85,8.01,8.58,9.28,9.87,10.31,10.52,10.84,11.47,11.93,12.16,12.75,13.96,14.18,15.06,15.77,15.95,16.21,16.94,17.25]
with open('mouth.txt','w') as f:
    for frame in range(432):
        u=(frame+.73)/24
        a=a1[max(0,ix(u-.032)):ix(u+.032),0]
        op=ramp(np.sqrt(np.mean(a*a)),.003,.105)**.61
        print(op*(1-.945*peak(u,shut,.031)),op*peak(u,rounds,.055),op*peak(u,wide,.062),file=f)
