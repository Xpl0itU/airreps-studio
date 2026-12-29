#!/usr/bin/env python3
"""Task NI — map the stock .8 (real-device harvest) vs .10 (corpus) CM4 delta
onto the S865 census.

Inputs (local only, never committed):
  ~/workspace/airreps/harvest-20261229/flash-full_0x000000-0x800000.bin        (.8, agent bud)
  ~/workspace/airreps/harvest-20261229/partner-flash-full_0x000000-0x800000.bin (.8, partner bud)
  ~/workspace/airreps/firmware/unpacked_V310.1.865.10_host-stock_fota.bin.raw   (.10 corpus image)
Inputs (committed, read from this repo):
  decomp/ledger.json, decomp/census-s865.json, decomp/ledger-bootregion.json,
  decomp/cwork/mz-benchmarks.csv, decomp/cwork/nc/nc-audio-census.json,
  public/firmware/custom/manifest.json
Output:
  decomp/cwork/ni-delta-map.json  (the machine-readable delta map + census overlap)
Prints a full text summary to stdout (the numbers RESULTS-NI.md quotes).

Method notes:
  CM4 segment: flash [0x1CA000, 0x367000) == corpus unpacked [0xA8000, 0x245000),
  VMA base 0x081CA000 (VMA = flash offset + 0x08000000).
  A "run" is a maximal run of consecutive differing bytes. A "region" clusters
  runs whose separating gap of identical bytes is <= GAP (headline GAP=0x1000).
"""
import hashlib, json, sys
from collections import Counter

H = '/home/hatch/workspace/airreps/harvest-20261229/'
F = '/home/hatch/workspace/airreps/firmware/'
ROOT = sys.argv[1] if len(sys.argv) > 1 else '.'

def rd(p):
    with open(p, 'rb') as f: return f.read()
def sha(b): return hashlib.sha256(b).hexdigest()

agent = rd(H + 'flash-full_0x000000-0x800000.bin')
partner = rd(H + 'partner-flash-full_0x000000-0x800000.bin')
unp = rd(F + 'unpacked_V310.1.865.10_host-stock_fota.bin.raw')

SEG_LEN = 0x19D000
VMA0 = 0x081CA000
a8 = agent[0x1CA000:0x367000]
a10 = unp[0xA8000:0x245000]
assert len(a8) == len(a10) == SEG_LEN
print('== source verification ==')
print('harvest .8  CM4 sha256:', sha(a8), '(NH: 470b2c63...)')
print('corpus  .10 CM4 sha256:', sha(a10), '(NH: cc95be57...)')
p8 = partner[0x1CA000:0x367000]
print('partner CM4 == agent CM4:', p8 == a8)
print('harvest boot [0,0x14000) sha256:', sha(agent[:0x14000]),
      '(corpus fixed boot file: f0860892...)')

# ---- byte diff -------------------------------------------------------------
diffpos = [i for i in range(SEG_LEN) if a8[i] != a10[i]]
ndiff = len(diffpos)
# prefix sums for per-span diff counts
pref = [0] * (SEG_LEN + 1)
ds = set(diffpos)
for i in range(SEG_LEN):
    pref[i + 1] = pref[i] + (1 if i in ds else 0)
def diffcount(lo, hi):  # segment offsets, clamped
    lo = max(0, lo); hi = min(SEG_LEN, hi)
    return pref[hi] - pref[lo] if hi > lo else 0

runs = []
i = 0
while i < len(diffpos):
    j = i
    while j + 1 < len(diffpos) and diffpos[j + 1] == diffpos[j] + 1: j += 1
    runs.append((diffpos[i], diffpos[j] + 1))  # [start, end) segment offsets
    i = j + 1
print(f'\n== raw diff ==\ndiffering bytes: {ndiff}  contiguous runs: {len(runs)}  (NH: 133,459 / 5,667)')

def cluster(gap):
    regs = []
    for s, e in runs:
        if regs and s - regs[-1][1] <= gap:
            regs[-1][1] = e
        else:
            regs.append([s, e])
    return regs

for g in (0x40, 0x100, 0x1000, 0x10000):
    r = cluster(g)
    print(f'gap<={g:#x}: {len(r)} regions; largest span {max(e-s for s,e in r):#x} bytes')

# The dense core: at gap<=0x100 the wholesale-changed mass is ONE cluster
# (133,170 of 133,459 diff bytes). Its first/last differing bytes are the
# exact boundaries. At gap<=0x1000 it merges with its sparse aprons into a
# 0x27e87-byte span of density 0.815 — the aprons are per-record scattered
# territory, so the core below is the gap<=0x100 cluster.
core100 = max(cluster(0x100), key=lambda se: diffcount(se[0], se[1]))
BS, BE = core100
print(f'\ndense core at gap<=0x100: flash {BS + 0x1CA000:#x}..{BE + 0x1CA000:#x} '
      f'span {BE - BS:#x} diff {diffcount(BS, BE)} density {diffcount(BS, BE)/(BE - BS):.4f}')

GAP = 0x1000
regions = cluster(GAP)
def flash(off): return off + 0x1CA000
def vma(off): return off + VMA0
print(f'\n== regions at headline gap {GAP:#x}: {len(regions)} ==')
region_rows = []
for s, e in regions:
    db = diffcount(s, e)
    region_rows.append({'seg_start': s, 'seg_end': e,
                        'flash_start': flash(s), 'flash_end': flash(e),
                        'vma_start': vma(s), 'vma_end': vma(e),
                        'span_bytes': e - s, 'diff_bytes': db,
                        'density': round(db / (e - s), 4)})
    print(f'  flash {flash(s):#08x}..{flash(e):#08x}  span {e-s:#x}  diff {db}  density {db/(e-s):.3f}')

# big region: the dense core defined above. NH's "0x23A000-0x26A000" was a
# rounded page-bucket range; the precise structure is this dense core plus a
# sparse apron (289 diff bytes outside the core, classified in section (4)).
big = {'seg_start': BS, 'seg_end': BE, 'flash_start': BS + 0x1CA000, 'flash_end': BE + 0x1CA000,
       'vma_start': BS + VMA0, 'vma_end': BE + VMA0, 'span_bytes': BE - BS,
       'diff_bytes': diffcount(BS, BE), 'density': round(diffcount(BS, BE) / (BE - BS), 4)}
print(f"\n== big region (dense core, gap<=0x100 cluster) ==\nflash {big['flash_start']:#x}..{big['flash_end']:#x} "
      f"VMA {big['vma_start']:#x}..{big['vma_end']:#x} span {big['span_bytes']:#x} "
      f"diff {big['diff_bytes']} density {big['density']}")
inbig = big['diff_bytes']
print(f'diff bytes inside big region: {inbig} ({inbig/ndiff*100:.2f}% of all); outside: {ndiff-inbig}')

# ---- census ----------------------------------------------------------------
ledger = json.load(open(f'{ROOT}/decomp/ledger.json'))
census = json.load(open(f'{ROOT}/decomp/census-s865.json'))
print(f"\n== census ==\nledger rows: {len(ledger)}  census functions: {len(census['functions'])}")
def form_norm(f):
    if f.startswith('dissolved'): return 'dissolved'
    if f.startswith('C-semantic'): return 'C-semantic'
    return f  # 'asm', 'C-byte'
recs = []
for key, r in ledger.items():
    addr = r['address']; size = r['size']
    lo = addr - VMA0; hi = lo + size
    dc = diffcount(lo, hi)
    inside = lo >= BS and hi <= BE
    overlap = lo < BE and hi > BS
    if dc == 0: cat = 'identical'
    elif inside: cat = 'in-big-region'
    elif overlap: cat = 'straddle-big-region'
    else: cat = 'scattered-diff'
    recs.append({'addr': addr, 'key': key, 'size': size, 'name': r.get('name'),
                 'form': form_norm(r['c_conversion']['form']),
                 'form_raw': r['c_conversion']['form'],
                 'diff_bytes': dc, 'category': cat, 'seg_lo': lo, 'seg_hi': hi})
active = [r for r in recs if r['form'] != 'dissolved']
print(f"active records: {len(active)}  dissolved: {len(recs)-len(active)}")
cat_all = Counter(r['category'] for r in recs)
cat_act = Counter(r['category'] for r in active)
print('all rows by category:', dict(cat_all))
print('active   by category:', dict(cat_act))
print('\nactive, category x standing:')
for cat in ('identical', 'in-big-region', 'straddle-big-region', 'scattered-diff'):
    sub = [r for r in active if r['category'] == cat]
    print(f'  {cat}: {len(sub)}  ', dict(Counter(r['form'] for r in sub)))
print('dissolved by category:', dict(Counter(r['category'] for r in recs if r['form'] == 'dissolved')))

# ---- populations -------------------------------------------------------------
import csv
ports = [row['address'] for row in csv.DictReader(open(f'{ROOT}/decomp/cwork/mz-benchmarks.csv'))]
man = json.load(open(f'{ROOT}/public/firmware/custom/manifest.json'))
m865 = next(m for m in man['models'] if m['stockVersion'].startswith('V310.1.865'))
placed = [p['addr'] for p in m865['rustPorts']['placed']]
contained = [p['addr'] if isinstance(p, dict) else p for p in m865['rustPorts']['containedAlternates']]
boot = json.load(open(f'{ROOT}/decomp/ledger-bootregion.json'))['functions']
nc = json.load(open(f'{ROOT}/decomp/cwork/nc/nc-audio-census.json'))
audio = {a: v for a, v in nc.items() if v.get('verdict') == 'AUDIO'}
print(f'\n== populations ==\nMZ ports: {len(ports)}  manifest placed: {len(placed)}  contained alternates: {len(contained)}  boot functions: {len(boot)}  NC audio: {len(audio)}')
by_addr = {r['addr']: r for r in recs}
def pop_report(name, addrs, note=''):
    c = Counter()
    missing = []
    for a in addrs:
        r = by_addr.get(int(a, 16) if isinstance(a, str) else a)
        if r is None: missing.append(a); c['not-in-ledger'] += 1
        else: c[r['category']] += 1
    print(f'  {name} (n={len(addrs)}): {dict(c)}' + (f'  missing: {missing}' if missing else '') + note)
    return c
pop_ports = pop_report('480 Rust ports (MZ)', ports)
pop_placed = pop_report('149 placed (manifest)', placed)
pop_cont = pop_report('contained alternates', contained)
pop_audio = pop_report('135 NC audio', list(audio.keys()))
print('  154 boot-region: all in boot region [0x08000000,0x08014000), byte-identical .8/.10 (sha above) -> identical: 154')
print('\nNC audio in-delta detail:')
for a, v in sorted(audio.items()):
    r = by_addr.get(int(a, 16))
    if r and r['category'] != 'identical':
        print(f"   {a} class={v.get('class')} standing={v.get('standing')} category={r['category']} diff_bytes={r['diff_bytes']} name={r['name']}")
print('NC audio classes of in-delta records:',
      dict(Counter(audio[a].get('class') for a in audio if by_addr.get(int(a, 16)) and by_addr[int(a, 16)]['category'] != 'identical')))
print('placed in-delta detail:')
for a in placed + contained:
    r = by_addr.get(int(a, 16))
    if r and r['category'] != 'identical':
        print(f"   {a} category={r['category']} diff_bytes={r['diff_bytes']} size={r['size']} name={r['name']}")
print('ports in-delta count by category:',
      dict(Counter(by_addr[int(a, 16)]['category'] for a in ports if by_addr.get(int(a, 16)))))

# ---- big region characterisation --------------------------------------------
inbig_recs = [r for r in recs if r['seg_lo'] >= BS and r['seg_hi'] <= BE]
overlap_recs = [r for r in recs if r['seg_lo'] < BE and r['seg_hi'] > BS]
print(f'\n== big region census content ==\nrecords fully inside: {len(inbig_recs)} '
      f'(active {sum(1 for r in inbig_recs if r["form"]!="dissolved")}, dissolved {sum(1 for r in inbig_recs if r["form"]=="dissolved")})')
print('  standings (active):', dict(Counter(r['form'] for r in inbig_recs if r['form'] != 'dissolved')))
named = [r for r in inbig_recs if r['name'] and not r['name'].startswith('fn_') and not r['name'].startswith('app_fn')]
print(f'  named (semantic) records inside: {len(named)}')
for r in named[:40]:
    print(f"   {r['key']} size={r['size']} form={r['form']} {r['name']}")
names = json.load(open(f'{ROOT}/decomp/names.json'))
mod_attr = Counter(); named_in_core = []
for k, v in names.items():
    try: a = int(k, 16)
    except ValueError: continue
    if big['vma_start'] <= a < big['vma_end']:
        mod_attr[v.get('module')] += 1
        if v.get('attribution') not in ('unassigned',) and v.get('module') != 'unassigned':
            named_in_core.append((k, v.get('module'), v.get('name')))
print('  names.json module attribution inside core:', dict(mod_attr))
print('  names.json non-unassigned entries inside core:', named_in_core)
print('  straddling records (category=straddle-big-region):')
for r in recs:
    if r['category'] == 'straddle-big-region':
        print(f"   {r['key']} size={r['size']} form={r['form']} diff_bytes={r['diff_bytes']} name={r['name']}")

# shift test: are .8 big-region bytes the .10 bytes relocated?
import random
def shift_test():
    random.seed(20261229)
    cand = [r for r in inbig_recs if r['size'] >= 48 and r['form'] != 'dissolved']
    step = max(1, len(cand) // 60)
    sample = cand[::step][:60]
    deltas = Counter(); found = 0; notfound = []
    for r in sample:
        needle = a10[r['seg_lo']:r['seg_hi']]
        pos = a8.find(needle)
        if pos >= 0:
            found += 1; deltas[pos - r['seg_lo']] += 1
        else:
            pos32 = a8.find(needle[:32])
            if pos32 >= 0:
                found += 1; deltas[pos32 - r['seg_lo']] += 1
            else: notfound.append(r['key'])
    print(f'\n== shift test: whole-span (or 32B head) exact search of .10 record bytes in .8 segment ==')
    print(f'sampled {len(sample)} records fully inside big region (size>=48): found {found}, not found {len(notfound)}')
    print('delta histogram (found_pos - orig_pos, segment offsets):', dict(deltas))
    if notfound: print('not found:', notfound[:20])
    # random windows
    wins = 0; wfound = 0; wdeltas = Counter()
    for _ in range(200):
        off = random.randrange(BS, BE - 48)
        pos = a8.find(a10[off:off + 48])
        wins += 1
        if pos >= 0: wfound += 1; wdeltas[pos - off] += 1
    print(f'random 48B windows from .10 big region: {wfound}/200 found verbatim anywhere in .8 segment; deltas: {dict(wdeltas)}')
    return {'sampled': len(sample), 'found': found, 'not_found': len(notfound),
            'deltas': {str(k): v for k, v in deltas.items()},
            'random_windows_found': wfound, 'random_windows_total': wins,
            'random_deltas': {str(k): v for k, v in wdeltas.items()}}
shift = shift_test()

# ---- scattered runs -----------------------------------------------------------
def ascii_ctx(b, lo, hi):
    s = ''.join(chr(c) if 32 <= c < 127 else '.' for c in b[max(0, lo):hi])
    return s
scat_runs = [(s, e) for (s, e) in runs if e <= BS or s >= BE]
print(f'\n== scattered runs outside big region: {len(scat_runs)} runs, {sum(e-s for s,e in scat_runs)} bytes ==')
import struct
scat_rows = []
byte_class = Counter(); ptr_delta_hist = Counter()
CORE_PTR_LO, CORE_PTR_HI = 0x0823A000, 0x0826A000
for s, e in scat_runs:
    cont = [r for r in recs if r['seg_lo'] < e and r['seg_hi'] > s]
    ctx10 = ascii_ctx(a10, s - 24, e + 24); ctx8 = ascii_ctx(a8, s - 24, e + 24)
    import re
    stamp = bool(re.search(r'\d{4}/\d{2}/\d{2}|\d{2}:\d{2}:\d{2}|V310\.1\.865\.\d+', ctx10 + ctx8))
    run_classes = Counter()
    for off in range(s, e):
        w = off & ~3
        v10, v8 = struct.unpack_from('<I', a10, w)[0], struct.unpack_from('<I', a8, w)[0]
        if stamp: c = 'build-stamp/version-string'
        elif CORE_PTR_LO <= v10 < CORE_PTR_HI and CORE_PTR_LO <= v8 < CORE_PTR_HI:
            c = 'pointer-into-changed-region'; ptr_delta_hist[v8 - v10] += 1
        elif 0x20000000 <= v10 < 0x20100000 and 0x20000000 <= v8 < 0x20100000:
            c = 'ram-address-literal'
        elif abs(v8 - v10) <= 16: c = 'small-delta-word (branch/literal adjustment class)'
        else: c = 'other-content-change'
        run_classes[c] += 1; byte_class[c] += 1
    scat_rows.append({'seg_start': s, 'seg_end': e, 'flash': flash(s), 'len': e - s,
                      'in_records': [r['key'] for r in cont],
                      'byte_classes': dict(run_classes),
                      'class': 'build-stamp/version-string' if stamp else 'other',
                      'ctx_10': ctx10, 'ctx_8': ctx8,
                      'hex_10': a10[s:e].hex(), 'hex_8': a8[s:e].hex()})
print('scattered byte classification:', dict(byte_class))
print('pointer-into-region deltas (v8-v10):', dict(ptr_delta_hist))
for sr in scat_rows:
    if sr['class'] == 'build-stamp/version-string' or sr['len'] >= 4:
        print(f"  flash {sr['flash']:#08x} len {sr['len']} classes={sr['byte_classes']} records={sr['in_records']}")
        print(f"     .10: ...{sr['ctx_10']}...")
        print(f"     .8 : ...{sr['ctx_8']}...")

# records carrying scattered diffs, named
scat_recs = [r for r in active if r['category'] == 'scattered-diff']
print(f'\nactive records with scattered diffs: {len(scat_recs)}')
for r in scat_recs:
    print(f"   {r['key']} size={r['size']} form={r['form']} diff_bytes={r['diff_bytes']} name={r['name']}")

# ---- artefact -------------------------------------------------------------------
out = {
 'task': 'NI', 'date': '2026-12-29',
 'inputs': {
   'stock_8': 'real-device parity harvest 2026-12-29, flash-full (agent bud); partner bud CM4 byte-identical',
   'stock_8_cm4_sha256': sha(a8), 'stock_10_cm4_sha256': sha(a10),
   'segment': 'CM4 flash [0x1CA000,0x367000) == VMA [0x081CA000,0x08367000)'},
 'diff': {'bytes': ndiff, 'contiguous_runs': len(runs), 'gap_threshold_headline': GAP,
          'regions_gap_0x1000': region_rows,
          'clusters_gap_0x100_count': len(cluster(0x100)),
          'big_region': big,
          'scattered_byte_classes': dict(byte_class),
          'pointer_delta_histogram': {str(k): v for k, v in ptr_delta_hist.items()}},
 'census_overlap': {
   'ledger_rows': len(recs), 'active': len(active),
   'active_by_category': dict(cat_act),
   'active_category_x_standing': {cat: dict(Counter(r['form'] for r in active if r['category'] == cat))
                                  for cat in ('identical', 'in-big-region', 'straddle-big-region', 'scattered-diff')},
   'dissolved_by_category': dict(Counter(r['category'] for r in recs if r['form'] == 'dissolved')),
   'populations': {
     'rust_ports_480_mz': dict(pop_ports),
     'placed_149_manifest': dict(pop_placed),
     'contained_alternates': dict(pop_cont),
     'boot_region_154': {'identical': 154, 'note': 'boot region byte-identical .8/.10 (sha f0860892...), outside CM4 segment'},
     'nc_audio_135': dict(pop_audio)}},
 'big_region_characterisation': {
   'records_fully_inside': len(inbig_recs),
   'active_inside': sum(1 for r in inbig_recs if r['form'] != 'dissolved'),
   'standings_active_inside': dict(Counter(r['form'] for r in inbig_recs if r['form'] != 'dissolved')),
   'shift_test': shift},
 'scattered_runs': scat_rows,
 'scattered_records_active': [{'addr': r['key'], 'size': r['size'], 'form': r['form'],
                               'diff_bytes': r['diff_bytes'], 'name': r['name']} for r in scat_recs],
 'straddle_records': [{'addr': r['key'], 'size': r['size'], 'form': r['form'],
                       'diff_bytes': r['diff_bytes'], 'name': r['name']}
                      for r in recs if r['category'] == 'straddle-big-region'],
}
with open(f'{ROOT}/decomp/cwork/ni-delta-map.json', 'w') as f:
    json.dump(out, f, indent=1)
print('\nwrote decomp/cwork/ni-delta-map.json')
