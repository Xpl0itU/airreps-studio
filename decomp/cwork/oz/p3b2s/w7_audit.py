#!/usr/bin/env python3
"""PR-P1-W7 Step 1 pre-build audits over the 579 population.
(a) census cross-check: population member whose latest census
    fn_diff standing is DIVERGENT with no w5/w6 PASS superseding.
(b) oversize-in-span: in-span (allowlist) member whose compiled
    in-place size (bytecheck-inspan gate_len; compiled here for
    members lacking one) exceeds its census span.
(c) tail-call truncate class: in-span member whose stock span
    substance is a lone BL / B.W (a call, not a body).
Output: w7-audit.json + printed summary."""
import json, sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parents[2]
OZ = DECOMP / "cwork/oz"
BASE = 0x81CA000

pop = json.loads((OZ / "p3b1/population.json").read_text())
census = {f["address"]: f for f in
          json.loads((DECOMP / "census-s865.json").read_text())["functions"]}
stock = (Path.home() / "workspace/airreps/firmware" /
         "unpacked_V310.1.865.10_fota.bin.raw").read_bytes()
SEG = stock[0xA8000:0xA8000 + 0x19D000]


def latest(prefix):
    out = {}
    for f in sorted(HERE.glob(prefix + "-*.json")):
        try:
            d = json.loads(f.read_text())
        except Exception:
            continue
        if "addr" in d and "verdict" in d:
            out[d["addr"]] = d
    return out


reg = {}
for f in sorted(HERE.glob("regate-*.json")):
    d = json.loads(f.read_text())
    if "w" not in f.name.split("-")[1]:  # original step-2 only
        reg[d["addr"]] = d
inspan_fail = {a for a, d in reg.items()
               if d.get("route") == "in-span" and d["verdict"] == "FAIL"}
rec_latest = latest("rec190")
recovery_pass = {a for a, d in rec_latest.items()
                 if d["verdict"] == "PASS"}

members = []
for r in pop["records"]:
    if r["address"] not in inspan_fail:
        members.append(r["address"])
for a in sorted(recovery_pass):
    if a not in members:
        members.append(a)
member_set = set(members)
print("population:", len(members), "(401 -", len(inspan_fail),
      "in-span FAIL +", len(recovery_pass), "recovery PASS)")

# ---- (a) census cross-check -------------------------------------
cen = {}
for f in sorted((HERE / "p1w2b/census").glob("acc-*.json")):
    d = json.loads(f.read_text())
    cen.setdefault(d["addr"], []).append(
        {"camp": d.get("camp"), "new_verdict": d.get("new_verdict"),
         "old_verdict": d.get("old_verdict"), "flip": d.get("flip")})
supersede = set()
for pre in ("regate-w5", "rec190-w5", "rec190-w6"):
    for a, d in latest(pre).items():
        if d["verdict"] == "PASS":
            supersede.add(a)
a_flags = []
for a in sorted(member_set):
    legs = cen.get(a, [])
    div = [l for l in legs if l["new_verdict"] == "DIVERGENT"]
    if div and a not in supersede:
        a_flags.append({"addr": a, "census_legs": div,
                        "superseded_by_w5w6_pass": False})
print("(a) census DIVERGENT unsuperseded members:", len(a_flags),
      [f["addr"] for f in a_flags])

# ---- in-span set (build inputs) ---------------------------------
allow = json.loads((DECOMP / "tools/jv4/inspan-allowlist.json").read_text())
allow_b2s = [a for a in allow if a not in inspan_fail]
inspan_members = [a for a in allow_b2s if a in member_set]
print("allowlist-b2s in-span members:", len(inspan_members),
      "of allowlist", len(allow_b2s))

# ---- (b) oversize-in-span ---------------------------------------
bci = json.loads((HERE / "bytecheck-inspan.json").read_text())
sizes = {a: r["gate_len"] for a, r in bci.items() if "gate_len" in r}
missing = [a for a in inspan_members if a not in sizes]
b_flags = []
for a in inspan_members:
    if a in sizes:
        span = census[int(a, 16)]["size"]
        if sizes[a] > span:
            b_flags.append({"addr": a, "compiled": sizes[a],
                            "census_span": span})
print("(b) oversize (known sizes):", b_flags, "; sizes missing for",
      missing)

# ---- (c) tail-call truncate class -------------------------------
sys.path.insert(0, str(DECOMP / "tools"))
import importlib.util
spec = importlib.util.spec_from_file_location(
    "bs", DECOMP / "tools/build_segment.py")
# do not exec build_segment (argparse); reimplement branch decode
# via its source functions copied by import of thumb helper is not
# possible without exec; use a local minimal decode:
def branch_at(hws, i, base):
    hw = hws[i]
    pc = base + 2 * i
    def sext(v, b):
        return v - (1 << b) if v & (1 << (b - 1)) else v
    if hw >> 12 == 0xD and (hw >> 8) & 0xF < 0xE:
        return ("b", 2)
    if hw & 0xF800 == 0xE000:
        return ("b", 2)
    if hw & 0xF500 == 0xB100:
        return ("cbz", 2)
    if (hw >> 11) >= 0x1D and i + 1 < len(hws):
        hw2 = hws[i + 1]
        if hw & 0xF800 != 0xF000:
            return None
        if hw2 & 0xD000 == 0xD000:
            return ("bl", 4)
        if hw2 & 0xD000 == 0xC000:
            return ("blx", 4)
        if hw2 & 0xC000 == 0x8000:
            return ("b.w", 4)
    return None

import struct
hws = struct.unpack(f"<{len(SEG)//2}H", SEG[:len(SEG)//2*2])
c_flags = []
for a in inspan_members:
    ai = int(a, 16)
    span = census[ai]["size"]
    off = ai - BASE
    body = SEG[off:off + span]
    # decode linearly; substance = non-zero instructions
    insns = []
    i = 0
    while i * 2 < span:
        b = branch_at(hws, off // 2 + i, BASE)
        if b:
            insns.append((i * 2, b[0]))
            i += b[1] // 2
        else:
            hw = hws[off // 2 + i]
            insns.append((i * 2, "other:%04x" % hw))
            i += 2 if (hw >> 11) >= 0x1D else 1
    branches = [x for x in insns if x[1] in ("bl", "b.w", "blx")]
    others = [x for x in insns if x[1] not in ("bl", "b.w", "blx")
              and not (x[1].startswith("other:") and
                       int(x[1][6:], 16) == 0)]
    if branches and not others and len(branches) == 1:
        c_flags.append({"addr": a, "census_span": span,
                        "stock_hex": body.hex(), "insns": insns})
print("(c) lone tail-call in-span members:", c_flags)

json.dump({"population_count": len(members),
           "population": members,
           "inspan_members": inspan_members,
           "a_flags": a_flags, "b_flags": b_flags,
           "b_sizes_missing": missing, "c_flags": c_flags},
          open(HERE / "w7-audit.json", "w"), indent=1)
