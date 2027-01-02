#!/usr/bin/env python3
"""W7 audit (b) final form: build-true audited spans (w7-spans).
A violator is an in-span entry whose overshoot region
[entry+census_span, entry+audited_span) contains an UNGUARDED
function start: not a census entry (the contained-entry guard
covers those), stock bytes = push/stmdb prologue, and a direct
branch target from a site outside the entry's audited region
(the 0x081CEE8C -> 0x081CEEA4 shape; JV3 0x081CBF6C precedent).
Reference index copied verbatim from w7_audit2.py /
tools/build_segment.py. Output: w7-audit3.json."""
import json, struct
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parents[2]
BASE = 0x81CA000
spans = json.loads((HERE / "w7-spans.json").read_text())["spans"]
census = {f["address"] for f in
          json.loads((DECOMP / "census-s865.json").read_text())["functions"]}
stock = (Path.home() / "workspace/airreps/firmware" /
         "unpacked_V310.1.865.10_fota.bin.raw").read_bytes()
SEG = stock[0xA8000:0xA8000 + 0x19D000]

import importlib.util
spec = importlib.util.spec_from_file_location("w7a2", HERE / "w7_audit2.py")
# w7_audit2 runs its audit on import; instead re-define the index
# by exec'ing only its function block:
src = (HERE / "w7_audit2.py").read_text()
block = src[src.index("# --- reference_site_index"):src.index("words, branches = reference_site_index")]
exec(block)
words, branches = reference_site_index(SEG, BASE)


def prologue(v):
    off = v - BASE
    hw = struct.unpack_from("<H", SEG, off)[0]
    if hw & 0xFE00 == 0xB400:
        return "push"
    if hw == 0xE92D:  # stmdb sp!, {...} first halfword
        return "stmdb"
    return None


violators, guard_covered = [], []
for a, v in sorted(spans.items()):
    if not v["oversize"]:
        continue
    ai = int(a, 16)
    lo, hi = ai + v["census_span"], ai + v["audited_span"]
    for cand in range(lo, hi, 2):
        if cand in census:
            guard_covered.append({"addr": a, "victim": hex(cand),
                                  "guard": "contained-entry"})
            continue
        p = prologue(cand)
        if not p:
            continue
        sites = branches.get(cand, []) + branches.get(cand | 1, [])
        ext = [s for s in sites if not ai <= s < hi]
        if ext:
            violators.append({"addr": a, "victim": hex(cand),
                              "prologue": p,
                              "external_branch_sites":
                                  [hex(s) for s in ext]})
print("(b) unguarded-victim violators:", json.dumps(violators, indent=1))
print("(b) census-covered overshoot victims:", len(guard_covered))
json.dump({"violators": violators,
           "guard_covered_census_victims": guard_covered},
          open(HERE / "w7-audit3.json", "w"), indent=1)
