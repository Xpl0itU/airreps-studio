#!/usr/bin/env python3
"""OZ Phase 0-A worklist builder. Sources only, no rebuilds."""
import csv, io, json, re, collections
from pathlib import Path

H = Path.home()
OXCSV = H/"workspace/goals/airreps-studio-tigerbuilder-emulator-firmware-analysis/files/port-coverage.csv"
SNAP = H/"workspace/airreps/fork-rewrite/decomp/cwork/nb-benchmarks-snapshot6.csv"
LEDGER = H/"workspace/airreps/fork-rewrite/decomp/ledger.json"
OASIZES = H/"workspace/airreps/oa-wt/decomp/cwork/oa/oa-sizes.json"
OACAVES = H/"workspace/airreps/oa-wt/decomp/cwork/oa/oa-caves.json"
GUARD = H/"workspace/airreps/jv4-wt/decomp/cwork/jv4/segment/guard-refused-recipe.json"
ASSIGN = H/"workspace/airreps/jv4-wt/decomp/cwork/jv4/reloc/assignment.json"
RELOC_MD = H/"workspace/airreps/jv4-wt/decomp/cwork/jv4/RESULTS-RELOCATION-JV4.md"
PHASE2 = H/"workspace/airreps/oz-scratch-phase2.csv"  # plain `git show oc-census:decomp/cwork/oc/phase2-census.csv`
OUT = H/"workspace/airreps/oz-wt/decomp/cwork/oz/oz-worklist-raw.csv"

def norm(a):  # 0x81cb184 -> 0x081cb184
    return "0x%08x" % int(a, 16)

# --- base population: OX csv ---
lines = [l for l in OXCSV.read_text().splitlines(True) if not l.startswith('#')]
ox = list(csv.DictReader(io.StringIO(''.join(lines))))
sel = [x for x in ox if x['rust_state'] == 'ported' and x['placed_v7'] == 'no']
assert len(sel) == 495, len(sel)

# --- snapshot6 ---
snap = {r['address']: r for r in csv.DictReader(open(SNAP))}
# --- ledger ---
ledger = json.loads(LEDGER.read_text())
# --- OA sizes ---
oa_sizes = {r['addr']: r for r in json.loads(OASIZES.read_text())['records']}
# --- JV4 guard-refused sizes + assignment ---
guard = {norm(r['addr']): r for r in json.loads(GUARD.read_text())}
assign = {norm(r['addr']): r for r in json.loads(ASSIGN.read_text())['records']}
# --- JV4 disposition lists from relocation md ---
md = RELOC_MD.read_text()
no_cave = [norm(m) for m in re.findall(r'\| (0x[0-9a-f]+) \| — .*?REFUSED-NO-CAVE', md)]
gate_small = [norm(m) for m in re.findall(r'\| (0x[0-9a-f]+) \| .*?REFUSED-GATE', md)]
assert len(no_cave) == 42, len(no_cave)
assert len(gate_small) == 4, gate_small
jv4_disp = {}
for a in no_cave: jv4_disp[a] = 'no-cave-fit'
for a in gate_small: jv4_disp[a] = 'cleared-nothing-cave-too-small'
jv4_disp['0x0822f010'] = 'named-not-placed-0x0822f010'

# --- fragment pool: reproduce JV4 assign.py initial fragments ---
caves = [r for r in json.loads(OACAVES.read_text())['runs'] if r['candidate_cave']]
used = []
for (s, e, *_rest) in json.loads(ASSIGN.read_text())['used_ranges']:
    used.append((int(s, 16), int(e, 16)))
frags = []
for r in caves:
    s, e = int(r['start'], 16), int(r['start'], 16) + r['length']
    parts = [(s, e)]
    for us, ue in used:
        nxt = []
        for a, b in parts:
            if ue <= a or us >= b: nxt.append((a, b)); continue
            if us > a: nxt.append((a, us))
            if ue < b: nxt.append((ue, b))
        parts = nxt
    for a, b in parts:
        if a % 2: a += 1
        if b - a >= 4: frags.append((a, b))
frag_lens = sorted(b - a for a, b in frags)
frag_stats = dict(count=len(frags), bytes=sum(frag_lens), largest=frag_lens[-1])
print("FRAGMENTS", frag_stats)

def best_fit(size):
    cand = [(b - a, a) for a, b in frags if b - a >= size]
    if not cand: return None
    ln, a = min(cand)
    return "0x%08x" % a

# --- phase2 census ---
p2 = {r['address']: r for r in csv.DictReader(open(PHASE2))}

# --- blocked set (RESULTS-OC SS2/SS3, RESULTS-OI) ---
blocked = {}
for a in ['0x081cc2ac','0x081d014c','0x081df6e0','0x082d4b00','0x08361c0c',
          '0x08294340','0x082aeb40','0x081e6128']:
    blocked[a] = 'formed-state'
for a in ['0x0823ca1c','0x0825d514','0x0823cce8','0x082827a8','0x082deafc',
          '0x082dec90','0x0833b188','0x08309870','0x082d901c']:
    blocked[a] = 'ram-callee'
for a in ['0x08226c14','0x081d9e5c']:
    blocked[a] = 'geometry'
blocked['0x081dec34'] = 'corpus'  # OC: continuation call-model, no exact class; flagged in derivation

VMAP = [
    (lambda v: v.startswith('VALIDATED-WITH'), 'validated-with-residue'),
    (lambda v: v.startswith('VALIDATED (OE'), 'validated-after-fix'),
    (lambda v: v.startswith('VALIDATED'), 'validated'),
    (lambda v: v.startswith('FAILED'), 'failed-not-fixed'),
    (lambda v: v.startswith('NOT VALIDATED'), 'fix-written-leg-owed'),
    (lambda v: v == 'not recorded', 'no-verdict'),
]
def vstate(v):
    for f, s in VMAP:
        if f(v): return s
    return 'UNMAPPED:' + v

rows, disagreements = [], []
for x in sel:
    a = x['address']
    # sizes
    size_stand, size_stand_src = '', ''
    size_rec, size_rec_src = '', ''
    if a in oa_sizes:
        size_stand = oa_sizes[a]['audited_text_size']; size_stand_src = 'oa-sizes.json audited_text_size (gcc13@-Os)'
    if a in guard:
        if size_stand != '' and size_stand != guard[a]['standing_audited']:
            disagreements.append(f"{a}: standing size OA={size_stand} vs JV4 guard-refused standing_audited={guard[a]['standing_audited']}")
        if size_stand == '':
            size_stand = guard[a]['standing_audited']; size_stand_src = 'jv4 guard-refused-recipe.json standing_audited'
        size_rec = guard[a]['recipe_audited']; size_rec_src = 'jv4 guard-refused-recipe.json recipe_audited (NY recipe)'
    size_source = 'recorded' if (size_stand != '' or size_rec != '') else 'unrecorded'
    # census span
    led = ledger.get(a)
    census_span = led['size'] if led else (oa_sizes[a]['census_span'] if a in oa_sizes else '')
    if led is None:
        disagreements.append(f"{a}: absent from main ledger.json (OX 666th-port class if 0x081e672c)")
    # fit
    fits, frag, fit_size = 'unknown', '', ''
    if a in jv4_disp and jv4_disp[a] == 'no-cave-fit':
        fits = 'no'; fit_size = size_rec or size_stand
    elif a in gate_small:
        fits = 'no'; frag = assign[a].get('cave', '') if a in assign else ''
        fit_size = size_rec or size_stand
    else:
        cands = [int(s) for s in (size_rec, size_stand) if s != '']
        if cands:
            fit_size = min(cands)
            f = best_fit(fit_size)
            if f: fits, frag = 'yes', f
            else: fits = 'no'
    fits_ext = ''
    if fits == 'no':
        fits_ext = 'yes' if fit_size != '' and int(fit_size) <= 660220 else ('unknown' if fit_size == '' else 'no')
    # snapshot agreement check
    sn = snap.get(a)
    if sn:
        for oxk, snk in [('rs_before','rs_before_insns'), ('rs_after','rs_after_insns')]:
            if x[oxk] and sn[snk] and int(x[oxk]) != int(sn[snk]):
                disagreements.append(f"{a}: OX {oxk}={x[oxk]} vs snapshot6 {snk}={sn[snk]}")
    p = p2.get(a)
    rows.append({
        'address': a,
        'name': x['name'],
        'region': x['region'],
        'area': x['area'],
        'audio_subsystem': 'yes' if x['audio_class'] else 'no',
        'audio_class': x['audio_class'],
        'validation_state': vstate(x['validation']),
        'validation_raw': x['validation'],
        'placed_v5': 'yes' if x['in_v5'] == 'yes' else 'no',
        'jv4_disposition': jv4_disp.get(a, 'never-gated'),
        'size_standing_B': size_stand,
        'size_recipe_ny_B': size_rec,
        'size_source': size_source,
        'size_standing_source': size_stand_src,
        'size_recipe_source': size_rec_src,
        'census_span_B': census_span,
        'fit_size_used_B': fit_size,
        'fits_inseg': fits,
        'fits_inseg_fragment': frag,
        'fits_extended': fits_ext,
        'rs_before_insns': x['rs_before'],
        'rs_after_insns': x['rs_after'],
        'insn_gain_rs': (int(x['rs_before']) - int(x['rs_after'])) if (x['rs_before'] and x['rs_after']) else '',
        'oc_status': x['oc_status'],
        'tail_affected': p['affected'] if p else 'not-in-census',
        'tail_exits': p['tail_exits'] if p else '',
        'tail_unknown': 'yes' if p and ('UNKNOWN' in p['exits'] or 'UNKNOWN' in p['detector_notes']) else ('no' if p else ''),
        'coverage_state': (snap.get(a, {}).get('verify_before_verdict') or 'not-verified-in-snapshot6') if a in snap else 'not-in-snapshot6',
        'coverage_class': snap.get(a, {}).get('verify_before_class', '') if a in snap else '',
        'oa_refusal_subclass': oa_sizes[a].get('audit_subclass', '') if a in oa_sizes else '',
        'blocked_class': blocked.get(a, ''),
        'standing_placement_refusal': 'yes' if a == '0x081cbf6c' else '',
    })

with open(OUT, 'w', newline='') as f:
    w = csv.DictWriter(f, fieldnames=list(rows[0].keys())); w.writeheader(); w.writerows(rows)

cov = {
    'rows': len(rows),
    'validation': collections.Counter(r['validation_state'] for r in rows),
    'jv4_disp': collections.Counter(r['jv4_disposition'] for r in rows),
    'placed_v5_yes': sum(1 for r in rows if r['placed_v5'] == 'yes'),
    'size_any': sum(1 for r in rows if r['size_source'] == 'recorded'),
    'size_standing': sum(1 for r in rows if r['size_standing_B'] != ''),
    'size_recipe': sum(1 for r in rows if r['size_recipe_ny_B'] != ''),
    'rs_before': sum(1 for r in rows if r['rs_before_insns'] != ''),
    'rs_after': sum(1 for r in rows if r['rs_after_insns'] != ''),
    'tail_present': sum(1 for r in rows if r['tail_affected'] != 'not-in-census'),
    'tail_affected_true': sum(1 for r in rows if r['tail_affected'] == 'True'),
    'tail_unknown_yes': sum(1 for r in rows if r['tail_unknown'] == 'yes'),
    'fits_inseg': collections.Counter(r['fits_inseg'] for r in rows),
    'fits_extended': collections.Counter(r['fits_extended'] for r in rows),
    'blocked': collections.Counter(r['blocked_class'] for r in rows if r['blocked_class']),
    'audio_yes': sum(1 for r in rows if r['audio_subsystem'] == 'yes'),
    'frag_stats': frag_stats,
    'disagreements': disagreements,
}
print(json.dumps(cov, indent=1, default=str))
Path(str(OUT).replace('oz-worklist-raw.csv', 'coverage.json')).write_text(json.dumps(cov, indent=1, default=str))
