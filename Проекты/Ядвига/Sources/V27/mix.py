"""Conform the two supplied MP3 recordings to the locked V26 pictures.
Run with Python 3.10+, numpy, scipy and FFmpeg with librubberband, from any directory.
The old voice is a timing reference. Only the recorded V25 duet survives at the end.
"""
from pathlib import Path
from scipy.io import wavfile
from scipy import signal as dsp, ndimage as nd
import numpy as np
import subprocess as sp, sys, tempfile

ROOT=Path(__file__).resolve().parents[2]
SRC=ROOT/'Sources'
EDIT=ROOT/'Editing'
OUT=Path(sys.argv[1]).resolve()
OUT.mkdir(parents=True,exist_ok=True)
SR=48000
def ix(t):return int(round(t*SR))
def sl(t,u):return slice(ix(t),ix(u))
def decode(p):
    return np.frombuffer(sp.check_output(['ffmpeg','-v','error','-nostdin','-xerror','-i',p,
              '-map','0:a:0','-ar','48000','-ac','2','-f','f32le','-']),'<f4').reshape(-1,2).astype('f8')
def wave(p):
    sr,w=wavfile.read(p)
    if sr!=SR or w.dtype!=np.int16 or w.ndim!=2: raise ValueError(p)
    return w.astype('f8')/32768
def shape(u):
    u=np.clip(u,0,1)
    return u*u*(3-2*u)
def fade(x,attack=.007,release=.013):
    x=x.copy();a=ix(attack);b=ix(release)
    x[:a]*=shape(np.linspace(0,1,a));x[-b:]*=shape(np.linspace(1,0,b))
    return x
def tempo(x,dst):
    # Keep pitch and the natural formants. Feed silence on both sides to protect
    # consonants from latency and the end-of-stream buffer of the stretcher.
    if dst is None:return x
    n=ix(dst)
    speed=len(x)/n
    if abs(speed-1)<.004:return x
    pad=ix(.100)
    b=sp.check_output(['ffmpeg','-v','error','-nostdin','-f','f32le','-ar','48000','-ac','1','-i','-',
                    '-af',f'rubberband=tempo={speed:.9f}:pitch=1:formant=preserved:transients=mixed',
                    '-f','f32le','-'],input=np.pad(x,(pad,pad*2)).astype('<f4').tobytes())
    start=round(pad/speed)
    y=np.frombuffer(b,'<f4').astype('f8')[start:start+n]
    assert len(y)==n
    return y
def smooth(x,s):
    # Use a short three-pass moving average for a click-free dynamics envelope.
    n=ix(s)
    for _ in range(3):x=nd.uniform_filter1d(x,n,mode='nearest')
    return x
def level(x,target):
    x=dsp.sosfilt(dsp.butter(2,78,fs=SR,btype='highpass',output='sos'),x)
    rms=np.sqrt(np.maximum(0,smooth(x*x,.065)))
    ref=max(np.percentile(rms,70),.0002)
    # Moderate syllable dynamics, don't boost room tone in the gaps.
    env=np.clip((ref/(rms+1e-4))**.31,.56,1.42)
    gate=.20+.80*shape((rms-.0038*ref)/(.084*ref))
    x=x*smooth(env*gate,.019)
    return x*(10**(target/20)/np.std(x))
def add(track,t,x,g=1):
    track[ix(t):ix(t)+len(x)]+=g*x
def region(dst,t,record,a,b,target=-19,length=None,edge=.012):
    z=fade(record[sl(a,b)],.005,edge)
    s=tempo(z,length)
    x=fade(level(s,target),.004,.008)
    add(dst,t,x)
    return x
def reflect(y,a,b,amount):
    dry=dsp.sosfilt(dsp.butter(2,[300,4700],btype='bandpass',fs=SR,output='sos'),y[sl(a,b)],axis=0)
    for i,(dt,v) in enumerate(((.135,1),(.270,.39),(.405,.14))):
        add(y,a+dt,dry,amount*v*np.array([.44,1] if i%2==0 else [1,.44]))
def limit(voice,bed,until):
    end=ix(until)
    key=(voice+bed)[:end]
    peak=nd.maximum_filter1d(abs(key).max(axis=1),size=1777)
    gain=smooth(np.minimum(1,.838/np.maximum(peak,.001)),.010)
    voice[:end]*=gain[:,None]
def pcm(w):
    z=np.rint(32768*w)
    if z.min()<-32768 or z.max()>32767:raise ValueError('clipping')
    return z.astype(np.int32)
def emit(tag,y,k,mu,fx,ref,seconds):
    # Preserve the sample-exact music + effects stem, including the old mix fades.
    music=pcm(mu);background=pcm(ref);sfx=background-music
    assert np.max(abs(pcm(fx)-sfx))<=1
    ya=pcm(y);robot=pcm(k);master=ya+robot+background
    for lane,z in (('Yadviga',ya),('Kvant',robot),('Music',music),('FX',sfx),('ME',background),('Master',master)):
        assert z.shape==(seconds*SR,2) and z.max()<32767 and z.min()>-32768
        wavfile.write(OUT/f'{tag}_{lane}_V27_{seconds}s.wav',SR,z.astype('<i2'))
    print(tag,'peak',np.max(abs(master))/32768)
    return master

def before_stems():
    # Recover the previous music and time-aligned robot stem exactly. Keep the
    # first 46 s of the old voice out of all new mixes.
    with tempfile.TemporaryDirectory() as d:
        d=Path(d);(d/'intro').mkdir();(d/'evil').mkdir()
        sp.run([sys.executable,'-B',SRC/'V26/mix.py',SRC/'V26'],cwd=d,check=True)
        bed=wave(d/'ME.wav')
        k=wave(d/'Voice.wav'); k[:ix(54)]=0
    mu=np.zeros_like(bed); fx=np.zeros_like(bed)
    for ver,start,dur in ((4,0,20),(16,20,26),(20,54,20),(21,74,18),(24,92,22)):
        for lane,dest in (('A2',mu),('A3',fx)):
            src,=list((EDIT/f'V{ver:02}').glob(lane+'_*.wav'))
            dest[sl(start,start+dur)]=wave(src)
    fx[sl(50,54)]=wave(EDIT/'V18/A3_Call_V18_4s.wav')
    # Retain the V26 bed and its line interference and final-level automation.
    g=wave(SRC/'V17/Fx.wav')[sl(.05,1.56)]
    for a,b,v in ((42.78,.31,.26),(43.57,.51,.35),(44.46,1.42,.59)):
        seg=g[:ix(b)].copy()
        t=np.arange(len(seg))/SR
        seg*=(shape(t/.009)*shape((b-t)/.028))[:,None]
        add(fx,a,seg,v)
    raw=mu+fx
    # Recover the slow linked gain envelope from the approved quantized bed.
    for a,b in ((0,20),(20,46)):
        p=sl(a,b)
        energy=np.sum(raw[p]**2,axis=1)
        common=np.sum(raw[p]*bed[p],axis=1)
        gain=np.clip(nd.uniform_filter1d(common,97)/np.maximum(1.e-10,nd.uniform_filter1d(energy,97)),0,1)
        mu[p]*=gain[:,None]
    fx=bed-mu
    return k,mu,fx,bed

def first():
    r=decode(ROOT/'Sound/Звук.дорожка 1 видео.MP3').mean(axis=1)
    assert 114.15<len(r)/SR<114.26
    a=np.zeros(ix(114))
    # In, original start/end, RMS target in dBFS, optional output duration.
    cuts=[
        (.340,.315,2.745,-18.7,2.607),
        (3.650,3.797,4.644,-19.0,.924),
        (4.701,4.661,5.39,-18.9,None),
        (5.699,6.014,7.58,-19.2,1.704),
        (7.280,7.585,9.86,-18.9,2.370),
        (10.154,10.430,12.445,-18.6,2.262),
        (13.366,13.275,18.507,-18.7,None),
        (20.182,20.359,21.769,-19.6,1.522),
        (21.843,21.769,24.84,-19.2,None),
        (25.049,24.990,27.494,-19.0,None),
        (27.887,27.978,29.112,-19.3,1.295),
        (29.415,29.362,30.803,-19.4,1.161),
        (30.457,30.882,33.135,-19.1,2.661),
        (33.208,33.208,36.145,-19.0,2.441),
        (36.148,36.145,38.514,-18.5,2.470),
        (38.780,38.571,41.321,-18.6,2.594),
        (41.320,41.341,44.990,-18.3,3.032),
    ]
    for t,*args in cuts:region(a,t,r,*args)
    # The fault is a repeat of the live "пью" in "компьютеры", never a second
    # synthesized voice or a second bed from the submitted MP3.
    for t,d,v in ((18.900,.197,.77),(19.112,.133,.64),(19.270,.075,.53),(19.364,.064,.42)):
        add(a,t,fade(a[sl(18.06,18.06+d)],.005,.010),v)
    region(a,44.472,r,44.998,46.410,-18.4,None,.27)
    a[sl(44.472,44.671)]*=shape(np.linspace(0,1,ix(.199)))
    ya=np.repeat(a[:,None],2,axis=1)
    ya*=.956
    reflect(ya,20,45.54,.148)
    ya[sl(45.64,46)]*=shape(np.linspace(1,0,ix(.36)))[:,None]
    ya[ix(46):]=0
    k,mu,fx,bed=before_stems()
    limit(ya,bed,46)
    mix=emit('01',ya,k,mu,fx,bed,114)
    assert not mix[sl(46,50)].any()
    assert np.array_equal(mix[ix(50):],pcm(bed+k)[ix(50):])

def second():
    def prev(lane):return wave(EDIT/'V25'/f'{lane}_Final_V25_40s.wav')
    k,mu,fx,bed,y=map(prev,('Kvant','A2','A3','ME','Yadviga'))
    incoming=decode(ROOT/'Sound/Звуковая дорожка 2.MP3').mean(axis=1)
    assert 40.035<len(incoming)/SR<40.060
    # In this recording, music after the first line and Kvant were slipped
    # independently. Subtract the known stems at their own measured offsets.
    solo=incoming.copy()
    for stem,delay,level_ in ((bed,19602,.958),(k,5201,.962)):
        solo[delay:]-=level_*stem[:len(solo)-delay].mean(axis=1)
    a=np.zeros(ix(40))
    region(a,4.393,incoming,4.373,5.187,-18.8,.634)
    region(a,4.995,incoming,5.205,6.615,-18.3,1.142)
    # Skip a 60 ms remnant of the guide at 15.30 in the source.
    region(a,14.890,solo,15.376,16.620,-18.8,1.229)
    region(a,16.272,solo,16.635,17.883,-18.8,None,.045)
    region(a,20.316,solo,20.268,22.087,-18.9,1.906)
    region(a,22.247,solo,22.096,23.938,-18.6,1.722)
    region(a,23.915,solo,23.948,26.362,-18.9,2.596,.045)
    ya=np.repeat(a[:,None],2,axis=1)
    reflect(ya,4.20,6.20,.204)
    # The supplied "До скорых встреч!" is the existing duet. Take its two
    # isolated, uncompressed parts from V25 rather than importing it twice.
    ya[ix(38):]=y[ix(38):]
    limit(ya,bed+k,26.60)
    mix=emit('02',ya,k,mu,fx,bed,40)
    assert np.array_equal(mix[ix(26.68):],pcm(k+bed+y)[ix(26.68):])

if __name__=='__main__':
    first()
    second()
