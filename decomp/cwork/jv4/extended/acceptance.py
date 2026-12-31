#!/usr/bin/env python3
"""Task JV4 Phase 5 acceptance: presence / round-trip /
confinement (extended bounds) / full bindiff vs stock .10
(NS method, extended) on artefact B's shipped bytes.
Requires FOTA env (source work/fota-keys.env)."""
import hashlib
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent.parent
ROOT = DECOMP.parent
sys.path.insert(0, str(DECOMP / "tools"))
import fota_pack as fp  # noqa: E402
import nvdm_assemble as nv  # noqa: E402
import rofs_build as rb  # noqa: E402

EXT = 132
cfg = fp.MODELS["865"]
bounds = cfg["bounds"]
ext_bounds = (bounds[0], bounds[1], bounds[2] + EXT,
              bounds[3] + EXT, bounds[4] + EXT)
kv = fp.key_iv()
CORPUS = Path.home() / "workspace/airreps/firmware"

b_pkg = (HERE / "V310.1.865.10_custom_fota_v7-extended.bin").read_bytes()
a_pkg = (ROOT / "public/firmware/custom/V310.1.865.10_custom_fota.bin").read_bytes()
stock_pkg = (CORPUS / cfg["stock_pkg"]).read_bytes()
assert fp.digest(stock_pkg).hex() == cfg["stock_sha"]
seg_ext = (HERE / "segment-ext.bin").read_bytes()

b_raw = fp.unpack(b_pkg, kv, ext_bounds)
a_raw = fp.unpack(a_pkg, kv, bounds)
s_raw = fp.unpack(stock_pkg, kv, bounds)
res = {"b_pkg_sha256": hashlib.sha256(b_pkg).hexdigest(),
       "b_pkg_bytes": len(b_pkg),
       "a_pkg_sha256": hashlib.sha256(a_pkg).hexdigest()}


def ranges(a, b):
    out, s = [], None
    for i in range(min(len(a), len(b))):
        if a[i] != b[i] and s is None:
            s = i
        elif a[i] == b[i] and s is not None:
            out.append((s, i)); s = None
    if s is not None:
        out.append((s, min(len(a), len(b))))
    return out


# presence + round-trip
b_cm4 = b_raw[ext_bounds[1]:ext_bounds[2]]
res["presence"] = {
    "packaged_cm4_sha256": hashlib.sha256(b_cm4).hexdigest(),
    "built_segment_sha256": hashlib.sha256(seg_ext).hexdigest(),
    "byte_identical": b_cm4 == seg_ext, "cm4_len": len(b_cm4)}
res["roundtrip"] = {"unpack_equals_saved_raw":
                    b_raw == (HERE / "raw-ext.bin").read_bytes(),
                    "raw_len": len(b_raw)}

# confinement under extended bounds: B CM4 vs stock CM4 over the
# common length, classified by report-ext's declared change set
# (segment offsets); the 132 B extension tail is the Tier-2 block.
report = json.loads((HERE / "report-ext.json").read_text())
base = fp.CM4_FLASH_BASE
declared = sorted((int(r["addr"], 16) - base,
                   int(r["addr"], 16) - base + r["span"])
                  for r in report["change_set"])
merged = []
for a0, b0 in declared:
    if merged and a0 <= merged[-1][1]:
        merged[-1][1] = max(merged[-1][1], b0)
    else:
        merged.append([a0, b0])
s_cm4 = s_raw[bounds[1]:bounds[2]]
rr = ranges(s_cm4, b_cm4)
outside = [(s, e) for s, e in rr
           if not any(a0 <= s and e <= b0 for a0, b0 in merged)]
by_class = {}
for s, e in rr:
    cls = "seam-range inside merged change set" \
        if any(a0 <= s and e <= b0 for a0, b0 in merged) else "unattributed"
    for r in report["change_set"]:
        a0 = int(r["addr"], 16) - base
        if a0 <= s and e <= a0 + r["span"]:
            cls = r["class"]; break
    by_class[cls] = by_class.get(cls, 0) + (e - s)
ext_tail_diff = sum(1 for i in range(EXT)
                    if b_cm4[0x19D000 + i] != 0xFF)
res["confinement_ext"] = {
    "cm4_diff_bytes_vs_stock_common_len": sum(e - s for s, e in rr),
    "cm4_diff_ranges": len(rr),
    "bytes_outside_change_set": sum(e - s for s, e in outside),
    "ranges_outside_change_set": len(outside),
    "diff_bytes_by_covering_class": by_class,
    "extension_tail_bytes": EXT,
    "extension_tail_non_ff_bytes": ext_tail_diff,
    "report_stock_confinement": report.get("stock_confinement")}

# B vs A segment diff (the delta this phase adds)
a_cm4 = a_raw[bounds[1]:bounds[2]]
rr_ba = ranges(a_cm4, b_cm4)
res["b_vs_a_cm4"] = {
    "ranges": [[hex(s), e - s] for s, e in rr_ba],
    "bytes": sum(e - s for s, e in rr_ba),
    "extension_region_classified": "Tier-2 block 0x8367000..0x8367084"}

# full bindiff vs stock .10 (NS method, extended bounds)
hr = ranges(stock_pkg[:0x1000], b_pkg[:0x1000])
res["header"] = {"ranges": len(hr),
                 "bytes": sum(e - s for s, e in hr),
                 "spans": [[hex(s), e - s] for s, e in hr]}
names = ["DSP0", "CM4", "NVDM", "ROFS"]
sb = [bounds, ext_bounds]
for i, name in enumerate(names):
    seg_b = b_raw[ext_bounds[i]:ext_bounds[i + 1]]
    seg_s = s_raw[bounds[i]:bounds[i + 1]]
    seg_a = a_raw[bounds[i]:bounds[i + 1]]
    rrs = ranges(seg_s, seg_b)
    res[name] = {"ranges_vs_stock": len(rrs),
                 "bytes_vs_stock": sum(e - s for s, e in rrs),
                 "sha256": hashlib.sha256(seg_b).hexdigest(),
                 "stock_sha256": hashlib.sha256(seg_s).hexdigest(),
                 "identical_to_a_segment": seg_b == seg_a}
# TLV 0x0012 mover table in B's header
import struct
hdr = b_pkg[:0x1000]
entries = [list(struct.unpack_from("<III", hdr, 0x136 + 12 * i))
           for i in range(4)]
res["mover_table_b"] = [[hex(x) for x in e] for e in entries]
# NVDM records (parse with each side's own bounds)
sr, cr = nv.parse_records(s_raw, bounds), nv.parse_records(b_raw, ext_bounds)
changed = sorted(k.decode("ascii", "replace") for k in set(sr) | set(cr)
                 if sr.get(k) != cr.get(k))
res["nvdm"] = {"records_stock": len(sr), "records_b": len(cr),
               "changed_records": changed,
               "fc06_value": cr[b"AB15\x00FC06\x00"].decode()}
# ROFS three-way
prov = rb.adopted_provenance()
uraw = fp.unpack((CORPUS / prov["adopted_from"]["package"]).read_bytes(),
                 kv, bounds)


def contents(r, bnd):
    return {name.decode(): c for _e, c in rb.rofs_entries(r[bnd[3]:bnd[4]])
            for _rid, name in [rb.entry_key(_e)]}


cc, sc, uc = contents(b_raw, ext_bounds), contents(s_raw, bounds), \
    contents(uraw, bounds)
cls = {"stock_identical": 0, "ultra_equal": 0, "ours": 0}
for n, d in cc.items():
    if n in sc and d == sc[n]:
        cls["stock_identical"] += 1
    elif n in uc and d == uc[n]:
        cls["ultra_equal"] += 1
    else:
        cls["ours"] += 1
res["rofs"] = {"files": len(cc), "classification": cls,
              "segment_sha256": res["ROFS"]["sha256"]}
print(json.dumps(res, indent=1))
(HERE / "acceptance.json").write_text(json.dumps(res, indent=1))
