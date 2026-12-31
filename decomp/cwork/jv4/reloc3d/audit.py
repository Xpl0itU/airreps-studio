#!/usr/bin/env python3
"""JV4 Phase 3c joint-segment audits:
A. recipe-vs-standing diff classification (3b method, both reports' spans).
B. thunk confinement: per rescue record, joint bytes outside
   [entry,entry+4) within the census span == stock; thunk decodes
   to the cave; cave tail beyond cave_span == stock.
C. reference audit (NXOA leg): reference_site_index on the joint
   segment; any target strictly inside a placed unit (in-span span
   or rescue cave blob) whose site lies outside that unit is
   reported; unit-start targets are legitimate entries."""
import json, sys
from pathlib import Path
WT = Path(__file__).resolve().parents[4]
sys.path.insert(0, str(WT/"decomp/tools"))
BASE = 0x081ca000
def norm(a): return int(a, 16)
stock = (WT/'decomp/cwork/jv4/segment/segment-stock.bin').read_bytes()
joint = (WT/'decomp/cwork/jv4/reloc3d/segment-joint.bin').read_bytes()
stand = (WT/'decomp/cwork/jv4/reloc/segment-standing2.bin').read_bytes()
cen = {f['address']: f['size'] for f in json.loads((WT/'decomp/census-s865.json').read_text())['functions']}
rj = json.loads((WT/'decomp/cwork/jv4/reloc3d/report-joint.json').read_text())
rs = json.loads((WT/'decomp/cwork/jv4/reloc/report-standing2.json').read_text())
out = {}
# A
ranges = []; i = 0
while i < len(joint):
    if joint[i] != stand[i]:
        j = i
        while j < len(joint) and joint[j] != stand[j]: j += 1
        ranges.append((i, j)); i = j
    else: i += 1
def spans(r):
    # the build's own declared change set (addr/span/class rows)
    return [(norm(x['addr'])-BASE, norm(x['addr'])-BASE+x['span'], x.get('class','')) for x in r['change_set']]
sp = spans(rj) + spans(rs)
unc = [(hex(BASE+i), hex(BASE+j), j-i) for (i, j) in ranges
       if not any(s < j and i < e for (s, e, _) in sp)]
out['diff_vs_standing'] = {'ranges': len(ranges), 'bytes': sum(j-i for i, j in ranges), 'unclassified': unc}
# B
bad = []
for x in rj['oa_rescue']['placed']:
    a = norm(x['addr']); c = norm(x['cave']); span = cen[a]
    if joint[a-BASE+4:a-BASE+span] != stock[a-BASE+4:a-BASE+span]:
        bad.append((x['addr'], 'span beyond thunk differs from stock'))
    hw = int.from_bytes(joint[a-BASE:a-BASE+2], 'little')
    hw2 = int.from_bytes(joint[a-BASE+2:a-BASE+4], 'little')
    if not ((hw & 0xF800) == 0xF000 and (hw2 & 0xD000) == 0x9000):
        bad.append((x['addr'], f'thunk halfwords {hw:#x} {hw2:#x} not B.W'))
    else:
        s = (hw >> 10) & 1; imm10 = hw & 0x3FF; j1 = (hw2 >> 13) & 1; j2 = (hw2 >> 11) & 1
        imm11 = hw2 & 0x7FF; i1 = 1 - (j1 ^ s); i2 = 1 - (j2 ^ s)
        imm = (s << 24) | (i1 << 23) | (i2 << 22) | (imm10 << 12) | (imm11 << 1)
        if imm & (1 << 24): imm -= (1 << 25)
        tgt = (a + 4 + imm) & ~1
        if tgt != c: bad.append((x['addr'], f'thunk target {tgt:#x} != cave {c:#x}'))
    cl = [r for r in json.loads((WT/'decomp/tools/jv4/oa-rescue-jv4.json').read_text()) if norm(r['entry']) == a][0]['cave_len']
    if joint[c-BASE+x['cave_span']:c-BASE+cl] != stock[c-BASE+x['cave_span']:c-BASE+cl]:
        bad.append((x['addr'], 'cave tail beyond cave_span differs from stock'))
out['thunk_confinement'] = {'rescue_checked': len(rj['oa_rescue']['placed']), 'violations': bad}
# C
import importlib.util
spec = importlib.util.spec_from_file_location('bs', WT/'decomp/tools/build_segment.py')
bs = importlib.util.module_from_spec(spec)
try:
    spec.loader.exec_module(bs)
    idx = bs.reference_site_index(joint, BASE)
except Exception as e:
    idx = None; out['reference_audit'] = {'error': str(e)[:200]}
if idx is not None:
    units = []  # NXOA leg scope: the rescue (relocated) units only
    for x in rj['oa_rescue']['placed']:
        c = norm(x['cave']); units.append((c, c+x['cave_span'], x['addr']+'@cave'))
    def owner(t):
        for s, e, n in units:
            if s <= t < e: return (s, e, n)
        return None
    viol = []
    # idx shape: inspect
    out['reference_audit'] = {'index_type': type(idx).__name__,
        'index_len': len(idx) if hasattr(idx, '__len__') else None,
        'sample': str(list(idx.items())[:1] if isinstance(idx, dict) else idx[:1])[:300]}
    words, branches = idx
    tgts = set(words) | set(branches)
    seen=set()
    for tv in tgts:
        for tgt in (tv & ~1,):
            if tgt in seen: continue
            seen.add(tgt)
            o = owner(tgt)
            if not o or tgt == o[0]: continue
            sites = words.get(tgt, []) + words.get(tgt | 1, []) + branches.get(tgt, [])
            outside = [s for s in sites if not (o[0] <= s < o[1])]
            if outside: viol.append({'target': hex(tgt), 'unit': o[2], 'outside_sites': [hex(s) for s in outside][:4]})
    out['reference_audit']['bare_interior_violations'] = viol
print(json.dumps(out, indent=1)[:2600])
(WT/'decomp/cwork/jv4/reloc3d/audit.json').write_text(json.dumps(out, indent=1))
