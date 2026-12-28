#!/usr/bin/env python3
"""IJ6 exact-hold gate: compare var-table-N.json against base-table-N.json.

KEEP iff variant.verdict == baseline.verdict AND variant.comparable >=
baseline.comparable AND variant.failures == 0 AND variant.blocks_covered >=
baseline.blocks_covered AND variant.blocks_total == baseline.blocks_total.
Also verifies the baseline embedded in the var table equals the separately
measured base table (flags any mismatch). Writes keeps-N.json and
discards-N.json (with per-record figures) next to the tables.
"""
import json, sys, os

D = os.path.dirname(os.path.abspath(__file__))

def rows(path):
    t = json.load(open(path))
    return {r['address']: r for r in t['rows']}

def main(n):
    # IJ3: var batches do not align with base batches; baselines are
    # looked up across every base table (base-table-{0..5}.json and
    # the surplus table base-table-s.json).
    base = {}
    for fn in sorted(os.listdir(D)):
        if fn.startswith('base-table-') and fn.endswith('.json'):
            base.update(rows(os.path.join(D, fn)))
    var = rows(os.path.join(D, f'var-table-{n}.json'))
    keeps, discards, problems = [], [], []
    for addr, vr in sorted(var.items()):
        if addr not in base:
            problems.append((addr, 'not in base table'))
            continue
        b = base[addr]['baseline']
        eb = vr.get('baseline')
        if eb is not None:
            for k in ('verdict', 'comparable', 'failures', 'blocks_covered',
                      'blocks_total', 'cand_text_bytes'):
                if eb.get(k) != b.get(k):
                    problems.append((addr, f'embedded baseline {k}: {eb.get(k)} != base {b.get(k)}'))
        v = vr['variant']
        ok = (v['verdict'] == b['verdict'] and v['comparable'] >= b['comparable']
              and v['failures'] == 0 and v['blocks_covered'] >= b['blocks_covered']
              and v['blocks_total'] == b['blocks_total'])
        rec = {'address': addr,
               'baseline': {k: b[k] for k in ('verdict', 'comparable', 'failures', 'blocks_covered', 'blocks_total', 'cand_text_bytes')},
               'variant': {k: v[k] for k in ('verdict', 'comparable', 'failures', 'blocks_covered', 'blocks_total', 'cand_text_bytes')},
               'fw_opt_decision': vr.get('decision')}
        (keeps if ok else discards).append(rec)
    json.dump([r['address'] for r in keeps], open(os.path.join(D, f'keeps-{n}.json'), 'w'), indent=1)
    json.dump(discards, open(os.path.join(D, f'discards-{n}.json'), 'w'), indent=1)
    print(f'batch {n}: {len(keeps)} KEEP, {len(discards)} DISCARD, {len(problems)} problems')
    for d in discards:
        b, v = d['baseline'], d['variant']
        print(f"  DISCARD {d['address']}: base {b['verdict']} {b['comparable']}cmp {b['failures']}f {b['blocks_covered']}/{b['blocks_total']} "
              f"-> var {v['verdict']} {v['comparable']}cmp {v['failures']}f {v['blocks_covered']}/{v['blocks_total']}")
    for p in problems:
        print('  PROBLEM', p)

if __name__ == '__main__':
    main(sys.argv[1])
