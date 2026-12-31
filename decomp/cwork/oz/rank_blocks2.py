#!/usr/bin/env python3
"""OZ Phase 1-D re-rank: rank_blocks.py logic on measured sizes.

Reads oz-worklist-ranked.csv (committed Phase-0 ranking) plus
the P1-D compile-only measurements in p1d/size-<tag>.json, and
writes oz-worklist-measured.csv (all 495 rows).

Non-Block-5 rows are carried over unchanged. The operative
fragment pool is reconstructed exactly as rank_blocks.py built
it, the committed Blocks 1-3 packing is replayed and asserted
to reproduce both the committed pack_fragment choices and the
committed pool state (169 fragments / 6,107 B), and only then
are the measured Block-5 graduates classified (rank_blocks
block_of rules) and packed sequentially in gain order against
that remaining pool:
  blocked / failed-validation states -> Block 6
  still unmeasured (compile failure) -> stays Block 5
  fits_inseg 'no' vs remaining pool  -> Block 4
  validated-with-residue             -> Block 3
  tail question open                 -> Block 2
  otherwise                          -> Block 1
  packing overflow in Blocks 1-3     -> Block 4 (pack-overflow)
fit_size_used_B = min(standing, recipe) where both measured,
else the one measured size (same rule as build_worklist.py).
"""
import csv, json
from pathlib import Path

H = Path.home()
OZ = Path(__file__).parent
RANKED = OZ / "oz-worklist-ranked.csv"
SIZES = OZ / "p1d"
OACAVES = H / "workspace/airreps/oa-wt/decomp/cwork/oa/oa-caves.json"
ASSIGN = H / "workspace/airreps/jv4-wt/decomp/cwork/jv4/reloc/assignment.json"
OUT = OZ / "oz-worklist-measured.csv"
SUM = OZ / "oz-blocks-summary-measured.json"

rows = list(csv.DictReader(RANKED.open()))
assert len(rows) == 495, len(rows)
for r in rows:
    try: r['_gain'] = int(r['rs_before_insns'] or 0)
    except ValueError: r['_gain'] = 0

# --- fragment pool, identical derivation to rank_blocks.py ---
caves = [r for r in json.loads(OACAVES.read_text())['runs']
         if r['candidate_cave']]
used = [(int(s, 16), int(e, 16)) for (s, e, *_r)
        in json.loads(ASSIGN.read_text())['used_ranges']]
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
        if b - a >= 4: frags.append([a, b])

def best_fit_pack(r):
    """Sequential best-fit, exactly rank_blocks.py's inner loop.
    Returns True if packed (fragment consumed in place)."""
    size = int(r['fit_size_used_B'])
    fits = [(b - a, i) for i, (a, b) in enumerate(frags) if b - a >= size]
    if not fits:
        return False
    _, i = min(fits)
    a, b = frags[i]
    r['pack_fragment'] = hex(a)
    frags[i] = [a + size if (a + size) % 2 == 0 else a + size + 1, b]
    if frags[i][1] - frags[i][0] < 4: frags[i] = [0, 0]
    return True

# --- replay committed Blocks 1-3 packing; pool must land on
# the committed state (169 fragments / 6,107 B) ---
for blk in ('1', '2', '3'):
    cand = sorted((r for r in rows if r['block'] == blk),
                  key=lambda r: -r['_gain'])
    for r in cand:
        want = r['pack_fragment']
        r['pack_fragment'] = ''
        assert best_fit_pack(r), f"replay: {r['address']} no longer packs"
        assert r['pack_fragment'] == want, \
            f"replay: {r['address']} fragment {r['pack_fragment']} != committed {want}"
pool_frags = len([1 for a, b in frags if b > a])
pool_bytes = sum(b - a for a, b in frags if b > a)
pool_largest = max(b - a for a, b in frags if b > a)
assert (pool_frags, pool_bytes) == (169, 6107), (pool_frags, pool_bytes)

def truthy(v): return str(v).strip().lower() in ("true", "yes", "1")

# --- apply measurements to Block-5 rows ---
graduates = []
for r in rows:
    if r['block'] != '5':
        continue
    f = SIZES / f"size-{r['address'][2:]}.json"
    if not f.exists():
        r['pack_note'] = 'p1d: no measurement artefact'
        continue
    m = json.loads(f.read_text())
    stand, rec = m['standing'], m.get('recipe') or {}
    if stand['bytes'] is not None:
        r['size_standing_B'] = str(stand['bytes'])
        r['size_standing_source'] = \
            'p1d compile-only standing (oa_reloc/_link_extract cand_blob_bytes)'
    if rec.get('bytes') is not None:
        r['size_recipe_ny_B'] = str(rec['bytes'])
        r['size_recipe_source'] = \
            f"p1d compile-only NY recipe rs={m['rs_recipe']} (oa_reloc/_link_extract cand_blob_bytes)"
    errs = [f"{k}: {m[k]['error']}" for k in ('standing', 'recipe')
            if k in m and m[k].get('bytes') is None and 'error' in m[k]]
    if r['size_standing_B'] or r['size_recipe_ny_B']:
        r['size_source'] = 'measured-p1d'
    if errs:
        r['pack_note'] = 'p1d compile failure — ' + ' | '.join(errs)
    cands = [int(s) for s in (r['size_recipe_ny_B'], r['size_standing_B']) if s]
    if cands:
        r['fit_size_used_B'] = str(min(cands))
    graduates.append(r)

# --- classify graduates (rank_blocks block_of, fits against
# the remaining pool), then pack Blocks 1-3 in gain order ---
largest = max(b - a for a, b in frags if b > a)
for r in graduates:
    if r['blocked_class'] or r['validation_state'] in (
            'failed-not-fixed', 'fix-written-leg-owed', 'no-verdict'):
        r['block'] = '6'
    elif not r['fit_size_used_B']:
        r['block'] = '5'  # compile failed: size still unrecorded
    elif int(r['fit_size_used_B']) > largest:
        r['fits_inseg'] = 'no'
        r['fits_extended'] = 'yes' if int(r['fit_size_used_B']) <= 660220 else 'no'
        r['block'] = '4'
    else:
        r['fits_inseg'] = 'yes'
        r['fits_extended'] = ''
        if r['validation_state'] == 'validated-with-residue':
            r['block'] = '3'
        elif truthy(r['tail_affected']) or truthy(r['tail_unknown']):
            r['block'] = '2'
        else:
            r['block'] = '1'

packed_grads = 0
for blk in ('1', '2', '3'):
    cand = sorted((r for r in graduates if r['block'] == blk),
                  key=lambda r: -r['_gain'])
    for r in cand:
        if best_fit_pack(r):
            r['fits_inseg_fragment'] = r['pack_fragment']
            packed_grads += 1
        else:
            r['block'] = '4'
            r['pack_note'] = 'pack-overflow->extended'

summary = {}
for blk in range(1, 7):
    sub = [r for r in rows if r['block'] == str(blk)]
    summary[f'block{blk}'] = dict(
        n=len(sub), gain_insns=sum(r['_gain'] for r in sub),
        audio=sum(1 for r in sub if r['audio_subsystem'] == 'yes'),
        packed=sum(1 for r in sub if r['pack_fragment']))
summary['pool'] = dict(
    fragments=len([1 for a, b in frags if b > a]),
    bytes_left=sum(b - a for a, b in frags if b > a),
    after_b123_fragments=pool_frags, after_b123_bytes=pool_bytes,
    after_b123_largest=pool_largest)
summary['graduates'] = dict(
    measured=len([r for r in graduates if r['fit_size_used_B']]),
    packed_inseg=packed_grads,
    by_block={b: sum(1 for r in graduates if r['block'] == b)
              for b in ('1', '2', '3', '4', '5', '6')})
summary['total'] = len(rows)

cols = [c for c in rows[0].keys() if not c.startswith('_')]
with OUT.open('w', newline='') as fh:
    w = csv.DictWriter(fh, fieldnames=cols, extrasaction='ignore')
    w.writeheader()
    for r in sorted(rows, key=lambda r: (int(r['block']), -r['_gain'])):
        w.writerow(r)
SUM.write_text(json.dumps(summary, indent=1))
print(json.dumps(summary, indent=1))
