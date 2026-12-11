"""Launcher controls that would do nothing when clicked.

Each control registers what a click does as it is drawn (launcher/src: struct Hit in app.h; docs/33 stage 4, as the Dead
or Alive port's launcher): button(), segmented() and drop_list() take the action as a required argument, so the compiler
refuses one without. What is left to check is an area registered by hand (g_hits.push_back) without an action: allowed
only for kHitNone (an area that takes the click and does nothing, inside a panel) or with an explicit nullptr and a comment
saying what handles it instead (the sliders: dragged).

Usage: python -I tools/check_launcher_hits.py [launcher/src or one of its files]   (exit status 1: some found)
Every .cpp and .h in the folder is read (the launcher is in modules since docs/37 §18 5.2). Finding no area at all is a
failure too: the files were not where they were looked for.
"""
import os
import re
import sys

path = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(__file__), '..', 'launcher', 'src')
if os.path.isfile(path):  # a file named (as before the split): its folder
    path = os.path.dirname(path) or '.'
files = sorted(f for f in os.listdir(path) if f.endswith(('.cpp', '.h')))
bad, n = [], 0
for name in files:
    src = open(os.path.join(path, name), encoding='utf-8').read()
    for m in re.finditer(r'g_hits\.push_back\(\{(.*?)\}\);', src, re.S):
        n += 1
        body = m.group(1)
        line = src.count('\n', 0, m.start()) + 1
        depth, parts, cur = 0, [], ''
        for ch in body:
            if ch in '{([':
                depth += 1
            elif ch in '})]':
                depth -= 1
            if ch == ',' and depth == 0:
                parts.append(cur)
                cur = ''
            else:
                cur += ch
        parts.append(cur)
        if len(parts) < 3 and parts[0].strip() != 'kHitNone':
            bad.append('%s line %d: %s' % (name, line, ' '.join(body.split())[:80]))
print('launcher: %d areas registered by hand in %d files; without an action: %s' % (n, len(files), ', '.join(bad) or 'none'))
sys.exit(1 if bad or n == 0 else 0)
