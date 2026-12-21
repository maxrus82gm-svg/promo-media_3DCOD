"""Build the Jennifer version in parallel with the archived guide mix.
Nothing from the old voice recording is copied to the new audio buses."""
from pathlib import Path
import numpy as np
from scipy import signal
from scipy.io import wavfile
from delivery import performance,save
ROOT=Path(__file__).resolve().parent
SR=48000
D=20
t=np.arange(SR*D)/SR
vox=performance()
save('Jennifer_acting.wav',vox)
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

# Keep the voice, music, electronic effects and all voice-dependent echoes separate.
voice=np.column_stack([vox,vox])
echo=np.zeros_like(bed)
fx=np.zeros_like(bed)
for c in range(2):
    for d,g in zip([.026,.039,.073,.131],[.039,.026,.022,.012]):
        j=round(SR*(d+.004*c));echo[j:,c]+=vox[:-j]*g
# Echo the fault after the complete last word. Keep the separate voice file clean.
for n,(at,src,dur,lvl) in enumerate([(18.90,18.20,.197,.67),(19.112,18.225,.133,.54),(19.27,18.290,.075,.47),(19.364,18.29,.064,.40)]):
 p=round(at*SR);k=int(dur*SR);z=vox[round(src*SR):round(src*SR)+k]
 z=z*signal.windows.tukey(k,.105)*lvl
 echo[p:p+k]+=z[:,None]*np.array([1.07,.85] if n%2 else [.83,1.04])
for at,dt,freq in [(18.853,.053,2100),(19.081,.031,820),(19.28,.05,1190),(19.44,.112,530)]:
 p=round(at*SR);k=round(dt*SR);tt=t[:k];amp=signal.windows.tukey(k,.19)
 z=(.015*np.sign(np.sin(tt*freq*2*np.pi))+.013*rng.normal(size=k))*amp
 fx[p:p+k]+=z[:,None]
u=t-19.45;fx+=((.118*np.sin(2*np.pi*(107*u-78*u**2))+.032*np.sin(2*np.pi*(465*u-261*u**2)))*np.exp(-6*np.maximum(u,0))*smooth(u/.011))[:,None]

# No previous programme audio. All four tracks can be summed at unity.
fade=smooth(t/.014)[:,None]*smooth((D-t)/.133)[:,None]
layers=[voice,bed*.90,fx*.91,echo]
gain=min(1.88,.86/np.max(abs(sum(layers))))
stems=[z*gain*fade for z in layers]
folder=ROOT/'Resolve'
folder.mkdir(exist_ok=True)
paths=['01_Jennifer','02_Music','03_Digital_FX','04_Jennifer_echo']
for f,x in zip(paths,stems):
    wavfile.write(folder/(f+'.wav'),SR,x.astype(np.float32))
master=sum(stems)
save('Jennifer_mix.wav',master)
print('duration',len(master)/SR,'peak',20*np.log10(abs(master).max()),'dBFS','bus gain',round(gain,4))
