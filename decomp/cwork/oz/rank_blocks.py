#!/usr/bin/env python3
"""OZ Phase 0 ranking: block assignment + sequential best-fit cave packing.
Reproduces JV4 assign.py's operative fragment pool (see DERIVATION-P0A.md #1).
Ordering rule: safety gradient first (validation strength, blocked class,
tail-class openness), gain (rs_before insn weight) inside each block.
"""
import csv, json
from pathlib import Path

H = Path.home()
RAW = Path(__file__).with_name("oz-worklist-raw.csv")
OACAVES = H/"workspace/airreps/oa-wt/decomp/cwork/oa/oa-caves.json"
ASSIGN = H/"workspace/airreps/jv4-wt/decomp/cwork/jv4/reloc/assignment.json"
OUT = Path(__file__).with_name("oz-worklist-ranked.csv")
SUM = Path(__file__).with_name("oz-blocks-summary.json")

rows = list(csv.DictReader(RAW.open()))
assert len(rows) == 495, len(rows)

# --- fragment pool (operative list, cf. build_worklist.py) ---
caves = [r for r in json.loads(OACAVES.read_text())['runs'] if r['candidate_cave']]
used = [(int(s,16), int(e,16)) for (s,e,*_r) in json.loads(ASSIGN.read_text())['used_ranges']]
frags = []
for r in caves:
    s, e = int(r['start'],16), int(r['start'],16) + r['length']
    parts = [(s,e)]
    for us, ue in used:
        nxt = []
        for a,b in parts:
            if ue <= a or us >= b: nxt.append((a,b)); continue
            if us > a: nxt.append((a,us))
            if ue < b: nxt.append((ue,b))
        parts = nxt
    for a,b in parts:
        if a % 2: a += 1
        if b-a >= 4: frags.append([a,b])
pool_bytes = sum(b-a for a,b in frags)
pool_largest = max(b-a for a,b in frags)

def truthy(v): return str(v).strip().lower() in ("true","yes","1")

def block_of(r):
    if r['blocked_class'] or r['validation_state'] in (
        'failed-not-fixed','fix-written-leg-owed','no-verdict'):
        return 6  # Phase 2 testability classes
    if r['fits_inseg'] == 'unknown' or not r['fit_size_used_B']:
        return 5  # size unrecorded: measure first, then re-rank
    if r['fits_inseg'] == 'no':
        return 4  # extended segment block build
    if r['validation_state'] == 'validated-with-residue':
        return 3
    if truthy(r['tail_affected']) or truthy(r['tail_unknown']):
        return 2  # validated but tail-class question open: asm leg decisive
    return 1

for r in rows:
    r['block'] = block_of(r)
    r['pack_fragment'] = ''
    r['pack_note'] = ''
    try: r['_gain'] = int(r['rs_before_insns'] or 0)
    except ValueError: r['_gain'] = 0

# sequential best-fit packing across Blocks 1-3, gain-desc inside block
for blk in (1,2,3):
    cand = sorted((r for r in rows if r['block']==blk), key=lambda r: -r['_gain'])
    for r in cand:
        size = int(r['fit_size_used_B'])
        fits = [(b-a, i) for i,(a,b) in enumerate(frags) if b-a >= size]
        if not fits:
            r['block'] = 4; r['pack_note'] = 'pack-overflow->extended'
            continue
        _, i = min(fits)
        a, b = frags[i]
        r['pack_fragment'] = hex(a)
        frags[i] = [a+size if (a+size)%2==0 else a+size+1, b]
        if frags[i][1]-frags[i][0] < 4: frags[i] = [0,0]

summary = {}
for blk in range(1,7):
    sub = [r for r in rows if r['block']==blk]
    summary[f'block{blk}'] = dict(
        n=len(sub),
        gain_insns=sum(r['_gain'] for r in sub),
        audio=sum(1 for r in sub if r['audio_subsystem'] == 'yes'),
        packed=sum(1 for r in sub if r['pack_fragment']))
summary['pool'] = dict(fragments=len([1 for a,b in frags if b>a]) , initial_fragments=177,
                      initial_bytes=pool_bytes, largest_initial=pool_largest,
                      bytes_left=sum(b-a for a,b in frags if b>a))
summary['total'] = len(rows)

cols = list(rows[0].keys())
for extra in ('block','pack_fragment','pack_note'):
    if extra not in cols: cols.append(extra)
cols = [c for c in cols if not c.startswith('_')]
with OUT.open('w', newline='') as f:
    w = csv.DictWriter(f, fieldnames=cols, extrasaction='ignore')
    w.writeheader()
    for r in sorted(rows, key=lambda r: (r['block'], -r['_gain'])):
        w.writerow(r)
SUM.write_text(json.dumps(summary, indent=1))
print(json.dumps(summary, indent=1))
