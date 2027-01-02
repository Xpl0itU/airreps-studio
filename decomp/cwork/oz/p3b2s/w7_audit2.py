#!/usr/bin/env python3
"""W7 audit (b)/(c) refined, over the build's actual in-span set
(B2 report rust_ports placed minus the 9 step-2 in-span FAILs).
(b) violator: compiled size > census span AND the overflow
    region holds a stock-referenced entry point (branch target
    or pointer word, reference_site_index copied verbatim from
    tools/build_segment.py) that is NOT itself a population
    member (the 0x081CEE8C / 0x081CEEA4 shape).
(c) lone tail-call substance, same set (stock decode as in
    w7_audit.py). Output: w7-audit2.json."""
import json, struct
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parents[2]
OZ = DECOMP / "cwork/oz"
BASE = 0x81CA000

audit = json.loads((HERE / "w7-audit.json").read_text())
members = set(audit["population"])
census = {f["address"]: f for f in
          json.loads((DECOMP / "census-s865.json").read_text())["functions"]}
stock = (Path.home() / "workspace/airreps/firmware" /
         "unpacked_V310.1.865.10_fota.bin.raw").read_bytes()
SEG = stock[0xA8000:0xA8000 + 0x19D000]

rep = json.loads((OZ / "p3b2/report-v8-ext.json").read_text())
reg = {}
for f in sorted(HERE.glob("regate-*.json")):
    d = json.loads(f.read_text())
    if "w" not in f.name.split("-")[1]:
        reg[d["addr"]] = d
inspan_fail = {a for a, d in reg.items()
               if d.get("route") == "in-span" and d["verdict"] == "FAIL"}
inspan_set = [x["addr"] for x in rep["rust_ports"]["placed"]
              if x["addr"] not in inspan_fail]
print("build in-span set:", len(inspan_set))

sizes = {}
bci = json.loads((HERE / "bytecheck-inspan.json").read_text())
sizes.update({a: r["gate_len"] for a, r in bci.items()
              if "gate_len" in r})
w7s = json.loads((HERE / "w7-inspan-sizes.json").read_text())
sizes.update({a: r["gate_len"] for a, r in w7s.items()
              if "gate_len" in r})
nosize = [a for a in inspan_set if a not in sizes]
print("in-span members without compiled size:", nosize)


# --- reference_site_index: verbatim from tools/build_segment.py
def _sext(v, bits):
    return v - (1 << bits) if v & (1 << (bits - 1)) else v


def thumb_branch_target(hws, i, base):
    hw = hws[i]
    pc = base + 2 * i
    if hw >> 12 == 0xD:
        if (hw >> 8) & 0xF < 0xE:
            return pc + 4 + (_sext(hw & 0xFF, 8) << 1)
        return None
    if hw & 0xF800 == 0xE000:
        return pc + 4 + (_sext(hw & 0x7FF, 11) << 1)
    if hw & 0xF500 == 0xB100:
        imm6 = (((hw >> 9) & 1) << 5) | ((hw >> 3) & 0x1F)
        return pc + 4 + (imm6 << 1)
    if (hw >> 11) >= 0x1D and i + 1 < len(hws):
        hw2 = hws[i + 1]
        if hw & 0xF800 != 0xF000:
            return None
        s = (hw >> 10) & 1
        j1 = (hw2 >> 13) & 1
        j2 = (hw2 >> 11) & 1
        i1 = 1 - (j1 ^ s)
        i2 = 1 - (j2 ^ s)
        if hw2 & 0xD000 == 0xD000:
            imm = (s << 24) | (i1 << 23) | (i2 << 22) \
                | ((hw & 0x3FF) << 12) | ((hw2 & 0x7FF) << 1)
            return pc + 4 + _sext(imm, 25)
        if hw2 & 0xD000 == 0xC000:
            imm = (s << 24) | (i1 << 23) | (i2 << 22) \
                | ((hw & 0x3FF) << 12) | ((hw2 & 0x7FE) << 1)
            return ((pc + 4) & ~3) + _sext(imm, 25)
        if hw2 & 0xC000 == 0x8000:
            if hw2 & 0x1000:
                imm = (s << 24) | (i1 << 23) | (i2 << 22) \
                    | ((hw & 0x3FF) << 12) | ((hw2 & 0x7FF) << 1)
                return pc + 4 + _sext(imm, 25)
            if (hw >> 6) & 0xF < 0xE:
                imm = (s << 20) | (j2 << 19) | (j1 << 18) \
                    | ((hw & 0x3F) << 12) | ((hw2 & 0x7FF) << 1)
                return pc + 4 + _sext(imm, 21)
    return None


def reference_site_index(seg, base):
    words = {}
    for off in range(0, len(seg) - 3, 4):
        v = int.from_bytes(seg[off:off + 4], "little")
        words.setdefault(v, []).append(base + off)
    hws = struct.unpack(f"<{len(seg) // 2}H",
                        seg[:len(seg) // 2 * 2])
    branches = {}
    i, n = 0, len(hws)
    while i < n:
        t = thumb_branch_target(hws, i, base)
        if t is not None:
            branches.setdefault(t, []).append(base + 2 * i)
        i += 2 if (hws[i] >> 11) >= 0x1D else 1
    return words, branches


words, branches = reference_site_index(SEG, BASE)

def sites_of(v):
    return (words.get(v, []) + words.get(v | 1, [])
            + branches.get(v, []) + branches.get(v | 1, []))

b_flags, b_contained = [], []
for a in inspan_set:
    ai = int(a, 16)
    span = census[ai]["size"]
    if a not in sizes or sizes[a] <= span:
        continue
    lo, hi = ai + span, ai + sizes[a]
    cand = set()
    for v in list(words) + list(branches):
        if lo <= v < hi:
            cand.add(v)
    for v in sorted(cand):
        ext = [s for s in sites_of(v) if not ai <= s < ai + sizes[a]]
        row = {"addr": a, "compiled": sizes[a], "census_span": span,
               "victim": hex(v), "external_sites": [hex(s) for s in ext]}
        if hex(v & ~1) in members or hex(v) in members:
            b_contained.append(row)
        elif ext:
            b_flags.append(row)
print("(b) violators:", b_flags)
print("(b) overflow over placed members (benign):", len(b_contained))

json.dump({"inspan_set": inspan_set, "nosize": nosize,
           "b_violators": b_flags, "b_contained_placed": b_contained},
          open(HERE / "w7-audit2.json", "w"), indent=1)
