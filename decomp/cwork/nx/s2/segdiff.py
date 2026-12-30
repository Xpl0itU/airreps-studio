"""NX-S2 leg 4: in-situ diffs on unpacked segment images.
(a) v6 CM4 vs stock .10 CM4: every diff byte must lie inside the merged
    union of JV3 on-report-2.json's declared change_set regions.
(b) v6 CM4 vs v5 CM4: classify every diff range as one of
    - new-placement: inside a v6 change-set region whose addr is not in
      v5's change set (the 40-record placement delta class),
    - revert-08210a60: inside the 0x08210a60 span (v6 source restored the
      NB-S3 keep that NK reverted for v5; either direction, the span is
      the named class),
    - mp-module: inside the module region (module-*-source change-set
      entry, the C->Rust MagicPairing swap),
    - other: FINDING.
Also whole-image segment summaries (DSP0/NVDM/ROFS) for both pairs.
"""
import json, hashlib
from pathlib import Path
S2=Path('decomp/cwork/nx/s2')
BOUNDS=(0,688128,2379776,2510848,2715648)
NAMES=['DSP0','CM4','NVDM','ROFS']
BASE=0x81ca000

def segs(p):
    d=p.read_bytes()
    return {NAMES[i]: d[BOUNDS[i]:BOUNDS[i+1]] for i in range(4)}

def ranges(a,b):
    out=[]; start=None
    for i,(x,y) in enumerate(zip(a,b)):
        if x!=y and start is None: start=i
        if x==y and start is not None: out.append((start,i)); start=None
    if start is not None: out.append((start,len(a)))
    return out

def merge(regions):
    out=[]
    for s,e in sorted(regions):
        if out and s<=out[-1][1]: out[-1]=(out[-1][0],max(out[-1][1],e))
        else: out.append((s,e))
    return out

def inside(rng, merged):
    s,e=rng
    return any(ms<=s and e<=me for ms,me in merged)

def overlap_bytes(rng, merged):
    s,e=rng; n=0
    for ms,me in merged:
        n+=max(0,min(e,me)-max(s,ms))
    return n

v6=segs(S2/'v6-unpacked.raw'); stock=segs(S2/'stock-unpacked.raw'); v5=segs(S2/'v5-unpacked.raw')
rep2=json.loads(Path('decomp/cwork/jv3/on-report-2.json').read_text())
rep5=json.loads(Path('decomp/cwork/jv2/on-report.json').read_text())
cs2=[(int(c['addr'],16)-BASE, int(c['addr'],16)-BASE+c['span']) for c in rep2['change_set']]
cs5=[(int(c['addr'],16)-BASE, int(c['addr'],16)-BASE+c['span']) for c in rep5['change_set']]
m2=merge(cs2); m5=merge(cs5)
new_only=merge([r for r in cs2 if r not in cs5])
mod2=[(int(c['addr'],16)-BASE, int(c['addr'],16)-BASE+c['span']) for c in rep2['change_set'] if c['class'].startswith('module-')]
span_08210a60=[(int(c['addr'],16)-BASE, int(c['addr'],16)-BASE+c['span']) for c in rep2['change_set']+rep5['change_set'] if int(c['addr'],16)==0x08210a60]
print('v6 change_set regions', len(cs2), 'merged', len(m2))
print('v5 change_set regions', len(cs5), 'merged', len(m5))
print('module regions v6', [(hex(s+BASE),e-s) for s,e in mod2])
print('0x08210a60 spans (v6+v5 reports)', [(hex(s+BASE),e-s) for s,e in span_08210a60])

for pair, A, B in [('v6-vs-stock', v6, stock), ('v6-vs-v5', v6, v5)]:
    print(f'== {pair} ==')
    for n in NAMES:
        a,b=A[n],B[n]
        d=sum(1 for x,y in zip(a,b) if x!=y)
        print(f'segment {n}: len {len(a)}/{len(b)} diff_bytes={d} sha_equal={hashlib.sha256(a).hexdigest()==hashlib.sha256(b).hexdigest()}')

# (a) confinement
rs=ranges(v6['CM4'], stock['CM4'])
tot=sum(e-s for s,e in rs)
outside=[r for r in rs if not inside(r,m2)]
ob=sum(e-s for s,e in outside)
print(f'v6-vs-stock CM4: ranges={len(rs)} bytes={tot} outside_change_set_ranges={len(outside)} outside_bytes={ob}')
for s,e in outside: print(f'  OUTSIDE range flash {hex(s+BASE)}..{hex(e+BASE)} ({e-s} B)')

# (b) v6 vs v5 classification
rs=ranges(v6['CM4'], v5['CM4'])
tot=sum(e-s for s,e in rs)
cls={'new-placement':0,'revert-08210a60':0,'mp-module':0,'shared-hook-pointer':0,'other':0}
other=[]
for r in rs:
    n=r[1]-r[0]
    if overlap_bytes(r, span_08210a60)==n: cls['revert-08210a60']+=n
    elif overlap_bytes(r, mod2)==n: cls['mp-module']+=n
    elif overlap_bytes(r, new_only)==n: cls['new-placement']+=n
    elif overlap_bytes(r, m2)==n and overlap_bytes(r, m5)==n: cls['shared-hook-pointer']+=n
    else:
        cls['other']+=n; other.append(r)
print(f'v6-vs-v5 CM4: ranges={len(rs)} bytes={tot} by_class={cls}')
for s,e in other: print(f'  OTHER range flash {hex(s+BASE)}..{hex(e+BASE)} ({e-s} B)')
# is v6's 0x08210a60 span byte-equal to stock (revert) or to v5?
for s,e in span_08210a60:
    print(f'08210a60 span {hex(s+BASE)} len {e-s}: v6==stock {v6["CM4"][s:e]==stock["CM4"][s:e]} v6==v5 {v6["CM4"][s:e]==v5["CM4"][s:e]}')
