#!/usr/bin/env python3
"""IJ5 selection: C-byte population from decomp/ledger.json.

Eligible: ledger rows with c_conversion.form == 'C-byte' and a
shipped source NOT under src/reference/ (the boot track's C-byte
rows live in ledger-bootregion.json, a separate ledger, and are
out of scope by construction). Draw: proportional stratified
sample by size bucket (XS <= 8 B, S 9-24 B, M 25-64 B — the
whole population spans 2-64 B), seed 20261231, mirroring IJ2's
method. Build config per record: first compiler token named in
the record's proof text, else gcc13@-Os (the standing build the
record's byte identity was proven under).
"""
import json, random, re, os
from collections import Counter, defaultdict

D = os.path.dirname(os.path.abspath(__file__))
DECOMP = os.path.abspath(os.path.join(D, '..', '..'))

led = json.load(open(os.path.join(DECOMP, 'ledger.json')))
pop = []
ref = []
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
print('C-byte total in ledger:', len(pop) + len(ref),
      '| reference-excluded:', len(ref), '| eligible:', len(pop))

def bucket(sz):
    return 'XS' if sz <= 8 else ('S' if sz <= 24 else 'M')

by = defaultdict(list)
for r in pop:
    by[bucket(r['size'])].append(r)
print('buckets:', {k: len(v) for k, v in sorted(by.items())})

TARGET = 210  # draw; baselines decide the reproducing attempt set (<=150)
rng = random.Random(20261231)
draw = []
for k in sorted(by):
    rows = sorted(by[k], key=lambda r: r['address'])
    n = round(TARGET * len(rows) / len(pop))
    draw += rng.sample(rows, min(n, len(rows)))
draw.sort(key=lambda r: r['address'])
json.dump(draw, open(os.path.join(D, 'pool.json'), 'w'), indent=1)
print('drawn:', len(draw), Counter(bucket(r['size']) for r in draw),
      Counter(r['build'] for r in draw))
