"""Which shader generator a seed's shaders come from (project/docs/35 section 7b, the user's rules of 2026-12-12: whoever
changes the generator makes every game's seed again in the same change; each seed records the generator it was made
with; the release check refuses a package whose seed and generator differ).

The generator: the source files that write the HLSL the port compiles (FILES below). Its id: SHA-256 of their code with
comments and whitespace left out, so a comment-only edit is no new generator and any code change is; the first 16 hex
digits. Of a seed folder's files only shader_seed.bin holds the generator's output (HLSL and bytecode); the others hold
inputs (draw states, texture shapes, where vertex programs are, CPU textures) that any generator takes.

A seed folder (seed\\, seed_doa\\) records its shader_seed.bin's generator in shader_generator.txt beside it: the id on
the first line, then a line saying what made it. tools/make_shader_seed.py writes it with the seed.

  python -I tools/shader_generator.py                      the generator's id now
  python -I tools/shader_generator.py --stamp DIR [--note TEXT]   record it for DIR's shader_seed.bin
  python -I tools/shader_generator.py --check DIR [DIR ...]       exit 1 unless each DIR records the id now
"""
import argparse
import hashlib
import os
import sys

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
# Keep with the code: a file that starts writing HLSL the seed holds belongs here.
FILES = ['loader/src/d3d/ffp_ps.cpp', 'loader/src/d3d/ffp_ps.h', 'loader/src/d3d/ffp_vs.cpp', 'loader/src/d3d/ffp_vs.h',
         'loader/src/d3d/pshader.cpp', 'loader/src/d3d/pshader.h', 'loader/src/d3d/vshader.cpp', 'loader/src/d3d/vshader.h',
         'loader/src/d3d/nv2a_vsh.cpp', 'loader/src/d3d/nv2a_vsh.h']
RECORD = 'shader_generator.txt'


def code_of(text):
    """The text without C / C++ comments and whitespace; string and character literals kept as they are."""
    out, i, n = [], 0, len(text)
    while i < n:
        c = text[i]
        if c in '"\'':
            j = i + 1
            while j < n and text[j] != c:
                j += 2 if text[j] == '\\' else 1
            out.append(text[i:j + 1])
            i = j + 1
        elif text.startswith('//', i):
            j = text.find('\n', i)
            i = n if j < 0 else j
        elif text.startswith('/*', i):
            j = text.find('*/', i + 2)
            i = n if j < 0 else j + 2
        elif c.isspace():
            i += 1
        else:
            out.append(c)
            i += 1
    return ''.join(out)


def generator_id(root=ROOT):
    h = hashlib.sha256()
    for f in FILES:
        h.update(f.encode() + b'\0')
        with open(os.path.join(root, f), encoding='utf-8') as fp:
            h.update(code_of(fp.read()).encode('utf-8') + b'\0')
    return h.hexdigest()[:16]


def recorded(folder):
    try:
        with open(os.path.join(folder, RECORD), encoding='utf-8') as fp:
            return fp.readline().strip()
    except OSError:
        return None


def stamp(folder, note):
    with open(os.path.join(folder, RECORD), 'w', encoding='utf-8', newline='\n') as fp:
        fp.write(generator_id() + '\n' + note + '\n')


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--stamp', metavar='DIR')
    ap.add_argument('--note', default='made with tools/make_shader_seed.py')
    ap.add_argument('--check', metavar='DIR', nargs='+')
    a = ap.parse_args()
    now = generator_id()
    if a.stamp:
        stamp(a.stamp, a.note)
        print('%s: shader generator %s' % (os.path.join(a.stamp, RECORD), now))
    elif a.check:
        bad = 0
        for d in a.check:
            r = recorded(d)
            ok = r == now
            bad += not ok
            print('%s: %s' % (d, 'shader generator %s, as now' % now if ok else
                              'made with shader generator %s, now %s: make its shader_seed.bin again' % (r or '(not recorded)', now)))
        sys.exit(1 if bad else 0)
    else:
        print(now)


if __name__ == '__main__':
    main()
