"""A game run's fingerprint, and whether a new run matches its baseline (docs/35 step 1, docs/34).

A run (tools/ngb_checks.ps1 -SaveFingerprints / -FingerprintBaseline: fixed game clock, videos played, no seed files)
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
# A stretch of this many frames no other baseline run shows ends the part of the run every run shows alike, unless
# RESUME frames they do show follow it: then it was a short piece that differs each run (Dead or Alive 1 Ultimate: a
# fade of 64 frames at about frame 40, then 3,000 frames all three runs show; 2026-12-11, 19 programs' baselines: only it
# and Ninja Gaiden 2004's European title update, 10,054 -> 10,390 stable, change, no verdict does)
PREFIX_GAP = 30
RESUME = 300
# Most of the stable part that may be missing from a new run (fraction), and the least a baseline must hold to count
LIMITS = {
    'pictures': (0.03, 200),   # noise 0.7 % (fades)
    'sound': (0.01, 20),       # noise 0
    'shaders': (0.06, 10),     # noise 0-3 of 81
    'states': (0.20, 100),     # noise 2-13 %: only a large change shows here
}
# Pictures and sound are judged on the earliest EARLY of their stable part (in the first baseline run's order): where
# runs part (the attract demo) varies from run to run, and what a run misses lies after it (8 programs' baselines,
# 2026-12-11: none missed in the first 40 %); a change to the drawing or the mixing shows from the start. The rest is
# listed ("later"), not judged. A part the baseline holds too little of is reported NOT CHECKED, not failed (2004 left
# at its title: 8 shaders and 3 draw states; the checks drive it into chapter 1, tools/ngb_checks.ps1).
ORDERED = ('pictures', 'sound')
EARLY = 0.4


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
    # cache\<game>\draw_states.bin (project/docs/35 section 5d); a build from before: cache\draw_states.bin
    p = os.path.join(run, 'cache', 'draw_states.bin')
    if not os.path.exists(p):
        found = [os.path.join(run, 'cache', d, 'draw_states.bin') for d in sorted(os.listdir(os.path.join(run, 'cache')))]
        found = [f for f in found if os.path.exists(f)]
        if len(found) > 1:
            sys.exit('%s: more than one game learned draw states: %s' % (run, found))
        p = found[0] if found else p
    if os.path.exists(p):
        d = open(p, 'rb').read()
        size, count = struct.unpack_from('<II', d, 8)
        body = len(d) - size * count
        states = sorted({hashlib.sha1(d[body + i * size: body + (i + 1) * size]).hexdigest()[:16] for i in range(count)})
    json.dump({'pictures': pictures, 'sound': sound, 'shaders': shaders, 'states': states}, open(out, 'w'))
    print('%s: %d frames, %d sound blocks, %d shaders, %d draw states' % (out, len(pictures), len(sound), len(shaders), len(states)))


def shown_alike(run, others):
    """The run's frames up to its first stretch of PREFIX_GAP frames no other run shows that RESUME shown ones do not follow"""
    other = set().union(*map(set, others))
    shown = [h in other for h in run]
    n, i, miss = len(run), 0, 0
    while i < n:
        miss = 0 if shown[i] else miss + 1
        if miss >= PREFIX_GAP:
            j = i + 1  # the end of the gap, and how long the others show the run after it
            while j < n and not shown[j]:
                j += 1
            k = j
            while k < n and shown[k]:
                k += 1
            if k - j < RESUME:
                return run[:i - PREFIX_GAP + 1]
            i, miss = j, 0
            continue
        i += 1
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
        unseen = len(got - union)
        judged = stable
        if key in ORDERED:
            # the earliest part of what every baseline run shows, in the first run's order
            order = list(dict.fromkeys(h for h in base[0][key] if h in stable))
            judged = set(order[:int(len(order) * EARLY)])
        missing = len(judged - got)
        later = len(stable - judged - got)
        if len(stable) < least:
            verdict = 'NOT CHECKED: the baseline holds too little (%d < %d)' % (len(stable), least)
        elif missing > most * len(judged):
            verdict = 'DIFFERENT (more than %.0f %% missing)' % (most * 100)
            ok = False
        else:
            verdict = 'ok'
        print('  %-8s judged %5d of %5d stable, missing %4d (%4.1f %%)%s, not in any baseline run %4d: %s' % (
            key, len(judged), len(stable), missing, 100.0 * missing / max(len(judged), 1),
            ', later %d' % later if key in ORDERED else '', unseen, verdict))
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
