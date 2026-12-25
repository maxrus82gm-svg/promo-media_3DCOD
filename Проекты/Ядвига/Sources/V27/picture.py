"""Conform and test both locked pictures. FFmpeg and Python 3.10+ only.
python picture.py /path/to/old/files /path/to/stems /path/to/new/delivery
Set FFMPEG to point at an alternate executable. With --clean-only, strip audio from final/.
"""
import hashlib, os, subprocess as sp, sys
from pathlib import Path

FF=os.getenv('FFMPEG','ffmpeg')
def run(*args):
    return sp.check_output([FF,'-nostdin','-v','error','-xerror',*args])
def digest(p):
    h=hashlib.sha256()
    with p.open('rb') as f:
        for b in iter(lambda:f.read(1048576),b''):h.update(b)
    return h.hexdigest()
def packets(p,n):
    lines=run('-i',p,'-map','0:v:0','-an','-c:v','copy','-f','framehash','-').decode().splitlines()
    data=[row.split(',') for row in lines if row and row[0]!='#']
    assert len(data)==n
    assert sorted(int(x[2]) for x in data)==list(range(0,n*512,512))
    assert {int(x[3]) for x in data}=={512}
    assert all(int(y[1])-int(x[1])==512 for x,y in zip(data,data[1:]))
    return data
def aac_hash(p):
    return hashlib.sha256(run('-i',p,'-map','0:a:0','-c:a','copy','-f','adts','-')).hexdigest()
def check(p,orig,clean,secs):
    n=secs*24
    packets0=packets(orig,n)
    assert packets0==packets(p,n)==packets(clean,n)
    run('-i',p,'-map','0:v:0','-map','0:a:0','-f','null','-')
    buf=run('-i',p,'-map','0:a','-ar','48000','-ac','2','-f','s16le','-')
    assert secs*48000 <= len(buf)//4 < secs*48000+1024
    if secs==114:
        assert buf[46*192000+19200:50*192000-19200].count(0)==4*192000-38400
    print(p.name,'video packets',n,'matched + clean matched; audio',aac_hash(p),flush=True)
    print('sha256',digest(p),'bytes',p.stat().st_size,flush=True)
def make(old,stems,out,mode=''):
    final,edit=out/'final',out/'Editing/V27'
    edit.mkdir(parents=True,exist_ok=True)
    if mode!='--clean-only':final.mkdir(parents=True,exist_ok=True)
    for i,seconds in [(1,114),(2,40)]:
        title='До_игры' if i==1 else 'После_игры'
        name=f'{i:02}_{title}.mp4'
        prev=old/name
        clean=edit/f'{i:02}_Clean_V27_{seconds}s.mp4'
        if mode=='--clean-only':
            run('-n','-i',prev,'-map','0:v','-c:v','copy','-an','-movflags','+faststart',clean)
            assert packets(prev,seconds*24)==packets(clean,seconds*24)
            continue
        # --encoded accepts the AAC prepared by the mixing workstation.
        dst=final/name
        if mode=='--encoded':
            sound=stems/f'{i:02}.m4a'
        else:
            sound=edit/f'{i:02}_mix.m4a'
            files=[stems/f'{i:02}_{lane}_V27_{seconds}s.flac' for lane in ('Yadviga','Kvant','ME')]
            run('-n',*[x for p in files for x in ('-i',p)],'-filter_complex',
                'amix=inputs=3:normalize=0:duration=first','-ar','48000','-c:a','aac','-b:a','192k',sound)
        run('-n','-i',prev,'-i',sound,'-map','0:v:0','-map','1:a:0','-map_metadata','-1',
            '-metadata',f'title=Ядвига и Квант • {title.replace("_"," ")} • V27',
            '-c','copy','-video_track_timescale','12288','-movflags','+faststart',dst)
        assert aac_hash(dst)==aac_hash(sound)
        run('-n','-i',dst,'-map','0:v:0','-c:v','copy','-an','-movflags','+faststart',clean)
        check(dst,prev,clean,seconds)
        if mode!='--encoded':sound.unlink()
    print('PASS',flush=True)

if __name__=='__main__':
    if len(sys.argv) not in (4,5):raise SystemExit(__doc__)
    make(*map(Path,sys.argv[1:4]),*sys.argv[4:])
