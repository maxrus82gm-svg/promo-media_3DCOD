"""Render the dialogue and 48 kHz stems, all timed from the answer."""
import sys
from pathlib import Path
import numpy as np
from scipy import signal
from scipy.io import wavfile

src=Path(sys.argv[1]).absolute()
prev=src.parent/'V20'
edit=src.parent.parent/'Editing'
hz=48000
n=hz*40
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

k,y,a2,a3=(np.zeros((n,2)) for _ in range(4))
t=np.arange(n)/hz
# Cue starts include the original consonant margins. No resampling or pitch shift.
starts=[4.45,14.87,16.31,17.81,20.33,22.31,23.93,26.69,27.91,31.29,34.55,35.53,38.10,38.08]
for i,start in enumerate(starts):
    v=source(src/f'L{i}.wav')
    dest=y if i in (0,1,2,4,5,6,13) else k
    gain=.66 if i>=12 else .94
    pan=.065 if dest is y else -.055
    dest[ix(start):ix(start)+len(v)]+=v*gain*np.sqrt([1-pan,1+pan])
    if i==0:
        for j in range(1,5):
            h=ix(start+j*.135)
            y[h:h+len(v)]+=band(v,290,4900)*.26**(.75*j)*([.5,.86] if j%2 else [.93,.4])
rng=np.random.default_rng(2503)
a1=y+k
def tone(dest,start,d,f,db,pan=0,kind='bell',sweep=0):
    u=np.arange(min(n-ix(start),ix(d)))/hz
    q=2*np.pi*(u*f+sweep*u**2/2)
    if kind=='bell':
        a=(np.sin(q)+.46*np.sin(q*2.004)*np.exp(-u*4.6)+.17*np.sin(q*3.98)*np.exp(-u*8))
        a*=np.exp(-u*3.75/d)
    elif kind=='bass':
        a=np.exp(-u*2/d)*(np.sin(q)+.42*np.sin(2*q)+.22*np.sin(3*q)+.1*np.sin(5*q))
    else:
        w=q+.032*np.sin(2*np.pi*u*4.88)
        a=(np.sin(w)+.36*np.sin(w*2)+.13*np.sin(w*3)+.061*np.sin(w*4))
        a+=.42*np.sin(w*1.005)+.29*np.sin(w*.995+.91)
        a*=gate(u,0,min(.38,d*.25),.53*d,d)
    if len(u)>128:
        add(dest,np.repeat(a[:,None],2,axis=1),start,db,pan,attack=.004 if kind=='bell' else .032,release=.09,limit=.14)
def freq(m):return 440*2**((m-69)/12)
def air(at,d,lo,hi,level,pan=0,p2=None,peak=.55):
    a=np.arange(ix(d))/hz
    z=band(rng.normal(size=len(a)),lo,hi)*gate(a,0,d*peak,d*peak,d)
    add(a3,np.repeat(z[:,None],2,axis=1),at,level,pan,p2,limit=.17)
# Seven diatonic glass notes and the mechanical latch.
for i,m in enumerate([62,66,69,73,74,78,81]):
    u=.21+.242*i
    tone(a3,u,.76,freq(m),-31+.5*i,-.48+.16*i)
    air(u,.09,2200,8600,-40,-.45+.15*i,peak=.09)
air(1.76,.62,190,2400,-31,-.82,.14)
for u,m in [(2.31,120),(2.422,270)]:
    air(u,.146,170,4210,-27,peak=.11)
    tone(a3,u,.21,m,-27,kind='bass',sweep=-220)
for i,m in enumerate([74,78,81,86]):tone(a3,2.522+.061*i,1.72,freq(m),-33+i*.43,.42-i*.27)
# The original bed of the incoming call, without the ringtone.
theme=source(edit/'V18/A2_Score_V18_7s5.wav')
bed=np.vstack([theme,theme])[:ix(14.1)]
bed*=gate(t[:len(bed)],0,.32,11.47,14.1)[:,None]
bed[:ix(7.5)]*=ramp(t[:ix(7.5)],7.5,7.31)[:,None]
bed[ix(7.5):]*=ramp(t[ix(7.5):len(bed)],7.5,7.75)[:,None]
a2[:len(bed)]+=bed*(.024/np.std(bed))
arena=band(source(prev/'Arena.wav'),90,8500)[:ix(13.66)]
a3[:len(arena)]+=arena*(.015/np.std(arena))*gate(t[:len(arena)],.42,3.94,11.85,13.54)[:,None]
sparks=source(prev/'Sparks.wav')
for u,p in [(3.86,-.57),(6.43,.8),(7.18,-.58),(10.98,.6),(11.75,-.53)]:
    add(a3,band(slice_(sparks,.08,.72),190,6400),u,-33,p,-p*.5)
for u in [3.77,6.65,7.13,8.24,10.93,12.55]:
    air(u,.63,175,2690,-34,.56,-.56)
for i in range(13):
    tone(a3,6.56+i*.14,.43,freq(84-i),-39,rng.uniform(-.58,.58),'bell',-170)
for start in (8.45,11.68):
    air(start,2.39,119,3930,-30,-.7,.7)
    air(start+.29,2.36,2000,11200,-36,-.71,.71)
    for j,m in enumerate([62,69,74,78,81,86]):
        tone(a3,start+j*.223,2.6,freq(m),-36,-.71+j*.24)
# D major. A celesta answers the seven rising tones above a soft string section.
chords=[(50,57,62,66,69),(45,52,61,64,69),(47,54,62,66,71),(43,50,59,62,69),
        (50,57,62,66,69),(52,59,62,67,71),(45,52,61,64,69),(50,57,62,66,69)]
mel=[[74,78,81,86,85,81],[76,73,69,76,78,81],[71,74,78,81,83,78],[79,78,74,71,69,74],
     [74,78,81,86,81,78],[76,79,83,86,88,83],[81,85,88,90,88,85],[86,81,78,74,81,86]]
for i,notes in enumerate(chords):
    a=12+i*3.5
    for j,m in enumerate(notes):
        tone(a2,a+j*.036,4.6,freq(m),-39-j*.64,(-1)**j*(.21+.063*j),'pad')
    for j in range(6):
        u=a+j*3.5/6
        tone(a2,u,1.4,freq(mel[i][j]),-33 if j in (0,3) else -37,.42*np.sin(i+j*1.7))
        if j in (0,3):tone(a2,u,1.8,freq(notes[j//3]-12),-36,.05,'bass')
        if i in (0,4,5,7):
            tone(a2,u+.283,.98,freq(notes[2+j%3]+12),-41,-.38)
for i,m in enumerate([74,81,86,90]):tone(a2,39.17+i*.042,.9,freq(m),-33,-.5+i*.29)
# Birds, drifting air, a motor spun up on the left, then the foal's hooves.
for i in range(5):air(12.8+i*4.8,7.45,390,4740,-49,.52,-.53)
for i,u in enumerate((13.46,13.68,14.20,14.46,19.98,24.35,26.08,33.62,37.86)):
    tone(a3,u,.182,1920+160*(i%3),-35 if u<14.8 else -45,.65*(-1)**(i//2),'bell',5380 if i%2 else -3830)
air(16.84,1.81,245,2200,-36,-.87,-.45)
tone(a3,16.91,1.5,181,-37,-.6,'pad',127)
for j in range(7):
    for i,u in enumerate([0,.105,.193]):
        z=28.66+.447*j+u
        p=.9-1.78*(z-28.66)/3
        tone(a3,z,.108,158+17*i,-36+i,p,'bell',-378)
        air(z,.087,355,2470,-39,p,peak=.12)
    tone(a3,28.62+.447*j,.84,freq([86,88,90,93,95,97,98][j]),-39,.82-j*.24)
air(33.97,1.27,265,5102,-37,-.37,.18)
for j,m in enumerate([74,78,81,86,90,93]):tone(a3,35.31+j*.09,1.2,freq(m),-39,.62-j*.19)
from scipy.ndimage import maximum_filter1d,uniform_filter1d
talk=uniform_filter1d(maximum_filter1d(np.minimum(1,abs(mono(a1))*10),ix(.22)),ix(.36))
a2*=(gate(t,0,.095,39.42,40)*(1-.55*talk))[:,None]
a3*=(gate(t,0,.08,39.27,40)*(1-.43*talk))[:,None]
def save(name,x):
    w=np.rint(x*32768).astype(np.int32)
    if abs(w).max()>=32760:raise ValueError(name+' overload')
    wavfile.write(name+'.wav',hz,w.astype('<i2'))
    return w
gain=.985
kk=save('Kvant',k*gain); yy=save('Yadviga',y*gain)
v=save('A1',(kk+yy)/32768);m=save('A2',a2*gain);e=save('A3',a3*gain)
save('ME',(m+e)/32768);save('Master',(v+m+e)/32768)
print('peak',abs(v+m+e).max()/32768)
# Aperture from voiced energy, spectral tilt for lip rounding and spread.
def jaw(sound,u):
    z=sound[max(0,ix(u-.032)):ix(u+.032),0]
    amp=ramp(np.std(z),.004,.114)**.52
    bw=np.abs(np.fft.rfft(z*np.hanning(len(z))))**2
    f=np.fft.rfftfreq(len(z),1/hz)
    r=bw[(f>320)&(f<1040)].sum()/(1e-5+bw.sum())
    w=bw[(f>1570)&(f<3900)].sum()/(1e-5+bw.sum())
    return amp,amp*ramp(r,.51,.95)*.78,amp*ramp(w,.05,.5)
with open('mouth.txt','w') as f,open('controls.dat','w') as c:
    for i in range(960):
        u=(i+.76)/24
        print(*jaw(k,u),file=f)
        a,r,w=jaw(y,u)
        smile=.17+.66*ramp(u,19.34,21.09)+.16*gate(u,22,22.4,23.7,24.4)
        print(.018+a,.88+.14*w-.25*r,r,0,smile,a,file=c)
