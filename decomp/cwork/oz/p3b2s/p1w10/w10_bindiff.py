#!/usr/bin/env python3
"""OZ P3-B2 bindiff: v8 package vs stock .10, JV4 package/
bindiff.py method adapted to the extended bounds (CM4 diff
ranges checked against the final build report's change set;
the extension region beyond the standing segment end is
classified as the extended block). Requires FOTA env."""
import hashlib
import json
import sys
from pathlib import Path

sys.path.insert(0, "decomp/tools")
import fota_pack as fp  # noqa: E402
import nvdm_assemble as nv  # noqa: E402
import rofs_build as rb  # noqa: E402

HERE = Path("decomp/cwork/oz/p3b2s")
cfg = fp.MODELS["865"]
bounds = cfg["bounds"]
kv = fp.key_iv()
seg = (HERE / "segment-w9.bin").read_bytes()
EXT = len(seg) - 0x19D000
ext_bounds = (bounds[0], bounds[1], bounds[2] + EXT,
              bounds[3] + EXT, bounds[4] + EXT)
ship = (HERE / "V310.1.865.10_custom_fota_v10.bin").read_bytes()
stock = (Path.home() / "workspace/airreps/firmware"
         / cfg["stock_pkg"]).read_bytes()
assert fp.digest(stock).hex() == cfg["stock_sha"]
raw = fp.unpack(ship, kv, ext_bounds)
sraw = fp.unpack(stock, kv, bounds)


def ranges(a, b):
    out, s = [], None
    for i in range(min(len(a), len(b))):
        if a[i] != b[i] and s is None:
            s = i
        elif a[i] == b[i] and s is not None:
            out.append((s, i))
            s = None
    if s is not None:
        out.append((s, min(len(a), len(b))))
    return out


res = {"ship_sha256": hashlib.sha256(ship).hexdigest(),
       "ship_bytes": len(ship), "ext": EXT}
hr = ranges(stock[:0x1000], ship[:0x1000])
res["header"] = {"ranges": len(hr),
                 "bytes": sum(e - s for s, e in hr),
                 "spans": [[hex(s), e - s] for s, e in hr]}
names = ["DSP0", "CM4", "NVDM", "ROFS"]
report = json.load(open(HERE / "report-w9.json"))
base = fp.CM4_FLASH_BASE
declared = sorted((int(r["addr"], 16) - base,
                   int(r["addr"], 16) - base + r["span"])
                  for r in report["change_set"])
merged = []
for a, b in declared:
    if merged and a <= merged[-1][1]:
        merged[-1][1] = max(merged[-1][1], b)
    else:
        merged.append([a, b])
for i, name in enumerate(names):
    seg_b = raw[ext_bounds[i]:ext_bounds[i + 1]]
    sseg = sraw[bounds[i]:bounds[i + 1]]
    entry = {"sha256": hashlib.sha256(seg_b).hexdigest(),
             "stock_sha256": hashlib.sha256(sseg).hexdigest(),
             "bytes_len": len(seg_b), "stock_bytes_len": len(sseg)}
    if name == "CM4":
        rr = ranges(sseg, seg_b[:len(sseg)])
        entry["ranges"] = len(rr)
        entry["bytes"] = sum(e - s for s, e in rr)
        entry["ranges_outside_change_set"] = sum(
            1 for s, e in rr
            if not any(a <= s and e <= b for a, b in merged))
        entry["bytes_outside_change_set"] = sum(
            e - s for s, e in rr
            if not any(a <= s and e <= b for a, b in merged))
        by_class = {}
        for s, e in rr:
            cls = ("seam-range inside merged change set"
                   if any(a <= s and e <= b for a, b in merged)
                   else "unattributed")
            for r in report["change_set"]:
                a0 = int(r["addr"], 16) - base
                if a0 <= s and e <= a0 + r["span"]:
                    cls = r["class"]
                    break
            by_class[cls] = by_class.get(cls, 0) + (e - s)
        entry["diff_bytes_by_covering_class"] = by_class
        tail = seg_b[len(sseg):]
        entry["extension_region"] = {
            "bytes": len(tail),
            "bytes_differing_from_ff": sum(1 for x in tail
                                           if x != 0xFF)}
    else:
        rr = ranges(sseg, seg_b)
        entry["ranges"] = len(rr)
        entry["bytes"] = sum(e - s for s, e in rr)
    res[name] = entry
sr, cr = nv.parse_records(sraw, bounds), nv.parse_records(raw, ext_bounds)
changed = sorted(k.decode("ascii", "replace")
                 for k in set(sr) | set(cr) if sr.get(k) != cr.get(k))
res["nvdm"] = {"records_stock": len(sr), "records_custom": len(cr),
               "changed_records": changed,
               "fc06": cr.get(b"AB15\x00FC06\x00", b"").decode(
                   "ascii", "replace")}
contents = {}
for _e, content in rb.rofs_entries(raw[ext_bounds[3]:ext_bounds[4]]):
    _rid, name = rb.entry_key(_e)
    contents[name.decode()] = content
scontents = {}
for _e, content in rb.rofs_entries(sraw[bounds[3]:bounds[4]]):
    _rid, name = rb.entry_key(_e)
    scontents[name.decode()] = content
res["rofs"] = {"files": len(contents),
               "files_diff_vs_stock": sum(
                   1 for k in contents
                   if contents[k] != scontents.get(k))}
# W8 addition: tail (extension region) attribution — every
# non-FF tail byte must lie inside a declared change_set span.
cm4 = res["CM4"]
tail_seg = raw[ext_bounds[1]:ext_bounds[2]][len(sraw[bounds[1]:bounds[2]]):]
tail_base = len(sraw[bounds[1]:bounds[2]])
unattr = sum(1 for i, x in enumerate(tail_seg)
             if x != 0xFF and not any(a <= tail_base + i < b
                                      for a, b in merged))
cm4["extension_region"]["bytes_outside_change_set"] = unattr
(HERE / "p1w10" / "bindiff-w10.json").write_text(json.dumps(res, indent=1))
print(json.dumps(res, indent=1)[:3000])
