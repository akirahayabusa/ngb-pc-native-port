"""A game run's fingerprint, and whether a new run matches its baseline (docs/35 step 1, docs/34).

A run (tools/ngb_checks.ps1 -SaveFingerprints / -FingerprintBaseline: fixed game clock, videos skipped, no seed files)
leaves in its folder:
  hashes.txt            --frame-hashes: "<frame> <hash>" of the shown picture at every frame
  out.wav               --wav: the mixer's output
  cache/shaders/*.bin   every shader it compiled, named by its HLSL (shader_cache.cpp)
  cache/draw_states.bin every host draw state it used (drawwarm.cpp)

Two runs of the same program do not show the same frames at the same frame numbers: where a scene starts follows the
disc's load times, and the attract demo after the title plays out differently each time. Measured on Ninja Gaiden
Black (x2.1, four runs of 150 s, 2026-12-11): the start, warnings and title (about 2,800 different pictures) come back
but for ~20 in-between frames of fades; the sound from its first sample on comes back exactly; the shaders 81 of 81 (0-3 missing);
the draw states 87-98 % (how far the demo went). So a baseline is several runs, and what every one of them shows (the
stable part) must come back in the new run, within the limits below; what no baseline run showed is listed.

  python -I tools/fingerprint.py summarize <run folder> <out.json>
  python -I tools/fingerprint.py compare <new.json> <baseline.json> [<baseline.json> ...]   exit 1: does not match
"""
import hashlib
import json
import os
import struct
import sys
import wave

SOUND_BLOCK = 4800  # frames of audio per hashed block (0.1 s at 48 kHz)
# A stretch of this many frames no other baseline run shows ends the part of the run every run shows alike
PREFIX_GAP = 30
# Most of the stable part that may be missing from a new run (fraction), and the least a baseline must hold to count
LIMITS = {
    'pictures': (0.03, 200),   # noise 0.7 % (fades)
    'sound': (0.01, 20),       # noise 0
    'shaders': (0.06, 10),     # noise 0-3 of 81
    'states': (0.20, 100),     # noise 2-13 %: only a large change shows here
}


def summarize(run, out):
    pictures = [l.split()[1] for l in open(os.path.join(run, 'hashes.txt')) if l.strip()]
    sound = []
    w = wave.open(os.path.join(run, 'out.wav'))
    data = w.readframes(w.getnframes())
    fw = w.getsampwidth() * w.getnchannels()
    silent = b'\0' * fw
    start = next((i for i in range(0, len(data), fw) if data[i:i + fw] != silent), len(data))
    step = SOUND_BLOCK * fw
    for i in range(start, len(data) - step + 1, step):
        sound.append(hashlib.sha1(data[i:i + step]).hexdigest()[:16])
    shaders = sorted(f[:-4] for f in os.listdir(os.path.join(run, 'cache', 'shaders')) if f.endswith('.bin'))
    states = []
    p = os.path.join(run, 'cache', 'draw_states.bin')
    if os.path.exists(p):
        d = open(p, 'rb').read()
        size, count = struct.unpack_from('<II', d, 8)
        body = len(d) - size * count
        states = sorted({hashlib.sha1(d[body + i * size: body + (i + 1) * size]).hexdigest()[:16] for i in range(count)})
    json.dump({'pictures': pictures, 'sound': sound, 'shaders': shaders, 'states': states}, open(out, 'w'))
    print('%s: %d frames, %d sound blocks, %d shaders, %d draw states' % (out, len(pictures), len(sound), len(shaders), len(states)))


def shown_alike(run, others):
    """The run's frames up to its first stretch of PREFIX_GAP frames no other run shows"""
    other = set().union(*map(set, others))
    miss = 0
    for i, h in enumerate(run):
        miss = miss + 1 if h not in other else 0
        if miss >= PREFIX_GAP:
            return run[:i - PREFIX_GAP + 1]
    return run


def compare(new_path, base_paths):
    if len(base_paths) < 2:
        sys.exit('a baseline is at least 2 runs')
    new = json.load(open(new_path))
    base = [json.load(open(p)) for p in base_paths]
    ok = True
    for key, (most, least) in LIMITS.items():
        if key == 'pictures':
            runs = [b['pictures'] for b in base]
            sets = [set(shown_alike(r, [o for o in runs if o is not r])) for r in runs]
        else:
            sets = [set(b[key]) for b in base]
        stable, union, got = set.intersection(*sets), set.union(*sets), set(new[key])
        missing, unseen = len(stable - got), len(got - union)
        if len(stable) < least:
            verdict = 'baseline too small (%d < %d)' % (len(stable), least)
            ok = False
        elif missing > most * len(stable):
            verdict = 'DIFFERENT (more than %.0f %% missing)' % (most * 100)
            ok = False
        else:
            verdict = 'ok'
        print('  %-8s stable %5d, missing %4d (%4.1f %%), not in any baseline run %4d: %s' % (
            key, len(stable), missing, 100.0 * missing / max(len(stable), 1), unseen, verdict))
    return ok


def main():
    if len(sys.argv) == 4 and sys.argv[1] == 'summarize':
        summarize(sys.argv[2], sys.argv[3])
    elif len(sys.argv) >= 4 and sys.argv[1] == 'compare':
        sys.exit(0 if compare(sys.argv[2], sys.argv[3:]) else 1)
    else:
        sys.exit(__doc__)


if __name__ == '__main__':
    main()
