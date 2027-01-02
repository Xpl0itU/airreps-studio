#!/usr/bin/env python3
"""PR-P1-W8 legs 1/2/3: presence (package side), the 3 no-account
records, confinement — all recomputed from the shipped v9 package
bytes vs stock .10, independent of the W7 build-side accounts."""
import hashlib, json, os, sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
P3 = HERE.parent
DECOMP = P3.parent.parent.parent
sys.path.insert(0, str(DECOMP / "tools"))
for line in (Path.home() / "workspace/airreps/work/fota-keys.env").read_text().splitlines():
    line = line.strip()
    if line.startswith("export "):
        line = line[7:]
    if "=" in line and not line.startswith("#"):
        k, v = line.split("=", 1)
        os.environ[k.strip()] = v.strip()
import fota_pack as fp  # noqa: E402

cfg = fp.MODELS["865"]
bounds = cfg["bounds"]
kv = fp.key_iv()
BASE = fp.CM4_FLASH_BASE

seg_file = (P3 / "segment-w9.bin").read_bytes()
report = json.loads((P3 / "report-w9.json").read_text())
placed = json.loads((P3 / "placed-w9.json").read_text())
EXT = len(seg_file) - 0x19D000
ext_bounds = (bounds[0], bounds[1], bounds[2] + EXT, bounds[3] + EXT, bounds[4] + EXT)

ship = (P3 / "V310.1.865.10_custom_fota_v10.bin").read_bytes()
stock = (Path.home() / "workspace/airreps/firmware" / cfg["stock_pkg"]).read_bytes()
assert fp.digest(stock).hex() == cfg["stock_sha"], "stock pkg digest"
raw = fp.unpack(ship, kv, ext_bounds)
sraw = fp.unpack(stock, kv, bounds)
pkg_seg = raw[bounds[1]:bounds[2] + EXT]
stock_seg = sraw[bounds[1]:bounds[2]]

out = {}
out["package_sha256"] = hashlib.sha256(ship).hexdigest()
out["package_bytes"] = len(ship)
out["stock_package_sha256"] = hashlib.sha256(stock).hexdigest()
out["ext"] = EXT
out["pkg_segment_sha256"] = hashlib.sha256(pkg_seg).hexdigest()
out["pkg_segment_len"] = len(pkg_seg)
out["segment_file_sha256"] = hashlib.sha256(seg_file).hexdigest()
out["pkg_segment_equals_segment_file"] = pkg_seg == seg_file
out["stock_segment_sha256"] = hashlib.sha256(stock_seg).hexdigest()
out["stock_segment_len"] = len(stock_seg)

def sl(seg, addr, n):
    return seg[addr - BASE: addr - BASE + n]

# ---- Leg 1: presence, per record, on the packaged segment ----
change = {}
for e in report["change_set"]:
    change.setdefault(int(e["addr"], 16), []).append(e)
oa = {e["addr"].lower(): e for e in report["oa_rescue"]["placed"]}
rp = {e["addr"].lower(): e for e in report["rust_ports"]["placed"]}

def bw_target(b4):
    # Thumb B.W (T4) decode: returns target or None
    hw1, hw2 = int.from_bytes(b4[:2], "little"), int.from_bytes(b4[2:], "little")
    if (hw1 & 0xF800) != 0xF000 or (hw2 & 0xD000) != 0x9000:
        return None
    s = (hw1 >> 10) & 1
    imm10 = hw1 & 0x3FF
    j1 = (hw2 >> 13) & 1
    j2 = (hw2 >> 11) & 1
    imm11 = hw2 & 0x7FF
    i1 = 1 - (j1 ^ s)
    i2 = 1 - (j2 ^ s)
    imm = (s << 24) | (i1 << 23) | (i2 << 22) | (imm10 << 12) | (imm11 << 1)
    if s:
        imm -= 1 << 25
    return None  # caller adds pc

pres = {"in_span_present": 0, "in_span_stock_bytes": [], "relocated_ok": 0,
        "relocated_bad": [], "checked": 0}
for e in placed["in_span"]:
    a = int(e["addr"], 16)
    pres["checked"] += 1
    ent = change.get(a, [])
    rust = [x for x in ent if x["class"] == "source-rust"]
    if rust:
        span = max(x["span"] for x in rust)
        if sl(pkg_seg, a, span) != sl(stock_seg, a, span):
            pres["in_span_present"] += 1
        else:
            pres["in_span_stock_bytes"].append((e["addr"], "change_set rust span but bytes == stock"))
    else:
        # no change-set entry at entry: bytes present == stock bytes
        pres["in_span_stock_bytes"].append((e["addr"], "no change_set entry at entry"))
for e in placed["relocated"]:
    a = int(e["addr"], 16)
    cave = int(e["cave"], 16)
    span = e["cave_span"]
    pres["checked"] += 1
    thunk = sl(pkg_seg, a, 4)
    hw1, hw2 = int.from_bytes(thunk[:2], "little"), int.from_bytes(thunk[2:], "little")
    tgt = None
    if (hw1 & 0xF800) == 0xF000 and (hw2 & 0xD000) == 0x9000:
        s = (hw1 >> 10) & 1
        i1 = 1 - (((hw2 >> 13) & 1) ^ s)
        i2 = 1 - (((hw2 >> 11) & 1) ^ s)
        imm = (s << 24) | (i1 << 23) | (i2 << 22) | ((hw1 & 0x3FF) << 12) | ((hw2 & 0x7FF) << 1)
        if s:
            imm -= 1 << 25
        tgt = (a + 4) + imm
    body = sl(pkg_seg, cave, span)
    ok = (tgt == (cave | 1) or tgt == cave) and body != b"\xff" * span and len(body) == span
    if ok:
        pres["relocated_ok"] += 1
    else:
        pres["relocated_bad"].append({"addr": e["addr"], "cave": e["cave"],
                                      "thunk": thunk.hex(), "target": hex(tgt) if tgt else None,
                                      "body_erased": body == b"\xff" * span})
out["leg1_presence"] = pres

# ---- Leg 2: the 3 no-account records ----
three = {}
for a_hex in ("0x0828bc80", "0x0828be94", "0x08294ecc"):
    a = int(a_hex, 16)
    # census span from census file
    row = {"addr": a_hex}
    row["pkg_entry_32B"] = sl(pkg_seg, a, 32).hex()
    row["stock_entry_32B"] = sl(stock_seg, a, 32).hex()
    row["pkg_equals_stock_32B"] = row["pkg_entry_32B"] == row["stock_entry_32B"]
    row["in_report_rust_ports_placed"] = a_hex in rp
    row["in_report_oa_placed"] = a_hex in oa
    row["change_set_entries_at_addr"] = change.get(a, [])
    three[a_hex] = row
out["leg2_three"] = three

# ---- Leg 3: confinement, recomputed ----
def ranges(a, b):
    out_r, s = [], None
    for i in range(min(len(a), len(b))):
        if a[i] != b[i] and s is None:
            s = i
        elif a[i] == b[i] and s is not None:
            out_r.append((s, i)); s = None
    if s is not None:
        out_r.append((s, min(len(a), len(b))))
    return out_r

rr = ranges(stock_seg, pkg_seg[:len(stock_seg)])
declared = sorted((int(r["addr"], 16) - BASE, int(r["addr"], 16) - BASE + r["span"])
                  for r in report["change_set"])
merged = []
for a0, b0 in declared:
    if merged and a0 <= merged[-1][1]:
        merged[-1][1] = max(merged[-1][1], b0)
    else:
        merged.append([a0, b0])
outside = [(s, e) for s, e in rr if not any(a0 <= s and e <= b0 for a0, b0 in merged)]
tail = pkg_seg[len(stock_seg):]
out["leg3_confinement"] = {
    "diff_bytes_total": sum(e - s for s, e in rr),
    "diff_ranges": len(rr),
    "ranges_outside_change_set": len(outside),
    "bytes_outside_change_set": sum(e - s for s, e in outside),
    "outside_spans": [[hex(BASE + s), e - s] for s, e in outside][:20],
    "tail_bytes": len(tail),
    "tail_bytes_non_ff": sum(1 for x in tail if x != 0xFF),
    "declared_regions": len(report["change_set"]),
}
(HERE / "w10-bytes.json").write_text(json.dumps(out, indent=1))
print(json.dumps(out, indent=1)[:4000])
