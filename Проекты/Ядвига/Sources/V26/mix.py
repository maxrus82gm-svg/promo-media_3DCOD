"""V26. The only Yadviga voice source is Ekaterina. All offsets are in seconds."""
from pathlib import Path
import sys
import numpy as np
from scipy import signal
from scipy.io import wavfile

src=Path(sys.argv[1]).resolve()
edit=src.parent.parent/'Editing'
sr=48000

def ix(t): return round(t*sr)
def read(p):
    rate,x=wavfile.read(p)
    if rate!=sr or x.dtype!=np.int16:raise ValueError(p)
    if x.ndim==1:x=np.repeat(x[:,None],2,axis=1)
    return x.astype(float)/32768
def smooth(a,b,x):
    f=np.clip((x-a)/(b-a),0.,1.)
    return f*f*(3-2*f)
def fade(x,start,end):
    t=np.arange(len(x))/sr
    d=len(t)/sr
    return x*(smooth(0,start,t)*smooth(d,d-end,t))[:,None]
def place(track,t,w,gain=1):
    i=ix(t)
    track[i:i+len(w)]+=w*gain
def save(name,w):
    if np.max(np.abs(w))>=.99995: raise ValueError(name)
    pcm=np.rint(w*32768).astype('<i2')
    wavfile.write(name+'.wav',sr,pcm)
    return pcm.astype(float)/32768

# Generate 24 fps lip keys from the pre-echo lead. GigaAM token positions are
# kept alongside the takes, so the render itself needs no recognition model.
marks={}
for line in (src/'marks.txt').read_text().splitlines():
    key,*parts=line.split()
    marks[int(key[1:])]=[(float(p.split('-')[0])/1000,p.split('-')[1]) for p in parts]
def controls(path,lead,phonemes,evil):
    x=lead.mean(axis=1)
    def weight(t,letters,sigma):
        return max((np.exp(-((t-u)/sigma)**2) for u,c in phonemes if c in letters and abs(t-u)<.23),default=0.)
    keys=[]
    for i in range(len(x)//2000):
        t=(i+.81)/24
        z=x[max(0,ix(t-.034)):ix(t+.034)]
        amp=smooth(.003,.126,np.std(z))**.52
        labial=weight(t,'бпм',.037)
        tuck=max(labial,.52*weight(t,'вф',.043))
        rnd=.89*weight(t,'оуюё',.078)*amp
        wide=weight(t,'еэиыя',.075)
        vowel=weight(t,'аеёиоуыэюя',.060)
        opening=.018+amp*(.67+.345*vowel)*(1-.984*tuck)
        smile=(.16+.20*smooth(14,18,t)+.58*smooth(24.34,24.82,t)) if evil else (
            .75+.21*smooth(9.85,11.22,t)-.53*smooth(16.64,18.91,t))
        keys.append((opening,.89+.15*wide*amp-.238*rnd,rnd,tuck,smile,amp))
    np.savetxt(path,keys,fmt='%.6f')

a1=np.zeros((ix(114),2))
me=np.zeros_like(a1)
music=read(edit/'V04/A2_V04_Music.wav')
glitch=read(edit/'V04/A3_V04_Glitch.wav')
me[:ix(20)]=music+glitch
me[ix(20):ix(46)]=read(edit/'V16/ME_V16_Music_FX.wav')
g=fade(read(src.parent/'V17/Fx.wav')[ix(.05):ix(1.56)],.009,.045)
for at,d,gain in ((.78,.31,.26),(1.57,.51,.35),(2.46,1.42,.59)):
    place(me,42+at,fade(g[:ix(d)],.004,.028),gain)
starts=[.36,3.68,5.78,10.23,13.39,None,.195,1.80,5.10,7.94,9.50,10.51,13.25,16.18,18.83,21.38,24.63]
clips={i:read(src/f'E{i:02}.wav') for i,t in enumerate(starts) if t is not None}
for dark in (False,True):
    duration=26 if dark else 20
    offset=20 if dark else 0
    clean=np.zeros((ix(duration),2))
    echo=np.zeros_like(clean)
    phonemes=[]
    for i,w in clips.items():
        if (i>5)!=dark:continue
        t=starts[i]
        place(clean,t,w,.938)
        phonemes.extend((t+u,c) for u,c in marks[i])
        if dark:
            band=signal.sosfilt(signal.butter(2,[290,4900],btype='bandpass',fs=sr,output='sos'),w,axis=0)
            for j,(delay,amp) in enumerate(((.135,.175),(.270,.070),(.405,.028))):
                place(echo,t+delay,band,amp*np.array([1,.48] if j%2 else [.46,1]))
    if not dark:
        for at,d,vol in ((18.90,.197,.67),(19.112,.133,.54),(19.27,.075,.47),(19.364,.064,.40)):
            place(clean,at,fade(clips[4][ix(4.78):ix(4.78+d)],.006,.014),vol)
            phonemes.append((at+.04,'ю'))
    controls(('evil' if dark else 'intro')+'/controls.dat',clean,phonemes,dark)
    place(a1,offset,clean+echo)
    if dark:
        # Keep the same drop-out as the picture. The laugh ends before black.
        t=np.arange(ix(duration))/sr
        a1[ix(20):ix(46)]*=smooth(25.96,25.77,t)[:,None]
        me[ix(20):ix(46)]*=(smooth(25.96,25.81,t)*(1-.115*smooth(22.6,24.8,t)))[:,None]

# Four seconds of black for the live host, then a single complete ringtone.
me[ix(50):ix(54)]=read(edit/'V18/A3_Call_V18_4s.wav')
for version,at,duration in ((20,54,20),(21,74,18),(24,92,22)):
    for lane,track in (('A1',a1),('ME',me)):
        w=read(edit/f'V{version}/{lane}_Kvant_V{version}_{duration}s.wav')
        assert len(w)==ix(duration)
        place(track,at,w)
# Linked peak guard over rare coincidences of consonants and transients.
from scipy.ndimage import maximum_filter1d,gaussian_filter1d
n=ix(46)
peak=np.max(abs(a1[:n]+me[:n]),axis=1)
hold=maximum_filter1d(peak,size=1441)
gain=gaussian_filter1d(np.minimum(1,.835/np.maximum(hold,.001)),sigma=120,truncate=3.5)
for stem in (a1,me):stem[:n]*=gain[:,None]
a1=save('Voice',a1)
me=save('ME',me)
mix=save('Sound',a1+me)
assert np.all(mix[ix(46):ix(50)]==0)
for start,finish in ((0,20),(20,46),(50,54),(54,74),(74,92),(92,114)):
    w=mix[ix(start):ix(finish)]
    print(f'{start:3}–{finish:3} s   peak {np.max(abs(w)):.3f}   RMS {20*np.log10(np.std(w)):.2f} dBFS')
