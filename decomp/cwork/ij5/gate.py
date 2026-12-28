#!/usr/bin/env python3
"""IJ5 gate: compare var tables against base tables.
KEEP iff variant.comparable == baseline.comparable AND variant.failures == 0
AND variant.blocks_covered >= baseline.blocks_covered AND
variant.blocks_total == baseline.blocks_total AND
variant.formed_verdict == 'C-semantic'.
Baselines are looked up across every base table (base-table-*.json incl.
re-runs) plus the driver baseline for 0x08235c7e. Also verifies the baseline
embedded in each var table equals the separately measured base table."""
import json, sys, os, glob
D = os.path.dirname(os.path.abspath(__file__))
def rows(path):
    t = json.load(open(path))
    return {r['address']: r for r in t.get('rows', [])}
base = {}
for fn in sorted(glob.glob(os.path.join(D, 'base-table-*.json'))):
    base.update(rows(fn))
db = json.load(open(os.path.join(D, 'driver-base.json')))
for a, e in db.items():
    base[a] = {'address': a, 'baseline': e['baseline'], 'build': e['build'], 'symbol': e['symbol']}
def main(n):
    var = rows(os.path.join(D, f'var-table-{n}.json'))
    keeps, discards, problems = [], [], []
    for addr, vr in sorted(var.items()):
        if addr not in base:
            problems.append((addr, 'not in base table')); continue
        b = base[addr]['baseline']
        eb = vr.get('baseline')
        if eb is not None:
            for k in ('verdict', 'comparable', 'failures', 'blocks_covered', 'blocks_total', 'cand_text_bytes'):
                if eb.get(k) != b.get(k):
                    problems.append((addr, f'embedded baseline {k}: {eb.get(k)} != base {b.get(k)}'))
        v = vr['variant']
        ok = (v['comparable'] == b['comparable'] and v['failures'] == 0
              and v['blocks_covered'] >= b['blocks_covered']
              and v['blocks_total'] == b['blocks_total']
              and v['formed_verdict'] == 'C-semantic')
        rec = {'address': addr,
               'baseline': {k: b[k] for k in ('verdict', 'comparable', 'failures', 'blocks_covered', 'blocks_total', 'cand_text_bytes')},
               'variant': {k: v[k] for k in ('verdict', 'formed_verdict', 'byte_identical', 'comparable', 'failures', 'blocks_covered', 'blocks_total', 'cand_text_bytes')},
               'fw_opt_decision': vr.get('decision')}
        (keeps if ok else discards).append(rec)
    json.dump([r['address'] for r in keeps], open(os.path.join(D, f'keeps-{n}.json'), 'w'), indent=1)
    json.dump(discards, open(os.path.join(D, f'discards-{n}.json'), 'w'), indent=1)
    json.dump([{'address': r['address'], **{k: r[k] for k in ('baseline','variant')}} for r in keeps], open(os.path.join(D, f'keeps-full-{n}.json'), 'w'), indent=1)
    print(f'batch {n}: keeps {len(keeps)} discards {len(discards)} problems {len(problems)}')
    for p in problems: print('  PROBLEM:', p)
if __name__ == '__main__':
    main(sys.argv[1])
