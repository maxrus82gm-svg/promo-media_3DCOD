"""Check V19 against the original picture, approved V18 call and the dry voice."""
import base64
import json
from pathlib import Path
import re
import subprocess
import sys

import numpy as np
from build import FULL, GAIN_DB, HERE, OLD, ROOT, SR, VOICE, pcm, run

out = Path(sys.argv[1])
edit = out / 'Editing' / 'V19'
movie = out / 'Exports' / 'V19' / 'Kvant_V19_19s5.mp4'
intro = edit / 'Kvant_V19_Intro_7s5.mp4'


def probe(path, *args):
    return json.loads(subprocess.check_output(['ffprobe', '-v', 'error', *args, '-of', 'json', path]))


def packets(path, stream):
    rows = probe(path, '-select_streams', stream, '-show_packets', '-show_data_hash', 'sha256',
                 '-show_entries', 'packet=pts,dts,duration,data_hash')['packets']
    return [(p['pts'], p['dts'], p['duration'], p['data_hash']) for p in rows]


def media(path, frames):
    v, a = probe(path, '-show_streams')['streams']
    assert (v['width'], v['height'], v['r_frame_rate'], v['color_space']) == (1920, 1080, '24/1', 'bt709')
    assert v['codec_name'] == 'h264' and int(v['nb_frames']) == frames
    assert (a['codec_name'], int(a['sample_rate']), a['channels']) == ('aac', SR, 2)
    for stream in (v, a):
        assert float(stream['duration']) == frames / 24 and float(stream['start_time']) == 0
    run('-i', path, '-f', 'null', '-')


def decoded(path):
    raw = subprocess.check_output(['ffmpeg', '-v', 'error', '-xerror', '-i', path,
                                   '-vn', '-ac', '2', '-ar', '48000', '-f', 'f32le', '-'])
    return np.frombuffer(raw, '<f4').reshape(-1, 2)


media(movie, 468)
media(intro, 180)
assert packets(movie, 'v') == packets(FULL, 'v')
assert packets(intro, 'v') == packets(OLD / 'Kvant_V18_Intro_7s5.mp4', 'v')
print('Unchanged H.264 and timestamps: 468/468 and 180/180.')
a, b = packets(FULL, 'a'), packets(movie, 'a')
same = next((j for j, pair in enumerate(zip(a, b)) if pair[0] != pair[1]), min(len(a), len(b)))
print('Identical opening AAC packets:', same)
assert same > 0 and b[same-1][0] + b[same-1][2] >= 12*SR
whole = decoded(movie)
reply = decoded(intro)
assert np.max(np.abs(whole)) < .98 and np.max(np.abs(reply)) < .98
assert np.array_equal(whole[:12*SR], decoded(FULL)[:12*SR])
assert np.max(np.abs(whole[4*SR+1024:8*SR-1024])) < .0001
assert len(decoded(edit / (VOICE + '.mp3'))) == 360000
raw = pcm(HERE / 'Kvant.wav', 360000)
voice = pcm(edit / (VOICE + '.wav'), 360000)
assert np.array_equal(voice, np.rint(raw * 10**(GAIN_DB / 20)))
ring = pcm(OLD / 'A3_Call_V18_4s.wav', 4*SR)
music_fx = pcm(OLD / 'ME_Kvant_V18_7s5.wav', 360000)
master = pcm(sys.argv[2], 936000)
assert np.array_equal(master[:4*SR], pcm(ROOT / 'Sources' / 'V18' / 'Break.wav', 4*SR))
assert not master[4*SR:8*SR].any()
assert np.array_equal(master[8*SR:12*SR], ring)
assert np.array_equal(master[12*SR:] - voice, music_fx)
for start, stop in ((.65, 1.91), (2.18, 3.17), (3.50, 5.50), (5.81, 7.11)):
    sl = slice(round(start*SR), round(stop*SR))
    delta = 20*np.log10(np.std(voice[sl])/max(1., np.std(music_fx[sl])))
    print(f'{start:.2f} to {stop:.2f}: voice above bed by {delta:.1f} dB')
    assert delta > 8 and np.std(voice[sl]) > 1100
    for result in (reply, whole[12*SR:]):
        assert np.corrcoef(result[sl].ravel(), master[12*SR:][sl].ravel())[0, 1] > .95

page = (edit / 'Show_V19.html').read_text(encoding='utf-8')
original = (OLD / 'Show_V18.html').read_text(encoding='utf-8')
assert page.split('<script>')[1] == original.split('<script>')[1]
clips = re.findall(r'src="([^"]+)"', page)
assert clips == ['../V18/Yadviga_V18_Break_4s.mp4', '../V18/Kvant_V18_Call_4s.mp4', intro.name]
assert all((edit / name).is_file() for name in clips)
loop = base64.b64decode(page.split("atob('")[1].split("'")[0], validate=True)
assert np.array_equal(np.frombuffer(loop, dtype='<i2'), ring[:, 0])
assert np.array_equal(ring[:, 0], ring[:, 1])
print('Identical 12-second audio prefix, 192000-sample loop and V18 backing track. Checks passed.')
