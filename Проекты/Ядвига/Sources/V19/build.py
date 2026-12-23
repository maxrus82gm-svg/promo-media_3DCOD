"""Rebuild Kvant V19 using the accepted V18 call and unchanged H.264 picture."""
from hashlib import sha256
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

import numpy as np
from scipy.io import wavfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
OLD = ROOT / 'Editing' / 'V18'
FULL = ROOT / 'Exports' / 'V18' / 'Kvant_V18_19s5.mp4'
VOICE = 'A1_Voice_V19_7s5'
SR = 48000
GAIN_DB = 0.0


def pcm(path, samples):
    sr, wave = wavfile.read(path)
    if sr != SR or wave.shape != (samples, 2) or wave.dtype != np.int16:
        raise ValueError(f'Expected stereo 48 kHz PCM16, {samples} samples per channel: {path}')
    return wave.astype(np.int32)


def write(path, wave):
    if np.abs(wave).max() >= 32767:
        raise ValueError(f'Clipping: {path}')
    wavfile.write(path, SR, wave.astype('<i2'))


def run(*args):
    subprocess.run(['ffmpeg', '-v', 'error', '-xerror', '-nostdin', '-y', *args], check=True)


def mux(picture, sound, dest):
    run('-i', picture, '-i', sound, '-map', '0:v:0', '-map', '1:a:0',
        '-c:v', 'copy', '-c:a', 'aac', '-b:a', '224k', '-movflags', '+faststart', dest)


def player(directory):
    # Keep the V18 script, including its embedded PCM loop, exactly as released.
    original = (OLD / 'Show_V18.html').read_text(encoding='utf-8')
    head, sep, script = original.partition('<script>')
    for clip in ['Yadviga_V18_Break_4s.mp4', 'Kvant_V18_Call_4s.mp4']:
        if head.count(f'src="{clip}"') != 1:
            raise ValueError('Unexpected V18 player')
        head = head.replace(f'src="{clip}"', f'src="../V18/{clip}"')
    head = (head.replace(' · V18 · ', ' · V19 · ').replace('　V18</small>', '　V19</small>')
            .replace('Kvant_V18_Intro_7s5.mp4', 'Kvant_V19_Intro_7s5.mp4')
            .replace('файлы V18 находятся в одной папке', 'папки V18 и V19 лежат рядом в Editing'))
    (directory / 'Show_V19.html').write_bytes((head + sep + script).encode('utf-8'))


def build(out):
    edit = out / 'Editing' / 'V19'
    export = out / 'Exports' / 'V19'
    edit.mkdir(parents=True, exist_ok=True)
    export.mkdir(parents=True, exist_ok=True)
    # The player references these two clips in the adjacent V18 folder.
    # Include them only in a standalone rebuild outside the project.
    if out != ROOT:
        mirror = edit.parent / 'V18'
        mirror.mkdir(exist_ok=True)
        for clip in ['Yadviga_V18_Break_4s.mp4', 'Kvant_V18_Call_4s.mp4']:
            dest = mirror / clip
            if not dest.exists():
                shutil.copyfile(OLD / clip, dest)
            elif dest.read_bytes() != (OLD / clip).read_bytes():
                raise ValueError(f'Unexpected older media at {dest}')

    raw = pcm(HERE / 'Kvant.wav', 360000)
    voice = np.rint(raw * 10**(GAIN_DB / 20)).astype(np.int32)
    wav = edit / (VOICE + '.wav')
    write(wav, voice)
    run('-i', wav, '-codec:a', 'libmp3lame', '-q:a', '2', edit / (VOICE + '.mp3'))
    track = np.zeros((936000, 2), dtype=np.int32)
    track[:4*SR] = pcm(ROOT / 'Sources' / 'V18' / 'Break.wav', 4*SR)
    track[8*SR:12*SR] = pcm(OLD / 'A3_Call_V18_4s.wav', 4*SR)
    track[12*SR:] = pcm(OLD / 'ME_Kvant_V18_7s5.wav', 360000) + voice
    with tempfile.TemporaryDirectory() as td:
        master, reply = Path(td) / 'Master.wav', Path(td) / 'Reply.wav'
        write(master, track)
        write(reply, track[12*SR:])
        mux(FULL, master, export / 'Kvant_V19_19s5.mp4')
        mux(OLD / 'Kvant_V18_Clean_7s5.mp4', reply, edit / 'Kvant_V19_Intro_7s5.mp4')
        player(edit)
        subprocess.run([sys.executable, '-B', HERE / 'check.py', out, master], check=True)

    files = [export / 'Kvant_V19_19s5.mp4', edit / 'Kvant_V19_Intro_7s5.mp4',
             edit / (VOICE + '.wav'), edit / (VOICE + '.mp3'), edit / 'Show_V19.html']
    lines = [sha256(p.read_bytes()).hexdigest() + '  ' + p.relative_to(out).as_posix() for p in files]
    (edit / 'SHA256_V19.txt').write_bytes(('\n'.join(lines) + '\n').encode('ascii'))


if __name__ == '__main__':
    build(Path(sys.argv[1]).resolve() if len(sys.argv) > 1 else HERE / 'rendered')
