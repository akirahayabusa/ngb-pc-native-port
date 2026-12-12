"""Sums up tools/doa_ab_igpu.ps1's runs, grouped by the run's name without its _rN (mean and min..max):
average frame time and late frames (perf/summary.txt, written by --perf-at), hitches (recorded frames over 33 and 50 ms;
[hitch] lines in the whole log), the first scene's cost (new shaders built and their ms in the recording; the seed's
draw states drawn at start, [warm] ... drawn in N ms).

Usage: python -I tools/doa_perf_sum.py <folder of runs>
"""
import csv
import glob
import os
import re
import statistics
import sys

out = sys.argv[1]
rows = {}
for run in sorted(os.listdir(out)):
    d = os.path.join(out, run)
    s = os.path.join(d, 'perf', 'summary.txt')
    if not os.path.exists(s):
        if os.path.isdir(d):
            print('%s: no perf/summary.txt (the run did not record)' % run)
        continue
    t = open(s, encoding='utf-8', errors='replace').read()
    late = re.search(r'Late frames: \d+ of \d+ \(([\d.]+)%\)', t)
    ft = re.search(r'average ([\d.]+)\s+median ([\d.]+)\s+90% ([\d.]+)\s+99% ([\d.]+)\s+max ([\d.]+)', t)
    f = list(csv.DictReader(open(os.path.join(d, 'perf', 'frames.csv'))))
    cpu = [float(x['cpu_ms']) for x in f]
    log = ''.join(open(L, encoding='utf-8', errors='replace').read() for L in glob.glob(os.path.join(d, 'run*.log')))
    warm = re.findall(r'\[warm\] \d+ draw states drawn in (\d+) ms', log)
    vals = [float(ft.group(1)), float(ft.group(4)), float(late.group(1)), sum(c > 33 for c in cpu), sum(c > 50 for c in cpu),
            len(re.findall(r'\[hitch\] frame', log)), sum(float(x['compiles']) for x in f), sum(float(x['compile_ms']) for x in f),
            float(warm[-1]) if warm else 0.0]
    rows.setdefault(re.sub(r'_r\d+$', '', run), []).append(vals)

cols = ['avg ms', 'p99 ms', 'late %', '>33 ms', '>50 ms', 'hitches', 'shaders', 'build ms', 'warm ms']
print('%-16s %2s ' % ('group', 'n') + ''.join('%11s' % c for c in cols))
for g, vs in rows.items():
    mean = [statistics.mean(c) for c in zip(*vs)]
    rng = [(min(c), max(c)) for c in zip(*vs)]
    print('%-16s %2d ' % (g, len(vs)) + ''.join('%11.1f' % m for m in mean))
    print('%-19s ' % '  (min..max)' + ''.join('%11s' % ('%.0f..%.0f' % r) for r in rng))
