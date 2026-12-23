"""Check actual encoded clip boundaries, sample counts and order of the raw layers."""
from pathlib import Path
from subprocess import check_output
import sys, json, numpy as np
from scipy.io import wavfile
ex, ed = map(Path, sys.argv[1:3])
def check_movie(f,n,sound=True):
    data=json.loads(check_output(['ffprobe','-v','error','-show_streams','-of','json',f]))['streams']
    v=data[0]
    assert (v['width'],v['height'],v['r_frame_rate'],v['color_space'])==(1920,1080,'24/1','bt709')
    assert int(v['nb_frames'])==n and float(v['start_time'])==0 and float(v['duration'])==n/24
    assert len(data)==1+int(sound)
    if sound:
        a=data[1]
        assert (a['channels'],a['sample_rate'],float(a['duration']))==(2,'48000',n/24)
    pk=check_output(['ffprobe','-v','error','-select_streams','v','-show_packets','-show_data_hash','sha256',
                     '-show_entries','packet=data_hash','-of','csv=p=0',f]).splitlines()
    assert len(pk)==n
    print(f.name, n, 'frames OK')
    return pk
master=check_movie(ex/'Kvant_V17_19s5.mp4',468)
assert check_movie(ed/'Yadviga_V17_Break_4s.mp4',96)==master[:96]
assert check_movie(ed/'Kvant_V17_Call_4s.mp4',96)==master[192:288]
assert check_movie(ed/'Kvant_V17_Intro_7s5.mp4',180)==master[288:]
assert check_movie(ed/'Kvant_V17_Clean_7s5.mp4',180,False)==master[288:]
def wav(p,n=360000):
    r,v=wavfile.read(p)
    assert r==48000 and v.shape==(n,2)
    return v.astype('int32')
a1=wav(ed/'A1_Voice_V17_7s5.wav')
a2=wav(ed/'A2_Score_V17_7s5.wav')
a3=wav(ed/'A3_FX_V17_7s5.wav')
me=wav(ed/'ME_Kvant_V17_7s5.wav')
assert abs(a2+a3-me).max()<=1
mix=wav('Master.wav',936000)
assert abs(a1+me-mix[576000:]).max()<=1
assert not mix[192000:384000].any() and not mix[528000:576000].any()
ring=wav(ed/'Ring_V17.wav',43680)
for t in (8.42,9.95):
    j=round(t*48000)
    assert np.array_equal(mix[j:j+len(ring)],ring)
joints=np.loadtxt('joints.tsv')[1:]
assert joints.shape==(180,8) and joints[:,7].max()<.001 and joints[:,2].min()>36
print('WAV null, identical rings and pauses OK. Arm length error',joints[:,7].max())
if not Path('call.rgba').exists():sys.exit(0)
def raw(name,n):
    a=np.memmap(str(name)+'.rgba',dtype='uint8',mode='r').reshape(-1,1080,1920,4)
    assert len(a)==n
    return a
def composite(bg,*frames):
    b=bg[:,:,:3].astype('float32')
    for f in frames:
        weight=f[:,:,3:4].astype('float32')/255
        b=np.floor(b*(1-weight)+f[:,:,:3]*weight+.5)
    return b
m=raw('master',468)
ui=raw('call',96)
b=raw('screen',1)[0]
head=raw('actors',181)[1:]
town=raw('city',1)[0]
action=raw('rear',180)
fx=raw('front',180)
inbound=raw('lock',180)
end=raw('tail',96)
damage=raw('break',96)
for i in range(96):
    assert abs(composite(b,ui[i])-m[i+192,:,:,:3]).max()<=1
    assert abs(composite(end[i],damage[i])-m[i,:,:,:3]).max()<=1
    if i>=72:assert np.array_equal(m[i+192],m[287])
    assert not m[96+i,:,:,:3].any()
for i in range(180):
    f=head[i]
    assert not f[:5,:,3].any() and f[...,3].max()==255
    p=composite(town,action[i],f,fx[i],inbound[i])
    assert abs(p-m[288+i,:,:,:3]).max()<=1
    if i>0:assert not np.array_equal(action[i],action[i-1])
    if i>=10:assert not inbound[i,:,:,3].any()
print('468 frames recombined from raw layers, actor matte and rear movement OK')
