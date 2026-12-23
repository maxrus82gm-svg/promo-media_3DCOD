"""Create sample-aligned stems, two identical cues and the face control track."""
from pathlib import Path
import numpy as np
from scipy import signal
from scipy.io import wavfile

src = Path(__file__).resolve().parent
rate = 48000
def frames(t):
    return round(rate*t)

def read(path, duration):
    r, a = wavfile.read(path)
    assert r == rate and a.shape == (frames(duration), 2)
    return a.astype('float64')/32768

def smooth(a, b, t):
    u = np.clip((t-a)/(b-a), 0, 1)
    return u*u*(3-2*u)

def save(name, track):
    assert np.max(abs(track)) < 1
    wavfile.write(name+'.wav', rate, np.rint(track*32767).astype('<i2'))

def read_fx(a, b, d=None):
    w = fx[frames(a):frames(b)].copy()
    if d is not None:
        w = signal.resample(w, frames(d))
    t = np.arange(len(w))/rate
    return w*(smooth(0,.009,t)*smooth(t[-1],t[-1]-.045,t))[:,None]

fx = read(src/'Fx.wav',9)
voice = read(src/'Kvant.wav',7.5)
score = read(src/'Score.wav',7.5)
y = read('tail.wav',4)
a1 = np.zeros((frames(19.5),2))
a2,a3 = np.zeros_like(a1),np.zeros_like(a1)

def paste(dst,t,w,gain=1):
    i = frames(t)
    dst[i:i+len(w)] += w*gain

# Measure the unprocessed recording at each frame. Coarticulation leads sound
# by a small fraction of a frame. Close lips on labials, round the vowels.
def peak(t,centres):
    return max(np.exp(-((t-c)/w)**2) for c,w in centres)
with open('mouth.txt','w') as f:
    for j in range(180):
        t = (j+.8)/24
        rms = np.sqrt(np.mean(voice[max(0,frames(t-.029)):frames(t+.029)]**2))
        amount = smooth(.003,.078,rms)**.55
        closed = peak(t,[(.87,.035),(1.52,.03),(2.19,.04),(3.87,.036),(4.065,.044),
                         (4.23,.035),(4.66,.042),(5.825,.034),(6.59,.046),(6.76,.026)])
        round_lip = peak(t,[(.77,.09),(2.65,.059),(3.81,.06),(4.13,.067),
                             (4.76,.075),(4.97,.065),(6.06,.066),(6.68,.066)])
        wide = peak(t,[(1.04,.077),(1.64,.095),(2.42,.08),(2.97,.081),
                         (3.63,.075),(4.57,.08),(5.18,.09),(6.37,.09)])
        print('%.4f %.4f %.4f'%(amount*(1-.96*closed),round_lip*amount,wide*amount),file=f)
# The tail of V16 is a single reference mix. Do not add its original stems twice.
tt = np.arange(len(y))/rate
paste(a1,0,y*(1-.17*smooth(.65,2.7,tt))[:,None])
g = read_fx(.05,1.56)
for at, clip, gain in ((.78,g[:frames(.31)],.26),(1.57,g[:frames(.51)],.35),(2.46,g[:frames(1.42)],.59)):
    paste(a3,at,clip*smooth(len(clip)/rate,len(clip)/rate-.028,np.arange(len(clip))/rate)[:,None],gain)
chime = read_fx(2.20,3.62,.91)
save('Ring',chime*.72)
for at in (8.42,9.95):
    paste(a3,at,chime,.72)
paste(a3,12,read_fx(4.32,5.34,.55),.77)
paste(a3,12,read_fx(.09,.46),.22)
# Clean male lead with a quiet, short, filtered metallic reflection.
t = np.arange(len(voice))/rate
lead = signal.sosfilt(signal.butter(2,72,fs=rate,btype='highpass',output='sos'),voice,axis=0)
lead *= (smooth(.39,.62,t)*smooth(7.35,7.07,t))[:,None]
refl = signal.sosfilt(signal.butter(2,[510,5350],fs=rate,btype='band',output='sos'),lead,axis=0)
for delay, gain in ((.009,.093),(.019,.068),(.029,.032)):
    k=frames(delay)
    lead[k:] += gain*refl[:-k]
lead = .83*np.tanh(3.59*lead)
paste(a1,12,lead)
duck = (1-.73*smooth(.4,.65,t))*(1+.73*smooth(5.47,5.55,t)*smooth(5.83,5.63,t))
battle = np.zeros_like(voice)
for start,off,stop,vol in [(0,6.42,8.60,1.6),(2.62,6.19,7.53,1.5),
                            (3.30,6.64,8.46,.95),(4.62,6.16,7.64,1.86),(5.49,6.56,8.47,1.2)]:
    paste(battle,start,read_fx(off,stop),vol)
paste(a3,12,battle*duck[:,None])
paste(a2,12,score*(.26*smooth(7.5,7.04,t))[:,None])
for name,track in [('A1_Voice_and_tail',a1),('A2_Score',a2),('A3_FX',a3),('ME_Kvant', (a2+a3)[frames(12):]),('Master',a1+a2+a3)]:
    print(name, 'peak', round(20*np.log10(np.max(abs(track))),2),'dBFS')
    save(name,track)
assert np.array_equal(a3[frames(8.42):frames(9.33)],a3[frames(9.95):frames(10.86)])
assert np.max(abs((a1+a2+a3)[frames(4):frames(8)]))==0
assert np.max(abs((a1+a2+a3)[frames(11):frames(12)]))==0
