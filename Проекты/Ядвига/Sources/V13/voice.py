"""V13. Keep the separate Irina guide in sync with the joints, independent of music and SFX."""
from pathlib import Path
import math, numpy as np
from scipy import signal,ndimage
from scipy.io import wavfile
from fractions import Fraction
ROOT=Path(__file__).resolve().parent
SR=48000
D=26
FPS=24
N=SR*D
t=np.arange(N)/SR
vox=np.zeros(N)
vis=[];words=[]
# First spoken onset and target out. Local changes in playback speed shape accents.
schedule=[(.25,1.745),(1.858,4.891),(5.032,7.757),(8.022,9.264),(9.407,10.209),
          (10.357,13.157),(13.279,15.884),(16.22,18.632),(18.811,21.357),(21.55,24.465)]
def put(i,begin,end,first=None,last=None):
 sr,y=wavfile.read(ROOT/f'irina/p{i:02}.wav')
 peaks=np.flatnonzero(abs(y)>130)
 events=(ROOT/f'irina/p{i:02}.tsv').read_text(encoding='utf8').splitlines()
 y=y.astype(float)/32768
 left=min(.106,peaks[0]/sr) if first is None else first
 right=peaks[-1]/sr if last is None else last
 # Preserve consonant attacks. Shape the last syllables independently.
 ratio=(right-left)/(end-begin)
 leftpad=min(.055,left/ratio)
 rightpad=min(.061,(len(y)/sr-right)/ratio)
 start=round((begin-leftpad)*SR);stop=round((end+rightpad)*SR)
 tt=np.arange(start,stop)/SR
 u=np.clip((tt-begin)/(end-begin),0.,1.)
 off=.015*np.sin(np.pi*u)+.007*np.sin(2*np.pi*u+.4)*np.sin(np.pi*u)
 if i==0:off=.036*np.sin(np.pi*u)
 if i in (7,8,9):off=.024*np.sin(np.pi*u)-.009*np.sin(2*np.pi*u)
 if i>=10:off=.037*np.sin(np.pi*u)
 clock=left+(tt-begin)*ratio+(right-left)*off
 x=np.interp(clock*sr,np.arange(len(y)),y)
 x=signal.sosfilt(signal.butter(2,87,fs=SR,btype='highpass',output='sos'),x)
 x+=.15*signal.sosfilt(signal.butter(2,(130,430),fs=SR,btype='bandpass',output='sos'),x)
 x+=.08*signal.sosfilt(signal.butter(2,(2100,5800),fs=SR,btype='bandpass',output='sos'),x)
 rms=np.sqrt(np.maximum(1e-8,ndimage.uniform_filter1d(x*x,round(.036*SR))))
 loud=[.089,.097,.107,.112,.113,.108,.129,.116,.121,.128,.128,.142,.148][i]
 x*=loud/np.percentile(rms,85)
 env=np.sqrt(np.maximum(1e-8,ndimage.uniform_filter1d(x*x,round(.054*SR))))
 x=x/np.maximum(1.,env/.137)**.55
 x*=np.clip((tt-tt[0])/.01,0,1)*np.clip((tt[-1]-tt)/.021,0,1)
 vox[start:stop]+=x
 if i>=10:return
 def when(a):return np.interp(a,clock,tt)
 vs=[q.split() for q in events if q.startswith('v ')]
 for j,(_,pos,dt,k) in enumerate(vs):
  if k=='0':continue
  a=int(pos)*16/sr;b=a+int(dt)/1000
  if j>0 and vs[j-1][1]==pos:a+=.5*int(dt)/1000
  if j+1<len(vs) and vs[j+1][1]==pos:b-=.5*int(dt)/1000
  vis.append((when(a),when(b),int(k)))
 for q in events:
  if q.startswith('w '):
   p=q.split();words.append((when(int(p[1])*16/sr),p[2]))
for i,(start,end) in enumerate(schedule):put(i,start,end)
put(10,24.65,24.923)
put(11,24.951,25.235,.286,.511)
put(12,25.247,25.647,1.243,1.625)
# Keep the original animation cue for the second syllable; use the isolated
# slower middle take in the mix to keep all three breaths distinct.
cue_track=vox.copy()
# Recombine overlaps exactly, including the adjacent syllable tails.
vox[round(24.56*SR):]=0
put(10,24.65,24.923)
put(12,24.951,25.235,.663,.975)
put(12,25.247,25.647,1.243,1.625)
for u in [24.65,24.951,25.247]:words.append((u,'Ха!'))
# Mouth opening, width, rounding, lower lip tuck and smile.
targets={1:(.79,.88,.12,0,.42),2:(1.19,.97,.05,0,.58),3:(1.06,.68,.89,0,.25),
4:(.80,1.03,0,0,.78),6:(.44,1.04,0,0,.84),7:(.61,.55,1,0,.15),12:(.6,.84,.08,0,.35),
13:(.48,.88,.1,0,.4),14:(.42,.93,0,0,.54),15:(.235,.99,0,0,.43),16:(.31,.73,.61,0,.28),
18:(.195,.88,0,.96,.38),19:(.33,.92,.02,0,.57),20:(.48,.89,.09,0,.47),21:(.01,.84,.03,0,.47)}
def bell(time,c,w):return math.exp(-((time-c)/w)**2)
def frame(now):
 # The lips form the next sound slightly before its acoustic onset.
 at=now+.028
 smile=.13+.65*bell(now,1.68,.45)+.65*bell(now,7.64,1.2)+.30*bell(now,12,.42)+.65*bell(now,24.9,1.86)
 neutral=[.019,.88+.13*smile,.04,0,smile]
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
 idx=round(now*SR);x=cue_track[max(idx-1440,0):idx+2304];amp=np.clip(np.sqrt(np.mean(x*x))/.113,0,1.28)
 res[0]*=.84+.18*amp;res[0]*=1-.94*min(1.,1.48*closing)
 if closing>.46:res[0]=.001
 res[4]=.51*res[4]+.49*smile
 if now>=24.55:
  res[0]=.07+max(bell(now,v,w) for v,w in [(24.81,.092),(25.105,.105),(25.415,.149)])*1.13
  res[4]=1;res[1]=1.16;res[2]=0
 return [*res,amp]

def main():
 np.savetxt(ROOT/'controls.dat',np.array([frame((f+.4)/FPS) for f in range(D*FPS)]),fmt='%.6f')
 (ROOT/'words.txt').write_text(''.join(f'{s:6.3f}  {w}\n' for s,w in words),encoding='utf-8')
 wavfile.write(ROOT/'guide.wav',SR,np.int16(.91*np.tanh(vox*1.96)*32767))
if __name__=='__main__':main()
