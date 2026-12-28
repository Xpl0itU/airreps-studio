#!/usr/bin/env python3
"""Task IJ7 fresh-baseline classification + attempt extension.
Classes over the 144 never-drawn records, from the IJ7 base tables:
- reproduced: baseline verdict == 'C-byte' (standing reproduced).
- standing mismatch with full figures (0 failures, full blocks):
  mechanical undefined-symbol check on the shipped source
  (cprobe.compile_obj + undefined_symbols, the IJ5 method):
  undefined symbols present -> tier-exception (attemptable);
  none -> true baseline exclusion (skip, standing untouched).
- baseline failures > 0 or partial coverage -> baseline exclusion.
- absent from every table -> listed in route-check.json for a
  direct-driver verification pass.
Attempt set: surplus 56 (already gated) + reproducing fresh records
(outright + tier-exception) in draw order, capped at 150 total.
Writes fresh-classes.json and extends attempt.json."""
import json, glob, os, sys
D = os.path.dirname(os.path.abspath(__file__))
DECOMP = os.path.abspath(os.path.join(D, '..', '..'))
sys.path.insert(0, os.path.join(DECOMP, 'cwork', 'tools'))
rows = {}
for f in sorted(glob.glob(os.path.join(D, 'base-table-*.json'))):
    try: t = json.load(open(f))
    except Exception: continue
    for r in t.get('rows', []):
        rows[r['address']] = r
if os.path.exists(os.path.join(D, 'driver-base.json')):
    for a, e in json.load(open(os.path.join(D, 'driver-base.json'))).items():
        if 'baseline' in e:
            rows.setdefault(a, {'address': a, 'baseline': e['baseline'], 'build': e['build']})
order = json.load(open(os.path.join(D, 'draw-order.json')))
pop = {r['address']: r for r in json.load(open(os.path.join(D, 'population.json')))}
classes = {'reproduced': [], 'tier_exception': [], 'excluded': [], 'absent': []}
undef_cache = {}
def has_undefined(rec):
    a = rec['address']
    if a in undef_cache: return undef_cache[a]
    import cprobe
    comp = rec['build'].split('@')[0]
    opt = rec['build'].split('@')[1]
    cfg = cprobe.COMPILERS[comp]
    src = os.path.join(DECOMP, rec['src'])
    obj = cprobe.compile_obj(cfg, __import__('pathlib').Path(src), opt, 'ij7_' + a[2:])
    syms = cprobe.undefined_symbols(cfg, obj)
    undef_cache[a] = sorted(syms)
    return undef_cache[a]
for rec in order:
    a = rec['address']
    if a not in rows:
        classes['absent'].append(a); continue
    b = rows[a]['baseline']
    if b['verdict'] == 'C-byte':
        classes['reproduced'].append(a); continue
    full = (b['failures'] == 0 and b['blocks_covered'] == b['blocks_total']
            and b['comparable'] > 0)
    if full:
        u = has_undefined(rec)
        if u:
            classes['tier_exception'].append({'address': a, 'undefined': u})
        else:
            classes['excluded'].append({'address': a, 'reason': 'full figures, byte identity fails under recorded build, no undefined symbols', 'baseline': b})
    else:
        classes['excluded'].append({'address': a, 'reason': 'baseline below standing (failures/coverage)', 'baseline': b})
json.dump(classes, open(os.path.join(D, 'fresh-classes.json'), 'w'), indent=1)
print({k: len(v) for k, v in classes.items()})
# extend attempt in draw order to 150 total
attempt = json.load(open(os.path.join(D, 'attempt.json')))
have = {r['address'] for r in attempt}
ok = set(classes['reproduced']) | {e['address'] for e in classes['tier_exception']}
added = []
for rec in order:
    if len(attempt) >= 150: break
    if rec['address'] in ok and rec['address'] not in have:
        attempt.append(pop[rec['address']]); added.append(rec['address'])
json.dump(attempt, open(os.path.join(D, 'attempt.json'), 'w'), indent=1)
exc = json.load(open(os.path.join(D, 'baseline-tier-exceptions.json')))
exc += [e['address'] for e in classes['tier_exception']]
json.dump(exc, open(os.path.join(D, 'baseline-tier-exceptions.json'), 'w'), indent=1)
print('attempt now:', len(attempt), '| fresh added:', len(added))
# snapshot before/ for the newly attempted
import shutil
for a in added:
    shutil.copy(os.path.join(DECOMP, pop[a]['src']), os.path.join(D, 'before', a + '.c'))
print('snapshotted:', len(added))
