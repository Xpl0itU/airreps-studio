#!/usr/bin/env python3
"""IJ6 baseline prep: (1) extract the 28 leftover baselines verbatim from
IJ4's raw base tables into ij6/base-table-s.json; (2) write baseline jobs
for the fresh draw of 170, in 6 batches; (3) write the smoke job (one
leftover record, fresh run)."""
import json, os

D = os.path.dirname(os.path.abspath(__file__))
CW = os.path.dirname(D)

def load(p):
    return json.load(open(os.path.join(CW, p)))

leftover = [r['address'] for r in json.load(open(os.path.join(D, 'leftover.json')))]
rows4 = {}
for fn in sorted(os.listdir(os.path.join(CW, 'ij4'))):
    if fn.startswith('base-table-') and fn.endswith('.json'):
        t = json.load(open(os.path.join(CW, 'ij4', fn)))
        for r in t['rows']:
            rows4[r['address']] = r
rows = []
for a in leftover:
    r = rows4[a]
    assert r['standing_match'], a
    rows.append(r)
json.dump({'complete': True, 'rows': rows, 'tool': 'fw-opt',
           'comment': 'IJ6 leftover baselines extracted verbatim from IJ4 raw base tables'},
          open(os.path.join(D, 'base-table-s.json'), 'w'), indent=1)
print('leftover baselines extracted:', len(rows))

pool = json.load(open(os.path.join(D, 'pool.json')))
B = 6
per = (len(pool) + B - 1) // B
for i in range(B):
    chunk = pool[i * per:(i + 1) * per]
    if not chunk:
        continue
    job = {'comment': f'Task IJ6 baseline batch {i}',
           'records': [{'address': r['address'], 'build': 'gcc13@-Os'} for r in chunk]}
    json.dump(job, open(os.path.join(D, f'base-job-{i}.json'), 'w'), indent=1)
    print(f'base-job-{i}: {len(chunk)} records')

smoke = {'comment': 'IJ6 smoke baseline (leftover)',
         'records': [{'address': leftover[0], 'build': 'gcc13@-Os'}]}
json.dump(smoke, open(os.path.join(D, 'base-job-smoke.json'), 'w'), indent=1)
print('smoke record:', leftover[0])
