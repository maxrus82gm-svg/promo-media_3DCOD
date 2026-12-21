"""Generate the audio mix, captions and facial controls from the local SAPI recordings."""
import math
from pathlib import Path
from fractions import Fraction
import numpy as np
from scipy import signal, ndimage
from scipy.io import wavfile
ROOT=Path(__file__).absolute().parent
SR=48000
FPS=24
D=20
starts=[.30,3.73,5.70,10.17,12.98]
t=np.arange(SR*D)/SR
vox=np.zeros(len(t))
vis=[]
words=[]
# System.Speech on this computer mapped a 22.05kHz frame index to the 16kHz event clock.
for i,start in enumerate(starts):
 rate,x=wavfile.read(ROOT/f'p{i}.wav')
 x=x.astype(float)/32768
 events=(ROOT/f'p{i}.tsv').read_text(encoding='utf8').splitlines()
 V=[z.split(' ') for z in events if z.startswith('v ')]
 fac=16/rate
 assert abs(int(V[-1][1])*fac+int(V[-1][2])/1000-len(x)/rate)<.01
 for j,(_,p,dt,k) in enumerate(V):
  if k=='0':continue
  a=start+int(p)*fac;b=a+float(dt)/1000
  if j+1<len(V) and V[j+1][1]==p: b-=.5*float(dt)/1000
  if j>0 and V[j-1][1]==p: a+=.5*float(dt)/1000
  vis.append((a,b,int(k)))
 for l in events:
  if l.startswith('w '):
   seg=l.split(' '); words.append((start+int(seg[1])*fac,seg[4]))
 frac=Fraction(SR,rate)
 x=signal.resample_poly(x,frac.numerator,frac.denominator)
 # Slight warmth, high pass, gentle presence, no timing or pitch shift.
 x=signal.sosfilt(signal.butter(2,88,fs=SR,btype='highpass',output='sos'),x)
 x+=.12*signal.sosfilt(signal.butter(2,(160,650),fs=SR,btype='bandpass',output='sos'),x)
 x+=.05*signal.sosfilt(signal.butter(2,(2000,4500),fs=SR,btype='bandpass',output='sos'),x)
 rms=np.sqrt(np.maximum(1e-9,ndimage.uniform_filter1d(x*x,round(.046*SR))))
 x=x*(.105/np.percentile(rms,87.5))**.85
 comp=np.sqrt(np.maximum(1e-9,ndimage.uniform_filter1d(x*x,round(.069*SR))))
 x=x/np.maximum(1,comp/.118)**.49
 x[:400]*=np.linspace(0,1,400);x[-400:]*=np.linspace(1,0,400)
 st=round(start*SR);vox[st:st+len(x)]+=x
# Mouth opening, width, rounding, lower lip tuck and smile.
targets={1:(.79,.88,.12,0,.42),2:(1.19,.97,.05,0,.58),3:(1.06,.68,.89,0,.25),
4:(.80,1.03,0,0,.78),6:(.44,1.04,0,0,.84),7:(.61,.55,1,0,.15),12:(.6,.84,.08,0,.35),
13:(.48,.88,.1,0,.4),14:(.42,.93,0,0,.54),15:(.235,.99,0,0,.43),16:(.31,.73,.61,0,.28),
18:(.195,.88,0,.96,.38),19:(.33,.92,.02,0,.57),20:(.48,.89,.09,0,.47),21:(.01,.84,.03,0,.47)}
def bell(time,c,w):return math.exp(-((time-c)/w)**2)
def frame(now):
 # The lips form the next sound slightly before its acoustic onset.
 at=now+.041
 idle=sum(bell(now,c,w) for c,w in [(1.36,.16),(3.45,.33),(5.44,.34),(10.12,.25),(12.65,.39)])
 neutral=[.062+.23*idle,.92+.067*idle,0,0,.70+.26*idle]
 if at>18.76:neutral=[.085,.79,.04,0,.06]
 wsum=0;total=np.zeros(5);closing=0
 for a,b,k in vis:
  if at<a-.17 or at>b+.17:continue
  mid=(a+b)/2
  weight=bell(at,mid,max(.052,(b-a)*.61))
  if k==21:
   closing=max(closing,bell(at,mid,max(.039,.46*(b-a))))
   weight*=1.32
  total+=np.array(targets[k])*weight;wsum+=weight
 base=max(.0001,.49-wsum)**1.03
 res=(total+base*np.array(neutral))/(base+wsum)
 idx=round(now*SR);x=vox[max(idx-1440,0):idx+2304];amp=np.clip(np.sqrt(np.mean(x*x))/.113,0,1.28)
 res[0]*=.84+.18*amp;res[0]*=1-.94*min(1.,1.48*closing)
 if closing>.46:res[0]=.001
 return [*res,amp]
np.savetxt(ROOT/'controls.dat',np.array([frame((f+.42)/FPS) for f in range(D*FPS)]),fmt='%.5f')
(ROOT/'words.txt').write_text(''.join(f'{s:6.3f}  {w}\n' for s,w in words),encoding='utf-8')
def save(file,x):
 wavfile.write(ROOT/file,SR,np.int16(np.clip(x,-.999,.999)*32767))
save('Yadviga_voice.wav',.86*vox/np.max(np.abs(vox)))
bed=np.zeros((len(t),2))
def tone(at,key,level,decay,pan=0.,attack=.014,kind='glass'):
 start=round(at*SR);tt=t[:min(int((decay*5+.08)*SR),len(t)-start)]
 ph=2*np.pi*440*2**((key-69)/12)*tt
 env=level*(1-np.exp(-tt/attack))*np.exp(-tt/decay)
 if kind=='glass':y=env*(np.sin(ph+.13*np.sin(ph*2.006)*np.exp(-4*tt))+.22*np.sin(2.001*ph)*np.exp(-tt*4)+.055*np.sin(3.996*ph)*np.exp(-tt*6))
 else:y=env*(.61*np.sin(ph)+.39*np.sin(1.002*ph+.1)+.17*np.sin(ph*2.0+.21*np.cos(tt*3.6)))
 bed[start:start+len(tt)]+=y[:,None]*np.sqrt([1.-pan,1.+pan])
for k,(start,notes) in enumerate([(0,[50,57,64,66]),(3.46,[47,54,61,66]),(5.50,[43,50,59,62]),(7.57,[45,52,59,61]),(10.,[50,57,64,66]),(12.66,[47,54,61,62]),(15.48,[43,50,57,62]),(17.40,[45,52,59,64])]):
 for j,key in enumerate(notes):tone(start+j*.058,key,.016-.0015*j,1.95,.55*np.sin(j*3.8+k),.24,'pad')
 for j,key in enumerate([notes[2]+12,notes[3]+12,notes[1]+12]):tone(start+[.17,.46,1.17][j],key,.012-.002*j,.62,.46*(-1)**j)
for tm,key,lvl,pn in [(.03,78,.048,-.26),(.15,81,.039,.36),(1.33,88,.016,.5),(3.48,85,.028,-.12),(3.68,81,.018,.27),(4.65,78,.023,.3),(5.54,83,.024,-.3),(5.7,88,.018,-.6),(9.997,86,.028,.41),(10.19,90,.013,-.41),(12.69,83,.021,-.2),(13,81,.013,.48),(16.03,78,.023,-.46),(16.14,81,.017,.23)]:
 tone(tm,key,lvl,.53,pn,.005)
rng=np.random.default_rng(14)
def smooth(arr):
 q=np.clip(arr,0,1);return (3-2*q)*q*q
bed*=smooth((18.92-t)/.64)[:,None]
for ch in range(2):
 wind=signal.sosfilt(signal.butter(2,(220,2200),fs=SR,btype='bandpass',output='sos'),rng.normal(size=len(t)))
 for tm in [3.5,5.55,10.05,12.84,15.87]:bed[:,ch]+=wind*.024*np.exp(-((t-tm)/.12)**2)
for delay,pan,amp in [(.094,-.9,.095),(.149,.75,.067),(.22,-.3,.044),(.313,.33,.033)]:
 p=round(delay*SR);bed[p:]+=bed[:-p,:]*np.array([amp*(1.-pan),amp*(1.+pan)])
mix=bed.copy()
for c in range(2):
 mix[:,c]+=vox
 for d,g in zip([.026,.039,.073,.131],[.046,.029,.027,.014]):
  j=round(SR*(d+.004*c));mix[j:,c]+=vox[:-j]*g
# Echo the fault after the complete last word. Keep the separate voice file clean.
for n,(at,src,dur,lvl) in enumerate([(18.90,18.20,.197,.67),(19.112,18.225,.133,.54),(19.27,18.290,.075,.47),(19.364,18.29,.064,.40)]):
 p=round(at*SR);k=int(dur*SR);z=vox[round(src*SR):round(src*SR)+k]
 z=z*signal.windows.tukey(k,.105)*lvl
 mix[p:p+k]+=z[:,None]*np.array([1.07,.85] if n%2 else [.83,1.04])
before_fx=mix.copy()
for at,dt,freq in [(18.853,.053,2100),(19.081,.031,820),(19.28,.05,1190),(19.44,.112,530)]:
 p=round(at*SR);k=round(dt*SR);tt=t[:k];amp=signal.windows.tukey(k,.19)
 z=(.015*np.sign(np.sin(tt*freq*2*np.pi))+.013*rng.normal(size=k))*amp
 mix[p:p+k]+=z[:,None]
u=t-19.45;mix+=((.118*np.sin(2*np.pi*(107*u-78*u**2))+.032*np.sin(2*np.pi*(465*u-261*u**2)))*np.exp(-6*np.maximum(u,0))*smooth(u/.011))[:,None]
electronic=mix-before_fx
mix=mix*smooth(t/.014)[:,None]*smooth((D-t)/.133)[:,None]
mix=.93*np.tanh(1.67*mix)
save('mix.wav',mix)
# Preserve the original stereo master exactly. Removing the guide also removes
# all voice echoes and their contribution to the soft limiter.
def limit(x):
 return .93*np.tanh(1.67*x*smooth(t/.014)[:,None]*smooth((D-t)/.133)[:,None])
stems=ROOT/'Resolve_V04'
stems.mkdir(exist_ok=True)
instrumental=limit(bed+electronic)
def pcm(x):
 return np.int32(np.clip(x,-.999,.999)*32767)
music=pcm(limit(bed))
fx=pcm(instrumental)-music
speech=pcm(mix)-pcm(instrumental)
for name,data in [('A1_V04_Irina_echo',speech),('A2_V04_Music',music),('A3_V04_Glitch',fx)]:
 assert np.abs(data).max()<32768
 wavfile.write(stems/(name+'.wav'),SR,data.astype(np.int16))
assert np.array_equal(speech+music+fx,pcm(mix))
print('Duration',D,'s. Visemes',len(vis),'peak',round(20*np.log10(np.max(abs(mix))),1))
