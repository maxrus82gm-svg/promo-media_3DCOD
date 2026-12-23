"""Package the PCM ringtone in the offline player, with no file:// fetches."""
import sys,base64
from pathlib import Path
from scipy.io import wavfile
out=Path(sys.argv[1])
sr,w=wavfile.read(out/'A3_Call_V18_4s.wav')
assert sr==48000 and len(w)==192000 and (w[:,0]==w[:,1]).all()
raw=base64.b64encode(w[:,0].astype('<i2').tobytes()).decode('ascii')
template=Path(__file__).with_name("player.template").read_text(encoding="utf-8")
assert template.count("@LOOP@")==1
(out/"Show_V18.html").write_text(template.replace("@LOOP@",raw),encoding="utf-8")
