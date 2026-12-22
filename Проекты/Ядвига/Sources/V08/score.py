"""Electronic underscore, point effects and guide. No network or downloaded samples."""
from pathlib import Path
import numpy as np
from scipy import signal,ndimage
from scipy.io import wavfile
import subprocess
from voice import SR,D,N,t,vox,ROOT
def sat(x):return np.clip(x,0,1)
def bell(x):return np.exp(-x*x)
def ee(a,b):
 u=sat((t-a)/(b-a));return u*u*(3-2*u)
rng=np.random.default_rng(557)
pi=np.pi;tw=2*pi
out=ROOT/'rendered'
edit=out/'Resolve';edit.mkdir(parents=True,exist_ok=True)
music=np.zeros((N,2));fx=np.zeros_like(music)
def panadd(dest,at,y,pan=0):
 st=round(at*SR);n=min(len(y),N-st)
 if n>0:dest[st:st+n]+=y[:n,None]*np.sqrt([1-pan,1+pan])
def band(x,f):return signal.sosfilt(signal.butter(2,f,fs=SR,btype='bandpass',output='sos'),x)
def short(n):return np.arange(int(n*SR))/SR
def synth(at,note,lev,decay,pan=0,kind='pluck',rise=.003):
 h=short(min(decay*5+.02,4.5))
 a=tw*440*2**((note-69)/12)*h
 env=lev*(1-np.exp(-h/rise))*np.exp(-h/decay)*sat((h[-1]-h)/.06)
 if kind=='pluck':
  y=np.sin(a+.41*np.sin(2.001*a)*np.exp(-h*15))+.19*np.sin(2.001*a)+.099*np.sin(3.998*a)*np.exp(-5*h)
 elif kind=='choir':y=.74*np.sin(a+.13*np.sin(13*h))+.33*np.sin(a*1.005+.6)+.16*np.sin(2*a*1.006+.9)
 elif kind=='bass':y=.84*np.sin(a)+.22*np.sin(a*2)+.13*np.sin(a*3.99+.28*np.sin(h*42))
 else:y=.86*np.sin(a*1.002+.84*np.sin(2*a)*np.exp(-9*h))+.26*np.sin(1.992*a)
 panadd(music,at,env*y,pan)
def noise(h,f):
 x=band(rng.normal(size=len(h)),f)
 return x/max(.0001,np.std(x))
def whoosh(at,dur,amt,pan=0,cut=(230,3400)):
 h=short(dur);u=h/dur
 env=np.sin(pi*u)**3.4
 y=(noise(h,cut)+.48*np.sin(tw*(211*h+387*h*h/dur)))*env*amt
 panadd(fx,at-.71*dur,y,pan)
def strike(at,amt=.10,pan=0,key=54):
 h=short(1.32);n=noise(h,[111,1860])
 y=.94*np.sin(tw*(key*h+2.4*(1-np.exp(-57*h))))*np.exp(-h*5.31)+.18*n*np.exp(-19*h)+.16*np.sin(tw*key*1.5*h)*np.exp(-6*h)
 panadd(fx,at,y*amt*sat(h/.002)*sat((h[-1]-h)/.11),pan)
def tick(at,lev,pan=0,hz=1260,dec=.031,fall=.06):
 h=short(dec*6);env=sat(h/.0018)*np.exp(-h/dec)
 a=tw*hz*(h+fall*dec*(1-np.exp(-h/dec)))
 panadd(fx,at,lev*env*(np.sin(a)+.20*np.sin(2.006*a)+.154*np.sin(3.4*a)),pan)
def grit(at,lev,pan,dur=.08):
 h=short(dur)
 panadd(fx,at,lev*noise(h,(1200,7300))*sat(h/.0015)*np.exp(-h*5/dur),pan)
# A minor answer to the glass motif of V04, with a broken sixteenth-note pulse.
chords=[(0,38,[50,53,57,64]),(2,34,[50,53,58,62]),(4,33,[52,55,57,61]),
 (5,38,[50,53,57,64]),(6.5,31,[46,50,55,62]),(8,38,[50,53,57,64]),
 (10,34,[50,53,58,65]),(12,33,[49,52,57,62]),(14,31,[46,50,55,62]),
 (16,38,[50,53,57,64]),(18.25,34,[50,53,58,65]),(19.65,31,[46,50,55,62]),
 (21.46,33,[49,52,57,64]),(23.6,38,[50,53,57,62])]
for i,(at,b,notes) in enumerate(chords):
 d=(chords[i+1][0]-at) if i<len(chords)-1 else 1.19
 synth(at,b,.047,.78*d,0,'bass',.044)
 for k,n in enumerate(notes):
  synth(at+.033*k,n,.017,.63*d,.60*np.cos(k*2.46+i),'choir',.126)
 for j in range(round(d/.25)):
  n=notes[[0,2,1,3,1,2,3,0][j%8]]
  gain=(1 if j%3==0 else .55)*(.52 if i<4 else .95)
  synth(at+.25*j,n+12,.019*gain,.20,.66*np.cos(j*2.3+i))
  if j%2==0:synth(at+.25*j,b,.031,.161,0,'pulse')
  if i>=5:
   h=short(.079)
   panadd(music,at+.25*j,.017*noise(h,[4500,9200])*sat(h/.001)*np.exp(-91*h),.51*np.sin(j))
   if j%2==1:synth(at+.25*j+.125,n+19,.005,.085,-.61)
 for j in range(round(d)):
  h=short(.422);p=.038 if i<5 else .064
  panadd(music,at+j,p*np.sin(tw*(54*h+2*(1-np.exp(-49*h))))*sat(h/.003)*np.exp(-11*h))
for at,n in [(.1,74),(.29,73),(1.416,69),(3.39,77),(4.265,82),(5.235,81),(6.711,76),(7.12,73),(16.38,81),(18.75,77),(20.95,76),(23.5,73)]:
 synth(at,n,.018,.38,.34*np.sin(at*5))
# Synchronized world, hand, switches, blade, drones and power-down.
for at,level in [(0,.063),(2,.075),(4.97,.057),(7.993,.11),(10.32,.054),(12.15,.078),(13.26,.079),(14.13,.131),(15.05,.092),(16.13,.121),(17.19,.075),(18.314,.15),(18.66,.113),(19.61,.084),(22.05,.092),(23.64,.107),(25.658,.147)]:
 strike(at,level)
for at,l,v,p in [(1.95,.5,.013,-.31),(3.48,.34,.012,-.4),(4.947,.48,.020,.2),(7.87,.89,.026,-.19),(10.302,.31,.023,.45),(12.122,.45,.03,-.46),(13.248,.67,.024,-.30),(14.083,.45,.023,.28),(16.083,.4,.021,.3),(17.24,.68,.018,-.4),(18.25,1.23,.039,0),(19.54,.81,.019,.21),(21.805,.38,.012,.22),(23.57,.66,.016,-.31),(25.62,.29,.027,0)]:
 whoosh(at,l,v,p)
for i,at in enumerate([.44,1.32,2.19,2.32,2.49,3.43,3.74,4.05,4.3,5.14,5.8,6.47,7.045,8.28,8.855,9.18,10.98,11.26,11.61,18.79,19.19,19.82,20.34,20.49,21.07,22.39,22.76,23.03]):
 tick(at,.021+(.019 if i%3==0 else 0),-.58*np.cos(i*1.235),669+(i*157)%1300,.047,.1)
for j in range(3):
 at=9.442+j*.174
 grit(at,.071,(-1+j)*.33,.089);tick(at,.063,0,442-j*78,.043,.42);tick(at+.029,.029,.24,1900,.025)
for j in range(9):
 tick(12.124+.011*j,.014,-.53,j*156+839,.24,.003)
for j in range(13):
 at=14.33+.109*j
 tick(at,.029,np.sin(j*7.1)*.62,320+147*(j%4),.088,-.52)
 grit(at-.006,.033,np.cos(j)*.49)
# Induction in the open palm and spreading signal.
for at,dur,k,pan in [(5.1,2.807,94,-.35),(16.25,2.18,59,-.38),(18.44,1.13,287,.14),(19.55,4.29,131,.21)]:
 h=short(dur);u=h/dur;ph=tw*k*(h+dur*.68*u**3)
 y=.031*np.sin(pi*u)**1.41*(.45*np.sin(ph*1.997)+np.sin(ph+.4*np.sin(67*h))+.18*noise(h,(800,3200)))
 panadd(fx,at,y,pan)
for j in range(18):
 at=19.62+.186*j
 tick(at,.018,.68*np.sin(2.41*j),481+((j*347)%1455),.035)
for at in (24.756,25.05,25.362):
 strike(at,.047,0,48);tick(at+.031,.017,.15,306,.04)
h=short(.323)
panadd(fx,25.508,.068*sat(h/.006)*np.exp(-h*11)*(np.sin(tw*(1282*h-2740*h*h))+.56*noise(h,(1600,7100))))
# Create a quiet detuned reflection of the same voice. No live inputs.
def shadow():
 a=np.ascontiguousarray(vox,dtype='<f4')
 cmd=['ffmpeg','-v','error','-f','f32le','-ar',str(SR),'-ac','1','-i','-','-af','rubberband=pitch=0.812:formant=preserved:pitchq=quality','-f','f32le','-']
 v=np.frombuffer(subprocess.check_output(cmd,input=a.tobytes()),dtype='<f4')
 return band(np.pad(v[:N],(0,max(0,N-len(v)))),[101,2700])
shadowed=shadow()
mastervox=vox*.90+shadowed*(.146+.052*ee(5,15)+.092*ee(24,24.5))
dialog=np.tile(mastervox[:,None],(1,2))
def room(buf,delays):
 source=buf.copy()
 for d,amt in delays:
  for ch in (0,1):
   k=round(SR*(d+.0058*ch))
   buf[k:,ch]+=amt*source[:-k,1-ch]
room(dialog,[(.017,.084),(.032,.057),(.057,.049),(.086,.04),(.147,.03),(.261,.027)])
room(music,[(.091,.106),(.151,.079),(.231,.06),(.358,.041)])
room(fx,[(.071,.119),(.118,.086),(.223,.061)])
for dt,p in ((.087,-.61),(.177,.68),(.234,-.38)):
 n=round(dt*SR)
 dialog[n:]+=np.array([1-p,1+p])*(vox[:-n]*ee(24.26,24.69)[:-n]*.099)[:,None]
def limit(x):return .94*np.tanh(x*1.71)
duck=1-.24*sat(np.sqrt(np.maximum(0,ndimage.uniform_filter1d(vox**2,11721)))/.09)
fade=ee(0,.012)*ee(25.908,25.748)
music*=((ee(0,.247)*.71+.27)*fade*duck*ee(25.65,24.55))[:,None]
fx*=fade[:,None];dialog*=fade[:,None]
def pcm(d):
 return np.round(limit(d)*32767).astype(np.int32)
m=pcm(music)
me=pcm(music+fx)
allwav=pcm(music+fx+dialog)
for filename,w in [('A1_V08_Irina.wav',allwav-me),('A2_V08_Music.wav',m),('A3_V08_Effects.wav',me-m)]:
 assert abs(w).max()<32768
 wavfile.write(edit/filename,SR,w.astype(np.int16))
 print(filename,'rms',round(20*np.log10(np.mean((w/32768.)**2)**.5),2))
wavfile.write(out/'mix.wav',SR,allwav.astype(np.int16))
wavfile.write(edit/'ME_V08_Music_FX.wav',SR,me.astype(np.int16))
print('master peak',round(20*np.log10(abs(allwav).max()/32768),1))
