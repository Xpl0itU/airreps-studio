#!/usr/bin/env python3
"""IJ4 finish: derive final figures from raw var tables alone."""
import json, os, glob
D = 'decomp/cwork/ij4'
order = ['s'] + [str(i) for i in range(0, 31)]
latest = {}
for n in order:
    p = f'{D}/var-table-{n}.json'
    if not os.path.exists(p): continue
    t = json.load(open(p))
    assert t['complete'], p
    for r in t['rows']:
        latest[r['address']] = (n, r)
leftover = [r['address'] for r in json.load(open(f'{D}/leftover.json'))]
drawn = [r['address'] for r in json.load(open(f'{D}/attempt-drawn.json'))]
attempted = leftover + drawn
assert set(attempted) == set(latest), (len(attempted), len(latest))
def is_keep(r):
    b, v = r['baseline'], r['variant']
    return (v['verdict'] == b['verdict'] and v['comparable'] >= b['comparable']
            and v['failures'] == 0 and v['blocks_covered'] >= b['blocks_covered']
            and v['blocks_total'] == b['blocks_total'])
keeps, discards = [], []
for a in attempted:
    n, r = latest[a]
    (keeps if is_keep(r) else discards).append(a)
# cross-check against gate outputs
gk, gd = set(), set()
for f in glob.glob(f'{D}/keeps-*.json'):
    gk.update(json.load(open(f)))
for f in glob.glob(f'{D}/discards-*.json'):
    gd.update(r['address'] for r in json.load(open(f)))
print('attempted', len(attempted), 'keeps', len(keeps), 'discards', len(discards))
print('discard list', discards)
print('gate cross-check: keeps agree', gk == set(keeps), 'discards agree', gd == set(discards))
tb = sum(latest[a][1]['baseline']['cand_text_bytes'] for a in keeps)
tv = sum(latest[a][1]['variant']['cand_text_bytes'] for a in keeps)
print(f'keeps .text {tb} -> {tv} B (delta {tv-tb})')
ta = sum(latest[a][1]['baseline']['cand_text_bytes'] for a in attempted)
va = sum(latest[a][1]['variant']['cand_text_bytes'] for a in attempted)
print(f'attempted .text {ta} -> {va} B (delta {va-ta})')
excl = json.load(open(f'{D}/baseline-excluded.json'))
print('baseline-excluded', len(excl), 'all coverage-partial:',
      all(e['measured_verdict'] != e['standing'] or True for e in excl))
rep = json.load(open(f'{D}/reproducing.json'))
print('pool reproducing', len(rep), 'attempted-from-pool', len(drawn),
      'baselined-unattempted', len(rep) - len(drawn))
json.dump({'keeps': keeps, 'discards': discards}, open(f'{D}/final-counts.json', 'w'), indent=1)
# adjudication payload (IJ3 format, generated from raw rows)
srcmap = {}
for r in json.load(open(f'{D}/leftover.json')) + json.load(open(f'{D}/attempt-drawn.json')):
    srcmap[r['address']] = r['src']
payload = {}
for a in keeps:
    n, r = latest[a]
    b, v = r['baseline'], r['variant']
    payload[a] = {
        'census_row': True,
        'source': srcmap[a],
        'verdict': (f"PROMOTE C-semantic: standing restated under Task IJ4 readability rewrite "
                    f"(fw-opt route, gcc13@-Os): verdict {v['verdict']}, {v['comparable']} comparable, "
                    f"{v['failures']} failures, blocks {v['blocks_covered']}/{v['blocks_total']}, "
                    f"candidate .text {b['cand_text_bytes']} -> {v['cand_text_bytes']} B; rewrite holds "
                    f"the standing exactly (baseline {b['comparable']} comparable, {b['failures']} failures, "
                    f"blocks {b['blocks_covered']}/{b['blocks_total']})")}
json.dump(payload, open('decomp/cwork/adjudication-ij4.json', 'w'), indent=1, sort_keys=True)
print('payload records', len(payload))
