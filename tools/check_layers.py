"""The loader's layers keep to their order (docs/35 §2.1): games/ > xdk/ > the shared code (core).

- core (loader/src outside games/ and xdk/) includes nothing from games/ but the registry (games/games.h), the
  patch sites' shapes (games/patch_sites.h) and, in build_profile.h only, each game's builds (games/<game>/profiles.h),
  and asks no program which game it is (Game::, running_game, a title ID
  compared) outside game_features.cpp, where a game's features are chosen, and build_profile.h, where its builds are
  described: what a game needs is a field of its BuildProfile or a feature game_features.cpp turns on;
- core includes no HLE table (a game's rows, *_table(s).inc, *_functions.inc, *_rows.inc, auxtab/): the tables are data a
  game registers (d3d/dispatch.h hle_register), the core files name their replacements only (HLE_IMPL);
- core includes nothing of xdk/ but the layers' choice (xdk/xdk.h): what it calls of a layer is xdk_hooks.h, a core header;
- xdk/ includes nothing from games/ and asks no program which game it is either: it is chosen by the XDK version;
- neither names a game's own disc files (videos, archives, sound banks): which file a game opens is its own code's
  business (games.h GameHooks; BLACK's --skip-videos once sat in kernel/k_file.cpp).

Anything found: exit status 1. (Up to docs/35 step 3 E an ALLOWED list kept what was still so; it is empty now and gone:
a new exception is a design question, not a line here.)

Usage: python -I tools/check_layers.py
"""
import os
import re
import sys

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'loader', 'src')
INCLUDE_OK = {'games/games.h', 'games/patch_sites.h'}
ASK_OK = {'game_features.cpp', 'game_features.h', 'build_profile.h'}  # where games are told apart on purpose
ASK = re.compile(r'\bGame::\w+|\brunning_game\s*\(|\btitle_id\s*==|\bkTitle\w+\b')
INCLUDE = re.compile(r'^\s*#\s*include\s+"([^"]+)"')
TABLE = re.compile(r'(?:^|/)(?:auxtab/|[^/]*_(?:tables?|functions|rows)\.inc$)')
XDK_OK = {'xdk/xdk.h'}
DISC_FILE = re.compile(r'"[^"\n]*\.(?:xmv|sfd|afs|xpr|wmv|bik|xwb|xsb|rws|txd)"', re.I)

def code_lines(text):
    text = re.sub(r'/\*.*?\*/', lambda m: '\n' * m.group().count('\n'), text, flags=re.S)
    return [re.sub(r'//.*', '', l) for l in text.split('\n')]


def main():
    found = []
    for dirpath, _, files in os.walk(ROOT):
        for f in files:
            if not f.endswith(('.cpp', '.h', '.inc')):
                continue
            rel = os.path.relpath(os.path.join(dirpath, f), ROOT).replace('\\', '/')
            if rel.startswith('games/'):
                continue
            layer = 'xdk' if rel.startswith('xdk/') else 'core'
            raw = open(os.path.join(dirpath, f), encoding='utf-8', errors='replace').read()
            for n, line in enumerate(code_lines(raw), 1):
                m = INCLUDE.match(line)
                # build_profile.h gathers every game's builds: games/<game>/profiles.h
                profiles = rel == 'build_profile.h' and m and re.fullmatch(r'games/[a-z0-9_]+/profiles\.h', m.group(1))
                if m and m.group(1).startswith('games/') and (layer == 'xdk' or m.group(1) not in INCLUDE_OK) and not profiles:
                    found.append('%s:%d: includes %s' % (rel, n, m.group(1)))
                    continue
                if m and layer == 'core' and TABLE.search(m.group(1)):
                    found.append('%s:%d: includes an HLE table: %s' % (rel, n, m.group(1)))
                    continue
                if m and layer == 'core' and m.group(1).startswith('xdk/') and m.group(1) not in XDK_OK:
                    found.append('%s:%d: includes a layer\'s own: %s (core calls a layer through xdk_hooks.h)' % (rel, n, m.group(1)))
                    continue
                if layer == 'core' and os.path.basename(rel) in ASK_OK and '/' not in rel:
                    continue
                for a in ASK.finditer(line):
                    found.append('%s:%d: asks which game it is: %s' % (rel, n, line.strip()))
                for d in DISC_FILE.finditer(line):
                    found.append('%s:%d: names a game\'s disc file: %s' % (rel, n, d.group()))
    print('layer rules broken: %d' % len(found))
    for l in found:
        print('  ' + l)
    sys.exit(1 if found else 0)


if __name__ == '__main__':
    main()
