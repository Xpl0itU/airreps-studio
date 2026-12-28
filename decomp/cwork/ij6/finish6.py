#!/usr/bin/env python3
"""IJ6 finish: derive final figures from gate outputs + raw var tables.

Final outcome per record comes from the keeps-*/discards-* gate files
(correction batches override first gates: a record in any keeps file is
a keep; the 7 such records are listed). Figures for each keep come from
the raw row of the batch whose keeps file contains it. Writes
adjudication-ij6.json (IJ4 payload format) and ij6-figures.json.
"""
import json, os, glob, re, sys

D = 'decomp/cwork/ij6'
att = {r['address']: r for r in json.load(open(f'{D}/attempt-drawn.json'))}
order = [r['address'] for r in json.load(open(f'{D}/attempt-drawn.json'))]

def batch_of(path):
    return os.path.basename(path)[len('keeps-'):-len('.json')]

keep_batch = {}
for f in sorted(glob.glob(f'{D}/keeps-*.json')):
    for a in json.load(open(f)):
        keep_batch[a] = batch_of(f)
disc_set = set()
for f in glob.glob(f'{D}/discards-*.json'):
    for d in json.load(open(f)):
        disc_set.add(d['address'] if isinstance(d, dict) else d)
keeps = [a for a in order if a in keep_batch]
discards = [a for a in order if a in disc_set and a not in keep_batch]
corrected = [a for a in order if a in disc_set and a in keep_batch]
assert len(keeps) + len(discards) == len(order), (len(keeps), len(discards), len(order))

def row_for(a, n):
    t = json.load(open(f'{D}/var-table-{n}.json'))
    for r in t['rows']:
        if r['address'] == a:
            return r
    return None

payload = {}
missing_rows = []
tb = tv = 0
for a in keeps:
    r = row_for(a, keep_batch[a])
    if r is None:
        missing_rows.append(a)
        continue
    b, v = r['baseline'], r['variant']
    tb += b['cand_text_bytes']; tv += v['cand_text_bytes']
    payload[a] = {
        'census_row': True,
        'source': att[a]['src'],
        'verdict': (f"PROMOTE C-semantic: standing restated under Task IJ6 readability rewrite "
                    f"(fw-opt route, gcc13@-Os): verdict {v['verdict']}, {v['comparable']} comparable, "
                    f"{v['failures']} failures, blocks {v['blocks_covered']}/{v['blocks_total']}, "
                    f"candidate .text {b['cand_text_bytes']} -> {v['cand_text_bytes']} B; rewrite holds "
                    f"the standing exactly (baseline {b['comparable']} comparable, {b['failures']} failures, "
                    f"blocks {b['blocks_covered']}/{b['blocks_total']})")}
json.dump(payload, open('decomp/cwork/adjudication-ij6.json', 'w'), indent=1, sort_keys=True)

# attempted size delta: last raw row per record across all var tables in
# batch order s,0..65 with b/c suffixes after their base batch
names = []
for f in glob.glob(f'{D}/var-table-*.json'):
    n = os.path.basename(f)[len('var-table-'):-len('.json')]
    if n.startswith('base') or n == 's-smoke':
        continue
    names.append(n)
def sortkey(n):
    m = re.match(r'(\d+)([a-z]?)$', n)
    if m: return (0, int(m.group(1)), m.group(2))
    return (1, 0, n)
latest = {}
for n in sorted(names, key=sortkey):
    t = json.load(open(f'{D}/var-table-{n}.json'))
    for r in t.get('rows', []):
        latest[r['address']] = r
ta = sum(latest[a]['baseline']['cand_text_bytes'] for a in order if a in latest)
va = sum(latest[a]['variant']['cand_text_bytes'] for a in order if a in latest)

# neutral parameters per keep, from the variant entry signature
NEUT = re.compile(r'^(a\d|arg\d)$')
neutral = {}
for a in keeps:
    src = open(f'{D}/variants/{a}.c').read()
    m = re.search(r'^uint32_t (?:fn|func)_\w+\(([^)]*)\)', src, re.M)
    params = [p.strip().split()[-1] for p in m.group(1).split(',') if p.strip() and p.strip() != 'void']
    neutral[a] = sum(1 for p in params if NEUT.match(p))

fig = {
    'attempted': len(order), 'keeps': len(keeps), 'discards': len(discards),
    'corrected_keeps': corrected,
    'discard_list': discards,
    'keeps_text_before': tb, 'keeps_text_after': tv, 'keeps_text_delta': tv - tb,
    'attempted_text_before': ta, 'attempted_text_after': va, 'attempted_text_delta': va - ta,
    'attempted_rows_missing': [a for a in order if a not in latest],
    'keeps_rows_missing': missing_rows,
    'neutral_params_total': sum(neutral.values()),
    'neutral_params_nonzero': {a: n for a, n in neutral.items() if n},
    'payload_records': len(payload),
}
json.dump(fig, open(f'{D}/ij6-figures.json', 'w'), indent=1, sort_keys=True)
print(json.dumps(fig, indent=1)[:1200])
