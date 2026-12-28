#!/usr/bin/env python3
"""Task IJ7 selection. Recount the C-byte population from the
current ledger (post-IJ5 integration): eligible = form C-byte,
source not under src/reference/. Attempt set = IJ5's 56-record
reproducing surplus first, then a stratified draw (seed 20270104)
over the never-baselined eligible remainder, baselined live, taking
reproducing records in draw order to a total of 150 attempts.
IJ5's 2 true baseline exclusions + 3 route-refused are named
non-attempts (standings untouched)."""
import json, random, re, os
from collections import Counter, defaultdict

D = os.path.dirname(os.path.abspath(__file__))
DECOMP = os.path.abspath(os.path.join(D, '..', '..'))
IJ5 = os.path.join(DECOMP, 'cwork', 'ij5')

led = json.load(open(os.path.join(DECOMP, 'ledger.json')))
pop, ref = [], []
for addr, row in sorted(led.items()):
    cc = row.get('c_conversion')
    if not isinstance(cc, dict) or cc.get('form') != 'C-byte':
        continue
    src = cc.get('source', '')
    if src.startswith('src/reference'):
        ref.append(addr)
        continue
    m = re.search(r'(gcc\d+@-O\w|llvm-et@-O\w)', cc.get('proof', ''))
    pop.append({'address': addr, 'src': src, 'size': row.get('size', 0),
                'build': m.group(1) if m else 'gcc13@-Os',
                'symbol': cc.get('symbol')})
json.dump(pop, open(os.path.join(D, 'population.json'), 'w'), indent=1)
json.dump(ref, open(os.path.join(D, 'reference-excluded.json'), 'w'), indent=1)
print('C-byte in ledger now:', len(pop) + len(ref),
      '| reference-excluded:', len(ref), '| eligible:', len(pop))

surplus = json.load(open(os.path.join(IJ5, 'surplus.json')))
popset = {r['address'] for r in pop}
sur_ok = [r for r in surplus if r['address'] in popset]
print('IJ5 surplus still C-byte eligible:', len(sur_ok), 'of', len(surplus))
json.dump(sur_ok, open(os.path.join(D, 'surplus.json'), 'w'), indent=1)

excl = json.load(open(os.path.join(IJ5, 'baseline-excluded.json')))
refused = json.load(open(os.path.join(IJ5, 'route-refused.json')))
print('IJ5 baseline-excluded file type:', type(excl), 'route-refused type:', type(refused))

drawn5 = {r['address'] for r in json.load(open(os.path.join(IJ5, 'pool.json')))}
never = [r for r in pop if r['address'] not in drawn5]
print('never drawn by IJ5:', len(never))

def bucket(sz):
    return 'XS' if sz <= 8 else ('S' if sz <= 24 else 'M')

by = defaultdict(list)
for r in never:
    by[bucket(r['size'])].append(r)
print('never-drawn buckets:', {k: len(v) for k, v in sorted(by.items())})
rng = random.Random(20270104)
order = []
for k in sorted(by):
    rows = sorted(by[k], key=lambda r: r['address'])
    rng.shuffle(rows)
    order += rows
# round-robin interleave buckets proportionally is overkill; the
# shuffle order within one combined list per bucket concatenated
# XS,S,M would skew. Instead: full stratified ordering by repeated
# proportional picks.
order = []
pools = {k: sorted(v, key=lambda r: r['address']) for k, v in by.items()}
for k in pools:
    rng.shuffle(pools[k])
total = sum(len(v) for v in pools.values())
import math
taken = Counter()
while len(order) < total:
    for k in sorted(pools):
        want = round((len(order) + 1) * len(by[k]) / total)
        if taken[k] < want and taken[k] < len(pools[k]):
            order.append(pools[k][taken[k]]); taken[k] += 1
    # safety: append any remainder
    if len(order) < total and all(taken[k] >= len(pools[k]) or taken[k] >= round((len(order)+1)*len(by[k])/total) for k in pools):
        for k in sorted(pools):
            while taken[k] < len(pools[k]):
                order.append(pools[k][taken[k]]); taken[k] += 1
        break
json.dump(order, open(os.path.join(D, 'draw-order.json'), 'w'), indent=1)
print('draw order written:', len(order), Counter(bucket(r['size']) for r in order))
