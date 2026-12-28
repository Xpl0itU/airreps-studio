#!/usr/bin/env python3
"""IJ3 selection: eligible pool = IJ2 population (3,263) minus IJ2's drawn
pool (210) minus IJ's pool (75, already excluded upstream). Attempt set head
= IJ2's 25 surplus reproducing records (baselined, unattempted, pool order).
Fresh draw: proportional stratified sample (class x size bucket) from the
remaining eligible pool, seed 20261229, mirroring IJ2's method."""
import json, random, os
from collections import Counter, defaultdict

D = os.path.dirname(os.path.abspath(__file__))
CW = os.path.dirname(D)

def load(p):
    return json.load(open(os.path.join(CW, p)))

pop = load('ij2/population.json')
ij2pool = {r['address'] for r in load('ij2/pool.json')}
ijpool = {r['address'] for r in load('ij/pool.json')}
eligible = [r for r in pop if r['address'] not in ij2pool and r['address'] not in ijpool]
json.dump(eligible, open(os.path.join(D, 'population.json'), 'w'), indent=1)
print('eligible remaining:', len(eligible), Counter(r['cls'] for r in eligible))

# surplus 25: IJ2 reproducing (base-ok) minus attempted (var-job), in pool order
ok = set()
for n in range(7):
    ok |= set(load(f'ij2/base-ok-{n}.json'))
att = set()
import glob
for f in glob.glob(os.path.join(CW, 'ij2', 'var-job-*.json')):
    att |= {r['address'] for r in json.load(open(f))['records']}
pool_order = [r['address'] for r in load('ij2/pool.json')]
popmap = {r['address']: r for r in pop}
surplus = [popmap[a] for a in pool_order if a in ok - att]
assert len(surplus) == 25, len(surplus)
json.dump(surplus, open(os.path.join(D, 'surplus.json'), 'w'), indent=1)
print('surplus:', len(surplus))

def bucket(sz):
    return 'S' if sz <= 96 else ('M' if sz <= 256 else 'L')

strata = defaultdict(list)
for r in eligible:
    strata[(r['cls'], bucket(r['size']))].append(r)
for k in strata:
    strata[k].sort(key=lambda r: r['address'])

TARGET = 170
rng = random.Random(20261229)
total = len(eligible)
alloc = {}
for k, v in strata.items():
    alloc[k] = round(TARGET * len(v) / total)
# fix rounding drift on the largest stratum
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
