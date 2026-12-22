"""Verify each file independently and compare the recomposited timeline."""
import numpy as np
from scipy.io import wavfile
from pathlib import Path
import json, re, subprocess
root=Path(__file__).resolve().parent
out=root/'rendered'
edit=out/'Resolve'
master=out/'Yadviga_V10_Evil_Irina_26s.mp4'
clean=out/'Yadviga_V10_Evil_Clean_26s.mp4'
def vid_digest(f):
    return subprocess.check_output(['ffmpeg','-loglevel','error','-i',str(f),'-map','0:v:0','-c','copy','-f','hash','-hash','sha256','-'])
assert vid_digest(master)==vid_digest(clean)
print('Both MP4 video streams are identical.')
files=[master]+[next(edit.glob('V%d_V10_*'%i)) for i in range(1,5)]
for i,path in enumerate(files+[clean]):
    streams=json.loads(subprocess.check_output(['ffprobe','-v','error','-show_streams','-of','json',str(path)]))['streams']
    v,=[q for q in streams if q['codec_type']=='video']
    assert (v['width'],v['height'],v['r_frame_rate'],int(v['nb_frames']),float(v['duration']),float(v['start_time']))==(1920,1080,'24/1',624,26.,0.)
    assert not any(q['codec_type']=='subtitle' for q in streams)
    if 2<=i<=4:assert v['pix_fmt'].startswith('yuva')
    if i:assert all(q['codec_type']!='audio' for q in streams)
    if i==0:
        a,=[q for q in streams if q['codec_type']=='audio']
        assert float(a['duration'])==26. and int(a['sample_rate'])==48000 and int(a['channels'])==2
    print(path.name,v['pix_fmt'],v['nb_frames'])
def samples(f):
    rate,a=wavfile.read(f)
    assert rate==48000 and a.shape==(1248000,2)
    return a.astype('int32')
stems=[samples(next(edit.glob('A%d_V10_*.wav'%j))) for j in (1,2,3)]
assert np.array_equal(samples(out/'mix.wav'),sum(stems))
assert np.array_equal(samples(edit/'ME_V10_Music_FX.wav'),stems[1]+stems[2])
assert np.count_nonzero(stems[0][-3900:])==0
print('Stereo PCM sum equals uncompressed master exactly.')
cmd=['ffmpeg','-nostdin','-hide_banner','-xerror','-nostats']
for f in files[1:]+files[:1]:cmd+=['-threads','2','-i',str(f)]
filters='[0:v]format=yuv444p[b];[b][1:v]overlay=format=yuv444:alpha=straight[r];[r][2:v]overlay=format=yuv444:alpha=straight[p];[p][3:v]overlay=format=yuv444:alpha=straight,format=yuv420p[m];[m][4:v]ssim[result]'
result=subprocess.run(cmd+['-filter_complex_threads','4','-filter_complex',filters,'-map','[result]','-an','-f','null','-'],capture_output=True,text=True,check=True)
q=float(re.search(r'All:([0-9.]+)',result.stderr).group(1))
print('Layer reassembly SSIM',q)
assert q>.97 and re.search(r'frame=\s*624\s',result.stderr)
