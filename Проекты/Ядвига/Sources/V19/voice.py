"""Optional fresh speech synthesis for Kvant. No previous audio is read."""
import argparse
import hashlib
from pathlib import Path

import numpy as np
from scipy.io import wavfile
import torch

# The official Silero v5_cis_base model supports Russian with explicit stress.
MODEL_SHA256 = 'ba41b18f6a707ad93605a162998865e7c087153d2e010a26dd02229dab0e672a'
SPEAKER = 'ru_marat'
SR = 48000
# Time into the reply, dialogue with stressed vowels, target RMS per phrase.
CUES = [
    (0.65, 'Д+обрый д+ень реб+ята!', -18.1),
    (2.18, 'Мен+я зов+ут Кв+ант.', -18.0),
    (3.50, 'Я р+обот пом+ощник из б+удущего.', -18.1),
    (5.81, 'Мн+е нужн+а в+аша п+омощь.', -17.7),
]


def prepare(x):
    # Keep the whole utterance including quiet consonants. Fade only the margins.
    frame = SR // 200
    block = x[:len(x)//frame*frame].reshape(-1, frame)
    env = np.sqrt(np.mean(block**2, axis=1))
    active = np.flatnonzero(env > .023 * env.max())
    a = int(active[0]) * frame
    b = int(active[-1] + 1) * frame
    first = max(0, a - 8*frame)
    last = min(len(x), b + 22*frame)
    z = x[first:last].copy()
    edge = np.sin(np.linspace(0, np.pi/2, 3*frame))**2
    z[:len(edge)] *= edge
    z[-len(edge):] *= edge[::-1]
    return z, a-first, b-a, np.std(x[a:b])


def main():
    p = argparse.ArgumentParser()
    p.add_argument('model', type=Path, help='Silero v5_cis_base.pt')
    p.add_argument('output', type=Path, help='new WAV path')
    args = p.parse_args()
    if args.output.exists():
        raise FileExistsError(args.output)
    if hashlib.sha256(args.model.read_bytes()).hexdigest() != MODEL_SHA256:
        raise ValueError('Unexpected model file. Check release and SHA-256.')
    torch.set_num_threads(4)
    torch.manual_seed(1521)
    synth = torch.package.PackageImporter(str(args.model)).load_pickle('tts_models', 'model')
    take = np.zeros(round(7.5 * SR), dtype=np.float64)
    previous = 0
    for start, text, level in CUES:
        with torch.no_grad():
            wav = synth.apply_tts(text=text, speaker=SPEAKER, sample_rate=SR,
                                  put_accent=False).numpy().astype(np.float64)
        samples, lead, length, rms = prepare(wav)
        i = round(start * SR) - lead
        j = i + len(samples)
        if i < previous or j > len(take):
            raise ValueError(f'Check pause or cue duration: {text}')
        # Constant gain within each line. No pitch shift, time stretch or effects.
        scale = min(10**(level/20)/rms, .83 / np.max(np.abs(samples)))
        take[i:j] = samples * scale
        previous = j
        print(f'{start:.3f} - {start+length/SR:.3f} s  {text}')
    stereo = np.repeat(np.rint(take*32767).astype('<i2')[:, None], 2, axis=1)
    wavfile.write(args.output, SR, stereo)


if __name__ == '__main__':
    main()
