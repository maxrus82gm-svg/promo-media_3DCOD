"""Only recorded Jennifer audio enters the new speech and echo buses.
The first greeting is a warmed-up pickup. The 5 original timing tables are
unchanged. All tuning preserves the length of each word and pause."""
from pathlib import Path
from scipy.io import wavfile
from scipy import signal, ndimage
import numpy as np
DIR = Path(__file__).resolve().parent/'Audio'
FS=48000
def load(name):
    rate,x=wavfile.read(DIR/name)
    assert rate==FS and x.ndim==1
    return x.astype(np.float64)/32768.
def save(name,x):
    assert abs(x).max()<1.
    wavfile.write(DIR/name,FS,np.rint(x*32767).astype(np.int16))
def ease(x):
    x=np.clip(x,0,1)
    return x*x*(3-2*x)
def arc(t,c,w):return np.exp(-((t-c)/w)**2)
def raw_take():
    # Offsets include the preroll of the file player.
    main=load('Jennifer_take.wav')
    pick=load('Jennifer_pickup.wav')
    head=round(.517*FS)
    y=main[head:head+20*FS].copy()
    p=round((1.930+.517)*FS)
    split=round(1.43*FS)
    y[:split]=pick[p:p+split]
    t=np.arange(y.size)/FS
    gate=np.zeros(len(y))
    for a,b in [(.30,1.425),(1.46,3.54),(3.73,5.53),(5.70,10.085),(10.17,12.76),(12.98,18.847)]:
        gate+=ease((t-a)/.048)*ease((b-t)/.037)
    return y*gate
def contour(x):
    # Short voiced regions get a pitch-synchronous performance pass.
    # Leave consonants and silence alone. Reposition glottal pulses, never
    # the boundaries of syllables. Local 3-period windows retain formants.
    y=x.copy()
    hop=192
    anchors=np.arange(960,len(x)-960,hop)
    periods=[];confidence=[]
    z=signal.sosfiltfilt(signal.butter(2,(115,2600),fs=FS,btype="bandpass",output="sos"),x)
    for i in anchors:
        buf=z[i-720:i+720]
        if np.sum(buf*buf)<.028:
            confidence.append(0);periods.append(205);continue
        cor=signal.correlate(buf,buf,method='fft')[len(buf)-1:]
        sq=np.cumsum(np.r_[0,buf*buf])
        v=np.arange(142,322)
        q=cor[v]/np.maximum(1e-12,np.sqrt((sq[-1]-sq[v])*sq[-v-1]))
        best=np.argmax(q-.00014*v)
        confidence.append(q[best]);periods.append(v[best])
    periods=ndimage.median_filter(np.array(periods),5)
    fit=ndimage.uniform_filter1d(np.array(confidence),size=3)>.60
    fit=ndimage.binary_closing(fit,np.ones(4))
    segments=ndimage.find_objects(ndimage.label(fit)[0])
    strength=np.zeros(len(x))
    audio=np.zeros(len(x))
    for (sl,) in segments:
        if sl.stop-sl.start<11:continue
        t0=anchors[sl.start];t1=anchors[sl.stop-1]
        def length(i):
            j=int(round((i-anchors[0])/hop))
            return periods[np.clip(j,sl.start,sl.stop-1)]
        marks=[int(t0+np.argmax(z[t0:t0+length(t0)]))]
        while marks[-1]<t1+360:
            i=marks[-1];per=length(i)
            taps=np.arange(i+int(.84*per),i+int(1.17*per))
            score=z[taps]-.12*max(1e-6,np.max(z[taps]))*((taps-i-per)/(per*.175))**2
            marks.append(int(taps[np.argmax(score)]))
        marks=np.array(marks)
        at=float(marks[0]);tail=marks[-2]
        while at<tail:
            j=int(np.searchsorted(marks,at))
            idx=j if j==0 or marks[j]-at<at-marks[j-1] else j-1
            i=marks[idx];p=length(i)
            h=round(p*1.11)
            t=round(at)
            w=np.hanning(2*h+1)
            strength[t-h:t+h+1]+=w
            audio[t-h:t+h+1]+=w*x[i-h:i+h+1]
            # Adjust each inter-pulse interval with the local script.
            period=np.median(np.diff(marks[max(idx-2,0):idx+4]))
            at+=period*2**(-prosody(t/FS)/12)
        a=marks[0];b=tail
        n=np.arange(a,b);f=ease((n-a)/670)*ease((b-n)/780)
        y[n]+=f*(audio[n]/np.maximum(.1,strength[n])-y[n])
    return y
# Phrase-level direction in semitones. Keep the voice light while she greets
# the room, relax at the ends of phrases and let the final assurance trail off.
beats=[(.605,.184,.69),(.84,.10,-.34),(1.025,.15,1.30),(1.24,.10,.40),
       (1.78,.18,.34),(2.01,.15,.89),(2.60,.19,.70),(3.14,.17,-.46),
       (3.97,.16,.46),(4.47,.17,-.36),(4.72,.12,.62),(4.985,.151,1.63),(5.25,.13,-.44),
       (5.87,.17,.95),(6.30,.19,.81),(6.65,.13,-.39),(6.97,.19,1.12),
       (7.63,.18,.22),(8.25,.17,1.27),(8.96,.15,.88),(9.33,.15,.73),(9.71,.19,-.54),
       (10.34,.19,.36),(10.56,.15,1.08),(11.08,.22,1.50),(11.49,.16,-.21),(11.89,.20,.92),(12.35,.20,-.69),
       (13.34,.22,.70),(13.86,.24,-.10),(14.07,.13,.92),(14.51,.14,.68),(15.25,.16,.91),(15.62,.16,-.35),
       (16.02,.20,.40),(16.45,.20,.71),(17.11,.18,.88),(17.60,.19,1.04),(18.30,.18,.75),(18.60,.17,-.54)]
def prosody(t):
    return sum(w*np.exp(-((t-c)/d)**2) for c,d,w in beats if abs(t-c)<d*3.5)
def performance():
    x=raw_take()
    save('Jennifer_aligned.wav',x)
    y=contour(x)
    t=np.arange(x.size)/FS
    def band(lo,hi):
        return signal.sosfiltfilt(signal.butter(2,(lo,hi),fs=FS,btype='bandpass',output='sos'),y)
    y=signal.sosfiltfilt(signal.butter(2,105,fs=FS,btype='highpass',output='sos'),y)
    y+=.13*band(170,460)-.115*band(920,1650)+.11*band(2900,5350)+.075*band(6000,8600)
    amp=np.sqrt(np.maximum(1e-9,ndimage.uniform_filter1d(y*y,round(.064*FS))))
    y/=np.maximum(1,amp/.086)**.28
    accents=sum(w*arc(t,c,d) for c,d,w in [(.52,.20,.051),(.99,.16,.12),(2.55,.18,.06),(4.99,.20,.136),
           (6.97,.24,.09),(8.23,.25,.114),(9.35,.19,.085),(10.52,.19,.06),(11.14,.24,.132),
           (11.84,.23,.075),(14.1,.20,.05),(15.29,.22,.07),(17.15,.19,.09),(18.30,.17,.12)])
    y*=1+accents
    gain=.094/np.percentile(np.sqrt(np.maximum(1e-9,ndimage.uniform_filter1d(y*y,round(.045*FS)))),86)
    return y*min(gain,.65/np.max(abs(y)))
if __name__=='__main__':save('Jennifer_acting.wav',performance())
