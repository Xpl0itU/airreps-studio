#!/usr/bin/env python3
"""NC0 refine: strict T1c recompute, T2 exclusivity pruning, exclusion sets.
Reads nc-census-draft.json, writes nc-census-pool.json:
 {addr: {tiers, evidence, standing, size, caller_count, srcname, excl}}
"""
import json, re, sys
WT = sys.argv[1] if len(sys.argv) > 1 else '.'
draft = json.load(open(f'{WT}/decomp/cwork/nc/nc-census-draft.json'))
led = json.load(open(f'{WT}/decomp/ledger.json'))
names = json.load(open(f'{WT}/decomp/names.json'))

STRICT = re.compile(r'\b(a2dp|sbc|aac|ldac|lhdc|codec|anc|peq|mic|audio|dsp|ccni|hfp|esco|sidetone|wind|voice|afe|dac|adc|i2s|pdm)\b|equali[sz]|sidetone|audio|microphone', re.I)
# recompute T1c strictly
for addr, d in draft.items():
    d['evidence'] = [e for e in d['evidence'] if 'names.json' not in e]
    if 'T1c' in d['tiers']: d['tiers'].remove('T1c')
    nj = names.get(addr)
    if nj:
        txt = (nj.get('summary') or '') + ' ' + (nj.get('source') or '') + ' ' + (nj.get('name') or '')
        if STRICT.search(txt):
            d['tiers'].append('T1c')
            d['evidence'].append(f"names.json: {nj.get('source')} :: {(nj.get('summary') or '')[:100]}")
    if not d['tiers']: d['tiers'] = ['DROP']

# caller map
callers = {}
for a, v in led.items():
    for c in v.get('calls') or []:
        callers.setdefault('0x%08x' % c, set()).add(a)
t1 = {a for a, d in draft.items() if any(t.startswith('T1') for t in d['tiers'])}
# T2 pruning: keep neighbour only if strongly tied to T1:
#  - callee of T1 whose callers are >=50% T1 (and at least 1 T1 caller), or
#  - caller of T1 whose callees are >=50% T1, or
#  - leaf callee of a T1 with caller_count<=2 and all callers T1
for addr, d in draft.items():
    if d['tiers'] == ['T2'] or (set(d['tiers']) == {'T2'}):
        v = led.get(addr) or {}
        mycallers = callers.get(addr, set())
        mycallees = {'0x%08x' % c for c in v.get('calls') or []}
        keep = False; why = ''
        if mycallers and len(mycallers & t1) / len(mycallers) >= 0.5:
            keep, why = True, f'{len(mycallers & t1)}/{len(mycallers)} callers are T1'
        elif mycallees and len(mycallees & t1) / len(mycallees) >= 0.5:
            keep, why = True, f'{len(mycallees & t1)}/{len(mycallees)} callees are T1'
        if keep: d['evidence'].append('T2-pruned: ' + why)
        else: d['tiers'] = ['DROP']

# exclusions: MU, NB populations; NE leads + frame-zero family (MJ rows)
excl = {}
for path, tag in [('/home/hatch/workspace/airreps/mu-wt/decomp/cwork/population-mu.json', 'MU'),
                  ('/home/hatch/workspace/airreps/nb-wt/decomp/cwork/population-nb.json', 'NB')]:
    try:
        pop = json.load(open(path))
        for f in pop['functions']: excl[f['address']] = tag
    except Exception as e: print('excl load fail', path, e, file=sys.stderr)
for a in ['0x082966b8','0x082954dc','0x0826e2f8','0x0826df18','0x082ca248','0x0827cbd8']:
    excl[a] = 'NE-lead'
try:
    mj = [json.loads(l) for l in open(f'{WT}/decomp/cwork/mj/mj-rows.jsonl')]
except Exception:
    mj = []
# frame-zero family: MJ RESULTS names the family by ratio band; fallback: skip (noted in report)
pool = {}
for addr, d in draft.items():
    if d['tiers'] == ['DROP']: continue
    d = dict(d); d['tiers'] = [t for t in d['tiers']]
    if addr in excl: d['excl'] = excl[addr]
    pool[addr] = d
json.dump(pool, open(f'{WT}/decomp/cwork/nc/nc-census-pool.json', 'w'), indent=1, sort_keys=True)
from collections import Counter
live = {a: d for a, d in pool.items() if 'excl' not in d}
print('pool:', len(pool), 'excluded-held:', len(pool) - len(live), 'live:', len(live))
print('live tiers:', Counter(t for d in live.values() for t in d['tiers']))
print('live T1:', sum(1 for d in live.values() if any(t.startswith('T1') for t in d['tiers'])))
print('live standings:', Counter(d['standing'] for d in live.values()))
print('excl by programme:', Counter(d['excl'] for d in pool.values() if 'excl' in d))
