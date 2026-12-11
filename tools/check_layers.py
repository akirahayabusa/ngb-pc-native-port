"""The loader's layers keep to their order (docs/35 §2.1): games/ > xdk/ > the shared code (core).

- core (loader/src outside games/ and xdk/) includes nothing from games/ but the registry (games/games.h), the
  patch sites' shapes (games/patch_sites.h) and, in build_profile.h only, each game's builds (games/<game>/profiles.h),
  and asks no program which game it is (Game::, running_game, a title ID
  compared) outside game_features.cpp, where a game's features are chosen, and build_profile.h, where its builds are
  described: what a game needs is a field of its BuildProfile or a feature game_features.cpp turns on;
- xdk/ includes nothing from games/ and asks no program which game it is either: it is chosen by the XDK version.

ALLOWED lists what is still so, with why; docs/35 step 2 empties it. Anything else found: exit status 1.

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

STEP2 = 'docs/35 step 2: to a BuildProfile field or a registered feature'
TABLES = 'docs/35 step 3: the HLE tables by XDK / game, registered, not included here'
ALLOWED = {
    # BLACK's features called from the shared code
    ('main.cpp', 'games/black/fe/calls.h'): STEP2,
    ('main.cpp', 'games/black/fe/pages.h'): STEP2,
    ('main.cpp', 'games/black/fov.h'): STEP2,
    ('main.cpp', 'games/black/timing.h'): STEP2,
    ('main.cpp', 'games/black/input/autoaim.h'): STEP2,
    ('main.cpp', 'games/black/input/mouselook.h'): STEP2,
    ('d3d/draw.cpp', 'games/black/fov.h'): STEP2,
    ('input/xinput.cpp', 'games/black/input/bindings.h'): STEP2,
    ('input/xinput.cpp', 'games/black/input/mouselook.h'): STEP2,
    ('input/xinput.cpp', 'games/black/input/movies.h'): STEP2,
    ('settings.cpp', 'games/black/input/bindings.h'): STEP2,
    # Ninja Gaiden's generated tables
    ('audio/dsound.cpp', 'games/ngb/dsound_table.inc'): TABLES,
    ('d3d/device.cpp', 'games/ngb/device_table.inc'): TABLES,
    ('d3d/dispatch.cpp', 'games/ngb/d3d_functions.inc'): TABLES,
    ('d3d/dispatch.cpp', 'games/ngb/dsound_functions.inc'): TABLES,
    ('d3d/dispatch.cpp', 'games/ngb/xpp_functions.inc'): TABLES,
    ('d3d/draw.cpp', 'games/ngb/draw_table.inc'): TABLES,
    ('d3d/resources.cpp', 'games/ngb/resources_table.inc'): TABLES,
    # the game asked (file, what is asked)
    ('d3d/device.cpp', 'running_game('): STEP2 + ' (BLACK: frame pacing at 60 fps, screen offset base)',
    ('d3d/device.cpp', 'Game::Black'): STEP2,
    ('d3d/dispatch.cpp', 'Game::Black'): TABLES,
    ('d3d/dispatch.cpp', 'Game::NinjaGaidenBlack'): TABLES,
    ('d3d/host.cpp', 'running_game('): STEP2 + ' (the window title of an unknown program)',
    ('d3d/host.cpp', 'Game::Black'): STEP2,
    ('input/xinput.cpp', 'running_game('): STEP2 + " (BLACK's own pad handling)",
    ('input/xinput.cpp', 'Game::Black'): STEP2,
    ('main.cpp', 'title_id=='): STEP2 + ' (Black <-> 2004 switch)',
    ('main.cpp', 'kTitleBlack'): STEP2,
    ('main.cpp', 'kTitleNg04'): STEP2,
}


def code_lines(text):
    text = re.sub(r'/\*.*?\*/', lambda m: '\n' * m.group().count('\n'), text, flags=re.S)
    return [re.sub(r'//.*', '', l) for l in text.split('\n')]


def main():
    found, used = [], set()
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
                    key = (rel, m.group(1))
                    if key in ALLOWED and layer == 'core':
                        used.add(key)
                    else:
                        found.append('%s:%d: includes %s' % (rel, n, m.group(1)))
                    continue
                if layer == 'core' and os.path.basename(rel) in ASK_OK and '/' not in rel:
                    continue
                for a in ASK.finditer(line):
                    what = a.group().replace(' ', '')
                    what = 'running_game(' if what.startswith('running_game') else what
                    key = (rel, what)
                    if key in ALLOWED and layer == 'core':
                        used.add(key)
                    else:
                        found.append('%s:%d: asks which game it is: %s' % (rel, n, line.strip()))
    stale = sorted(set(ALLOWED) - used)
    print('layer rules broken: %d (still allowed, docs/35 step 2-3: %d)' % (len(found), len(used)))
    for l in found:
        print('  ' + l)
    for k in stale:
        print('  no longer found, take it out of ALLOWED: %s %s' % k)
    sys.exit(1 if found or stale else 0)


if __name__ == '__main__':
    main()
