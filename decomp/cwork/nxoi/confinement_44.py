#!/usr/bin/env python3
"""NX-OI confinement + thunk legs for the joint 44-record
segment, NX-OA SEG method: declared spans recomputed from MY
report-44.json oa_rescue rows (44 thunk spans + cave layout
spans); diff vs MY flag-off segment; thunks decoded via
build_segment.thumb_branch_target; span-rest vs stock segment
bytes (stock raw at corpus path, offset 0xA8000)."""
import hashlib, json, struct, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(DECOMP / "tools"))
import build_segment as bs
BASE = 0x81CA000
def sha(b): return hashlib.sha256(b).hexdigest()
def diff_ranges(a, b):
    out=[]; i=0; n=len(a)
    while i<n:
        if a[i]!=b[i]:
            j=i
            while j<n and a[j]!=b[j]: j+=1
            out.append((BASE+i, j-i)); i=j
        else: i+=1
    return out
def merge(spans):
    m=[]
    for a,b in sorted(spans):
        if m and a<=m[-1][1]: m[-1][1]=max(m[-1][1],b)
        else: m.append([a,b])
    return m
off=(HERE/"segment-off.bin").read_bytes()
seg=(HERE/"segment-tier1-44.bin").read_bytes()
assert len(off)==len(seg)
rep=json.loads((HERE/"report-44.json").read_text())
placed={p["addr"]:p for p in rep["oa_rescue"]["placed"]}
manifest={r["entry"]:r for r in json.loads((DECOMP/"cwork/oa/tier1/tier1-manifest.json").read_text())}
spans=[]
for addr_s,p in placed.items():
    a=int(addr_s,16); spans.append((a,a+4,"thunk"))
    for _n,at,sz in p["layout"]: spans.append((int(at,16), int(at,16)+sz, "cave"))
merged=merge([(a,b) for a,b,_ in spans])
dr=diff_ranges(seg, off)
outside=[[hex(s),n] for s,n in dr if not any(a<=s and s+n<=b for a,b in merged)]
# stock segment bytes for span-rest
stock_raw=(Path.home()/"workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw").read_bytes()
stock=stock_raw[0xA8000:0xA8000+len(seg)]
hws=struct.unpack(f"<{len(seg)//2}H", seg[:len(seg)//2*2])
thunks={}
for addr_s in sorted(placed):
    addr=int(addr_s,16); cave=int(placed[addr_s]["cave"],16)
    tgt=bs.thumb_branch_target(hws,(addr-BASE)//2,BASE)
    span=manifest[addr_s]["census_span"] if addr_s in manifest else None
    o=addr-BASE
    thunks[addr_s]={"thunk_bytes":seg[o:o+4].hex(),"decoded_target":hex(tgt) if tgt is not None else None,
                    "cave":placed[addr_s]["cave"],"target_is_cave":tgt==cave,
                    "span_rest_stock_identical": (seg[o+4:o+span]==stock[o+4:o+span]) if span else None}
out={"segment44_sha256":sha(seg),"off_sha256":sha(off),
     "placed":len(placed),"refused":len(rep["oa_rescue"]["refused"]),
     "diff_bytes_vs_off":sum(n for _,n in dr),"diff_ranges_vs_off":len(dr),
     "declared_spans_total":len(spans),
     "declared_thunk_spans":sum(1 for *_,k in spans if k=="thunk"),
     "declared_cave_layout_spans":sum(1 for *_,k in spans if k=="cave"),
     "ranges_outside_declared":outside,"confinement_pass":not outside,
     "thunks_all_target_cave":all(t["target_is_cave"] for t in thunks.values()),
     "span_rest_all_stock_identical":all(t["span_rest_stock_identical"] for t in thunks.values()),
     "thunks":thunks}
(HERE/"confinement-44.json").write_text(json.dumps(out,indent=1))
print(json.dumps({k:v for k,v in out.items() if k!="thunks"}, indent=1))
