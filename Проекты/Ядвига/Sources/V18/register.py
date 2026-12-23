"""Offline register and inflection editing for the recorded dialogue. PCM mono, 48 kHz."""
import ctypes as c
from scipy.io import wavfile
from scipy import signal
import numpy as np
def pitch_audio(x, pitch_by_t, formant=.82,rate=48000):
    lib=c.CDLL('librubberband.so.2')
    ptr=c.c_void_p
    uint=c.c_uint
    audio=c.POINTER(c.POINTER(c.c_float))
    def fn(name,result,*args):
        f=getattr(lib,'rubberband_'+name)
        f.argtypes=list(args);f.restype=result
        return f
    make=fn('new',ptr,uint,uint,c.c_int,c.c_double,c.c_double)
    delete=fn('delete',None,ptr)
    finer=fn('get_engine_version',c.c_int,ptr)
    pad=fn('get_preferred_start_pad',uint,ptr)
    delay=fn('get_start_delay',uint,ptr)
    size=fn('set_max_process_size',None,ptr,uint)
    setform=fn('set_formant_scale',None,ptr,c.c_double)
    setpitch=fn('set_pitch_scale',None,ptr,c.c_double)
    process=fn('process',None,ptr,audio,uint,c.c_int)
    available=fn('available',c.c_int,ptr)
    retrieve=fn('retrieve',uint,ptr,audio,uint)
    flags=0x20000000|0x00010000|0x04000000|1|0x01000000
    h=make(rate,1,flags,1.,pitch_by_t(0))
    if not h:raise RuntimeError("Rubber Band init failed")
    try:
        assert finer(h)==3
        chunk=240
        size(h,chunk)
        setform(h,formant)
        p,lat=pad(h),delay(h)
        xp=np.ascontiguousarray(np.pad(x,(p,round(.25*rate))),np.float32)
        dst=np.empty(16384,np.float32)
        result=[]
        addr=lambda a:(c.POINTER(c.c_float)*1)(a.ctypes.data_as(c.POINTER(c.c_float)))
        for i in range(0,len(xp),chunk):
            y=xp[i:i+chunk]
            setpitch(h,pitch_by_t((i-p+.5*len(y))/rate))
            process(h,addr(y),len(y),int(i+len(y)==len(xp)))
            while (n:=available(h))>0:
                got=retrieve(h,addr(dst),min(n,len(dst)))
                if got<=0:raise RuntimeError('empty')
                result.append(dst[:got].copy())
        return np.concatenate(result)[lat:lat+len(x)].astype('float64')
    finally:
        delete(h)

from scipy.ndimage import gaussian_filter1d, median_filter, uniform_filter1d

def smooth(a,b,t):
    u=np.clip((t-a)/(b-a),0.,1.)
    return u*u*(3.-2.*u)

def track(x,sr,low=100.,high=490.):
    """Short-time correlation peaks, corrected for the analysis window."""
    fs=12000
    y=signal.resample_poly(x,fs,sr)
    half=312 if low>95 else 396
    w=np.hanning(half*2)
    lmin,lmax=int(fs/high),int(fs/low)
    def ac(z):
        return np.fft.irfft(abs(np.fft.rfft(z,2048))**2)[:lmax+3]
    win=ac(w);win/=win[0]
    stamps=np.arange(half,len(y)-half,60)
    measured=np.zeros(len(stamps));quality=measured.copy()
    for i,pos in enumerate(stamps):
        part=y[pos-half:pos+half]
        level=part.std()
        if level<.0018:continue
        spec=ac((part-part.mean())*w)
        r=spec/spec[0]/win
        peaks=signal.find_peaks(r)[0]
        peaks=peaks[(peaks>=lmin)&(peaks<=lmax)]
        if len(peaks)==0:continue
        k=peaks[np.argmax(r[peaks]-.09*np.log2(peaks/lmin))]
        if r[k]<.37:continue
        offset=.5*(r[k-1]-r[k+1])/(r[k-1]-2*r[k]+r[k+1])
        measured[i]=fs/(k+offset)
        quality[i]=smooth(.39,.78,r[k])*smooth(.0018,.010,level)
    indices=quality>.28
    logf=np.interp(stamps,stamps[indices],np.log(measured[indices]))
    logf=median_filter(logf,5)
    return stamps/fs,np.exp(gaussian_filter1d(logf,1.7)),gaussian_filter1d(quality,1.8)

def color_match(x,y,sr,ts,voiced):
    # The shifted track carries pitch. Keep original consonants and restore
    # detail in vowels by following the resonance envelope of the recording.
    def spectrum(z):
        return signal.stft(z,fs=sr,nperseg=1920,noverlap=1680,nfft=2048)
    f,t,a=spectrum(x)
    _,_,b=spectrum(y)
    v=np.interp(t,ts,voiced)
    def envelope(z):
        mag=gaussian_filter1d(abs(z),8.2,axis=0)
        return gaussian_filter1d(mag,2.0,axis=1)
    e0,e1=envelope(a),envelope(b)
    target=np.zeros_like(e0)
    for j in range(len(t)):
        target[:,j]=np.interp(f/.827,f,e0[:,j])
    gain=np.clip((target+3e-5)/(e1+3e-5),.53,3.35)
    gain=gaussian_filter1d(gain,2.3,axis=1)
    b*=gain**.8
    # Preserve the noise portion of the Russian fricatives. The original
    # fundamental is fully removed on voiced parts of the line.
    high=smooth(3950.,6900.,f)[:,None]
    u=smooth(.065,.67,v)[None,:]*(1-.88*high)
    blend=b*np.sqrt(u)+a*np.sqrt(1-u)
    _,z=signal.istft(blend,fs=sr,nperseg=1920,noverlap=1680,nfft=2048)
    return z[:len(x)]

def contour(ts,f0):
    # The greeting is controlled. Emphasize the name and build tension
    # around the glance at the tower, then lean in on the request.
    knots=[(0,111),(.62,111),(.8,119),(1.1,113),(1.29,109),(1.62,124),(1.9,107),
           (2.18,108),(2.4,105),(2.63,103),(2.86,122),(3.12,105),
           (3.49,116),(3.75,122),(3.93,107),(4.17,114),(4.41,111),(4.73,123),
           (5.04,115),(5.27,120),(5.43,139),(5.68,131),
           (5.83,137),(6.08,127),(6.35,143),(6.5,134),(6.68,118),(6.97,109),(7.49,109)]
    base=np.interp(ts,*zip(*knots))
    target=np.clip(base*(f0/236.)**.42,89,158)
    ratio=np.clip(target/f0,.32,.76)
    return np.exp(gaussian_filter1d(np.log(ratio),3.25))

def process_voice(x,sr):
    t=np.arange(len(x))/sr
    ts,f,v=track(x,sr)
    scale=contour(ts,f)
    moved=pitch_audio(x,lambda t:np.interp(t,ts,scale),.83,sr)
    voice=color_match(x,moved,sr,ts,v)
    def level(a):
        return np.sqrt(np.maximum(1.e-8,uniform_filter1d(a*a,3120)))
    gain=np.clip(level(x)/level(voice),.49,1.9)
    voice*=uniform_filter1d(gain,1600)
    # Tighten the first line, let the last words carry a little more weight.
    db=np.interp(t,[0,.6,1.35,1.9,2.2,2.69,2.98,3.18,3.64,4.18,4.6,5.1,5.41,5.7,5.87,6.09,6.33,6.5,6.76,7.1],
                   [-.5,-.5,-1,-.5,-.9,-1,.2,-1,-.4,.45,.1,.45,-1.5,0,.6,1.2,2.35,1.25,1.45,.35])
    voice=signal.sosfilt(signal.butter(2,68,fs=sr,btype='highpass',output='sos'),voice)
    voice*=10**(db/20)*smooth(.42,.608,t)*smooth(7.35,7.08,t)
    # Restore presence on small speakers after lowering the vocal resonances.
    middle=signal.sosfiltfilt(signal.butter(2,[560,3680],fs=sr,btype='bandpass',output='sos'),voice)
    voice+=.405*middle
    # Short filtered reflections identify the communicator, with an intact
    # centre channel and no second line or pitch-shifted double.
    refl=signal.sosfilt(signal.butter(2,[490,5000],fs=sr,btype='bandpass',output='sos'),voice)
    for delay,g in ((.009,.082),(.019,.047),(.029,.024)):
        k=round(delay*sr)
        voice[k:]+=g*refl[:-k]
    return .82*np.tanh(voice*3.75)
