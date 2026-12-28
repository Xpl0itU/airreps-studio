#!/usr/bin/env python3
"""IJ6 selection: attempt head = IJ4's 28 baselined-unattempted reproducing
records (IJ4 pool order, baselines from IJ4's raw base tables). Fresh draw:
proportional stratified sample (class x size bucket) from the eligible pool
remaining after IJ4 (IJ4 population 2,883 minus IJ4 pool 170 = 2,713),
seed 20270101, mirroring IJ2/IJ3/IJ4's method."""
import json, random, os
from collections import Counter, defaultdict

D = os.path.dirname(os.path.abspath(__file__))
CW = os.path.dirname(D)

def load(p):
    return json.load(open(os.path.join(CW, p)))

pop4 = load('ij4/population.json')
pool4 = load('ij4/pool.json')
pool4set = {r['address'] for r in pool4}
eligible = [r for r in pop4 if r['address'] not in pool4set]
json.dump(eligible, open(os.path.join(D, 'population.json'), 'w'), indent=1)
print('eligible remaining:', len(eligible), Counter(r['cls'] for r in eligible))

repro = set(load('ij4/reproducing.json'))
attempted = {r['address'] for r in load('ij4/attempt-drawn.json')}
popmap = {r['address']: r for r in pop4}
leftover = [popmap[a] for a in [r['address'] for r in pool4]
            if a in repro and a not in attempted]
assert len(leftover) == 28, len(leftover)
json.dump(leftover, open(os.path.join(D, 'leftover.json'), 'w'), indent=1)
print('leftover28:', len(leftover))

def bucket(sz):
    return 'S' if sz <= 96 else ('M' if sz <= 256 else 'L')

strata = defaultdict(list)
for r in eligible:
    strata[(r['cls'], bucket(r['size']))].append(r)
for k in strata:
    strata[k].sort(key=lambda r: r['address'])

TARGET = 170
rng = random.Random(20270101)
total = len(eligible)
alloc = {}
for k, v in strata.items():
    alloc[k] = round(TARGET * len(v) / total)
drift = TARGET - sum(alloc.values())
big = max(strata, key=lambda k: len(strata[k]))
alloc[big] += drift
draw = []
for k in sorted(strata):
    lst = strata[k][:]
    rng.shuffle(lst)
    draw.extend(lst[:alloc[k]])
print('draw:', len(draw), Counter((r['cls'], bucket(r['size'])) for r in draw))
json.dump(draw, open(os.path.join(D, 'pool.json'), 'w'), indent=1)
print('eligible strata:', {f'{k[0]}/{k[1]}': len(v) for k, v in sorted(strata.items())})
