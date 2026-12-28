#!/usr/bin/env python3
"""Task IJ7 finish: (1) independent sample re-derivation of keeps
figures from the raw chunk files; (2) parameter naming accounting
over the 150 variants; (3) payload adjudication-ij7.json."""
import json, glob, os, random, re
D = os.path.dirname(os.path.abspath(__file__))
DECOMP = os.path.abspath(os.path.join(D, '..', '..'))
pop = {r['address']: r for r in json.load(open(os.path.join(D, 'population.json')))}
keeps = json.load(open(os.path.join(D, 'keeps.json')))

# ---- (1) sample re-derivation, independent of final_gate.py ----
base = {}
for fn in sorted(glob.glob(os.path.join(D, '..', 'ij5', 'base-table-*.json'))) + \
          sorted(glob.glob(os.path.join(D, 'base-table-*.json'))):
    for r in json.load(open(fn)).get('rows', []):
        base[r['address']] = r['baseline']
for a, e in json.load(open(os.path.join(D, 'driver-base.json'))).items():
    if 'baseline' in e:
        base.setdefault(a, e['baseline'])
var = {}
for fn in sorted(glob.glob(os.path.join(D, 'driver-var-*.json'))):
    var.update(json.load(open(fn)))
rng = random.Random(20270104)
sample = rng.sample(keeps, 15)
mism = []
kmap = {k['address']: k for k in keeps}
for k in sample:
    a = k['address']; b = base[a]; v = var[a]
    for src, ent in (('baseline', b), ('variant', v)):
        for f in ('comparable', 'failures', 'blocks_covered', 'blocks_total', 'cand_text_bytes'):
            if k[src][f] != ent[f]:
                mism.append((a, src, f, k[src][f], ent[f]))
    if k['variant']['byte_identical'] != v['byte_identical']:
        mism.append((a, 'variant', 'byte_identical'))
print('sample re-derivation:', len(sample), 'records, mismatches:', mism)

# ---- (2) parameter naming accounting ----
def entry_span(text, sym):
    m = re.search(r"\b" + re.escape(sym) + r"\s*\(", text)
    start = text.rfind("\n", 0, m.start()) + 1
    i = text.index("{", m.end()); depth = 0; j = i
    while j < len(text):
        if text[j] == "{": depth += 1
        elif text[j] == "}":
            depth -= 1
            if depth == 0: return text[start:j + 1]
        j += 1
acct = {}
tot = {'renamed': 0, 'neutral_used': 0, 'neutral_unused': 0}
wrapper_records = []
for k in keeps:
    a = k['address']
    sym = pop[a]['symbol'] or f"fn_{a[2:]}"
    text = open(os.path.join(D, 'variants', a + '.c')).read()
    span = entry_span(text, sym)
    sig = span[:span.index('{')]
    params = re.findall(r"uint32_t\s+(\w+)", sig)
    if sym in params: params.remove(sym)
    body = span[span.index('{'):]
    rec = {'params': params, 'renamed': 0, 'neutral_used': 0, 'neutral_unused': 0}
    for p in params:
        if re.fullmatch(r"a[0-3]", p):
            if re.search(r"\b" + p + r"\b", body):
                rec['neutral_used'] += 1
            else:
                rec['neutral_unused'] += 1
        else:
            rec['renamed'] += 1
    for f in tot: tot[f] += rec[f]
    acct[a] = rec
    if rec['neutral_used']:
        # wrapper/forwarding iff the body is a single ext_ call (optionally returned)
        stmts = [s.strip() for s in body.strip('{}').split(';') if s.strip()]
        ext_calls = re.findall(r"ext_\w+\(", body)
        if len(ext_calls) >= 1 and all(('ext_' in s) or s.startswith('return') or s == '' or s.startswith('(void)ext_') for s in stmts):
            wrapper_records.append(a)
json.dump(acct, open(os.path.join(D, 'param-names.json'), 'w'), indent=1)
nparam = sum(len(v['params']) for v in acct.values())
print('param accounting over', len(acct), 'records,', nparam, 'params:', tot)
print('neutral-used records:', sum(1 for v in acct.values() if v['neutral_used']),
      '| of those wrapper/forwarding:', len(wrapper_records))
json.dump(wrapper_records, open(os.path.join(D, 'param-wrapper-records.json'), 'w'), indent=1)

# ---- (3) payload ----
exc = set(json.load(open(os.path.join(D, 'baseline-tier-exceptions.json'))))
payload = {}
for k in keeps:
    a = k['address']; b = k['baseline']; v = k['variant']
    txt = (f"PROMOTE C-semantic (Task IJ7 readability rewrite, batch 2 under the maintainer's "
           f"2026-12-28 direction to rewrite the C-byte population too: shipped C-byte source "
           f"rewritten for readability with proper role naming; byte identity relinquished. "
           f"fw-opt formed adjudication at the C-semantic tier holds the baseline's figures "
           f"exactly: comparable {v['comparable']} == {b['comparable']}, failures 0, blocks "
           f"{v['blocks_covered']}/{v['blocks_total']} (baseline {b['blocks_covered']}/{b['blocks_total']}), "
           f"build {k['build']}; variant .text {v['cand_text_bytes']} B vs stock span "
           f"{pop[a]['size']} B (delta {k['byte_delta']:+d} B).")
    if v['byte_identical']:
        txt += (" The variant in fact still compiles byte-identical; the form is restated "
                "C-semantic per the IJ7 direction.")
    if a in exc:
        txt += (" Baseline tier note: the candidate carries undefined ext_ symbols, so the "
                "fw-opt driver's standalone section compile reports the baseline at the "
                "C-semantic tier (documented byte-identity caveat); the record's byte "
                "identity rests on its original linked proof, and the rewrite holds the "
                "baseline's formed figures exactly.")
    payload[a] = {'verdict': txt, 'census_row': a, 'source': pop[a]['src']}
json.dump(payload, open(os.path.join(DECOMP, 'cwork', 'adjudication-ij7.json'), 'w'), indent=1)
print('payload entries:', len(payload))
# byte-delta summary
ident = sum(1 for k in keeps if k['variant']['byte_identical'])
print('byte-identical in fact:', ident, '| differ:', len(keeps) - ident,
      '| net byte delta:', sum(k['byte_delta'] for k in keeps),
      '| placed:', sum(1 for k in keeps if k['placed_in_segment_build']))
