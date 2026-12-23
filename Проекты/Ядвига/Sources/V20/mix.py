"""Render 48 kHz stems, cue sheet and visemes, all timed from the answer."""
import sys
from pathlib import Path
import numpy as np
from scipy import signal
from scipy.io import wavfile

src=Path(sys.argv[1]).absolute()
edit=src.parent.parent/'Editing'
hz=48000
n=hz*20
def ix(x):return int(round(hz*x))
def source(p):
    sr,w=wavfile.read(p)
    if sr!=hz or w.dtype!=np.int16:raise ValueError(p)
    if w.ndim==1:w=np.repeat(w[:,None],2,axis=1)
    return w.astype('float64')/32768
def old(track):
    vers='V19' if track=='A1_Voice' else 'V18'
    return source(edit/vers/f'{track}_{vers}_7s5.wav')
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
a1,a2,fx,air,radio,jets=(np.zeros((n,2)) for _ in range(6))
for dest,tr in ((a1,'A1_Voice'),(a2,'A2_Score'),(fx,'A3_FX')):
    dest[:ix(7.5)]=old(tr)
for k,t in enumerate([9.18,13.29,17.22]):
    w=source(src/f'L{k}.wav')
    off=ix(t-[.040,.035,.040][k])
    a1[off:off+len(w)]=w
# A small, descending digital repeat cut from the last word, on the speech stem.
starts=[7.513,7.735,7.882]
for j,stamp in enumerate(starts):
    part=band(slice_(a1,6.883,6.883+[.187,.116,.067][j]),400,4450)
    add(a1,part,stamp,[-23,-26,-32][j],-.08+.08*j,attack=.003,release=.008,limit=.18)
# Reuse the same score underneath the successful reconnection.
score=old('A2_Score')
for k,at in enumerate([8.86,11.64,14.43,17.10]):
    part=slice_(score,3.44,6.94 if k<3 else 6.33)
    u=np.arange(len(part))/hz
    part*=gate(u,0,.48,u[-1]-.59,u[-1])[:,None]
    a2[ix(at):ix(at)+len(part)]+=part*.66
t=np.arange(n)/hz
env=(.98-.97*gate(t,7.43,7.93,8.52,9.16))*gate(t,.17,.63,19.72,20.)
arena=band(source(src/'Arena.wav'),90,9500)
arena*=min(10**(-38.5/20)/np.std(arena),.166/abs(arena).max())
air+=arena*env[:,None]
# Separate recorded crackles, impacts and Doppler passes. No dialogue or music in these clips.
hits=source(src/'Sparks.wav')
for i,(at,side) in enumerate([(1.26,-.54),(3.10,.54),(5.02,.58),(6.58,-.61),(9.44,-.64),(9.92,.53),
        (11.33,-.68),(12.14,.65),(14.55,.55),(14.91,-.47),(16.45,-.72),(18.14,-.58),(18.55,.64),(19.26,-.68)]):
    cue=slice_(hits,0,.45) if i%2 else slice_(hits,.434,.974)
    # Alternate soft secondary volleys with individual, differently paced bolts.
    if i in (1,5,8,10,12):
        cue=slice_(hits,1.51,2.33)
    cue=signal.resample_poly(cue,[93,113,85,106,90,102,110,95,108,85,94,107,97,122][i],100,axis=0)
    add(air,band(cue,205,4400 if i%3 else 3350),at,[-36,-38,-34,-37][i%4],side,side*.48,release=.085,limit=.079)
for at,p in [(2.14,.76),(5.57,.4),(10.62,-.45),(15.66,.66)]:
    add(air,band(slice_(hits,1.46,2.58),190,5700),at,-38,p,p*.35,release=.11,limit=.065)
for at,p in [(4.85,.6),(16.75,-.52)]:
    add(air,band(slice_(hits,2.69,4.36),85,4300),at,-34.2,p,release=.27,limit=.11)
fly=source(src/'Fly.wav')
add(radio,band(slice_(fly,.032,1.524),230,8600),7.475,-26,0,attack=.006,release=.04,limit=.215)
# The old connection chirp is absent. Noise breaks up and comes back with the picture.
add(radio,band(slice_(fly,.143,.896),550,6850),7.721,-32,0,release=.088,limit=.092)
add(jets,band(slice_(fly,1.90,3.17),185,10300),9.747,-31,-.78,-.34,limit=.14)
add(jets,band(slice_(fly,2.23,3.28),260,9600),10.94,-37.5,-.32,-.48,limit=.07)
add(jets,band(slice_(fly,3.15,4.45),155,10500),11.46,-30,-.38,.78,limit=.17)
for a,b,at in [(5.16,6.51,13.291),(6.86,8.18,13.704)]:
    add(jets,band(slice_(fly,a,b),90,9600),at,-28.8,-.76,.83,release=.11,limit=.16)
# Keep the name and the final syllable of Kvantoriumy in front of the fly-by.
focus=gate(t,10.30,10.42,10.95,11.12)+gate(t,12.42,12.54,12.91,13.16)
air*=(1-.49*focus)[:,None]
jets*=(1-.55*focus)[:,None]
a1*=(1+.53*gate(t,12.51,12.61,12.87,12.98))[:,None]
a3=fx+air+radio+jets
def save(name,x):
    w=np.rint(x*32768).astype(np.int32)
    if abs(w).max()>=32760:raise ValueError(name+' overload')
    wavfile.write(name+'.wav',hz,w.astype('<i2'))
    return w
v=save('A1',a1);m=save('A2',a2);e=save('A3',a3)
save('ME',(m+e)/32768)
save('Master',(v+m+e)/32768)
for name,ch in [('Battle',air),('Drop',radio),('Flight',jets)]:save(name,ch)
# The same mouth channels as V17. The lip lead is about 12 ms.
def peak(time,anchors,width):
    return max(np.exp(-((time-p)/width)**2) for p in anchors)
shut=[9.19,9.79,10.04,10.55,11.06,11.39,11.75,12.00,12.23,12.61,13.39,13.88,14.16,14.59,15.59,15.95,16.32,16.59,18.55,18.99,19.23]
rounds=[10.98,11.96,12.45,12.59,14.53,14.78,15.03,17.36,17.87,18.48,18.68]
wide=[9.38,10.56,10.87,11.62,12.30,13.61,14.43,15.24,15.61,16.,16.56,17.78,18.17,19.20]
with open('mouth.txt','w') as f:
    for frame in range(480):
        u=(frame+.8)/24
        a=a1[max(0,ix(u-.034)):ix(u+.034),0]
        op=ramp(np.sqrt(np.mean(a*a)),.004,.105)**.61
        if 7.5<=u<9:op=0
        print(op*(1-.945*peak(u,shut,.032)),op*peak(u,rounds,.067),op*peak(u,wide,.079),file=f)
