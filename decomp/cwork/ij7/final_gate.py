#!/usr/bin/env python3
"""Task IJ7 final gate over driver-route variant results.
KEEP iff variant.comparable == baseline.comparable AND variant.failures == 0
AND variant.blocks_covered >= baseline.blocks_covered AND
variant.blocks_total == baseline.blocks_total AND
variant.formed_verdict == 'C-semantic'.
Baselines: IJ5 base tables (surplus records) + IJ7 base tables (fresh
records) + ij7/driver-base.json if present. Writes keeps.json /
discards.json with full figures."""
import json, glob, os
D = os.path.dirname(os.path.abspath(__file__))
IJ5 = os.path.join(D, '..', 'ij5')
base = {}
for fn in sorted(glob.glob(os.path.join(IJ5, 'base-table-*.json'))) + \
          sorted(glob.glob(os.path.join(D, 'base-table-*.json'))):
    for r in json.load(open(fn)).get('rows', []):
        base[r['address']] = r
if os.path.exists(os.path.join(D, 'driver-base.json')):
    db = json.load(open(os.path.join(D, 'driver-base.json')))
    for a, e in db.items():
        if 'baseline' in e:
            base[a] = {'address': a, 'baseline': e['baseline'], 'build': e['build']}
var = {}
for fn in sorted(glob.glob(os.path.join(D, 'driver-var-*.json'))):
    var.update(json.load(open(fn)))
attempt = json.load(open(os.path.join(D, 'attempt.json')))
exc = set(json.load(open(os.path.join(D, 'baseline-tier-exceptions.json'))))
keeps, discards, missing = [], [], []
for rec in attempt:
    a = rec['address']
    if a not in var:
        missing.append(a); continue
    v = var[a]
    if 'error' in v:
        discards.append({'address': a, 'reason': 'driver error: ' + v['error']}); continue
    b = base[a]['baseline']
    ok = (v['comparable'] == b['comparable'] and v['failures'] == 0
          and v['blocks_covered'] >= b['blocks_covered']
          and v['blocks_total'] == b['blocks_total']
          and v['formed_verdict'] == 'C-semantic')
    entry = {'address': a, 'build': rec['build'],
             'exception_class': a in exc,
             'baseline': {k: b[k] for k in ('verdict', 'comparable', 'failures', 'blocks_covered', 'blocks_total', 'cand_text_bytes')},
             'variant': {k: v[k] for k in ('verdict', 'formed_verdict', 'byte_identical', 'comparable', 'failures', 'blocks_covered', 'blocks_total', 'cand_text_bytes')},
             'placed_in_segment_build': base[a].get('placed_in_segment_build'),
             'byte_delta': v['cand_text_bytes'] - rec['size']}
    (keeps if ok else discards).append(entry)
json.dump(keeps, open(os.path.join(D, 'keeps.json'), 'w'), indent=1)
json.dump(discards, open(os.path.join(D, 'discards.json'), 'w'), indent=1)
print(f'attempt {len(attempt)}: keeps {len(keeps)} discards {len(discards)} missing {len(missing)}')
for d in discards:
    print(' DISCARD:', json.dumps(d)[:220])
for m in missing:
    print(' MISSING:', m)
