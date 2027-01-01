#!/usr/bin/env python3
"""Task PZ2 mirror before/after driver: record 0x0825ef5c, capture
idx 113 (case 1000, cave 0x8327930), Python/ground-truth path only
(AE2RUN_CHAIN=0 + AE2RUN_GROUND_TRUTH=1, self-declaring harness --
reference only, never an adjudicator).

Smallest equivalent of PR-P1-W4's p1w4/replay.py (mirror mode),
because the W4 capture pickle was not loaded: the spec is rebuilt
from capture-0825ef5c.json (regs/pokes/case/cap/cand_addr, all plain
data) plus the capture's shared 64 KiB scratch image, extracted
from the pickle with pickletools (opcode parse only, no unpickling)
to image-0825ef5c-idx113.bin. Blobs are the W4 capture blobs.
Legs and the run_case call shape are replay.py's exactly:
identity (orig, CAND_ADDR=None), C pair (C blob, None),
R pair (R blob, CAND_ADDR=cave). Case index passed as 990000+113,
as in replay.py.

Usage: mirror_replay_0825ef5c.py <artefact-dir>
"""
import ast, json, os, sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parents[1]
ART = Path(sys.argv[1])
os.environ["AE2RUN_CHAIN"] = "0"
os.environ["AE2RUN_GROUND_TRUTH"] = "1"
os.environ.pop("NY_C_OPT", None)
os.environ.pop("NY_C_EXTRA", None)
sys.path.insert(0, str(DECOMP / "cwork/tools"))
sys.path.insert(0, str(DECOMP / "tools"))

import fn_diff_test as fdt
ft = fdt.ft
ADDR = 0x0825EF5C
IDX = 113
capj = [e for e in json.loads((ART / "capture-0825ef5c.json").read_text())
        if e["idx"] == IDX][0]
regs = [int(x) for x in capj["regs"]]
pokes = ast.literal_eval(capj["pokes"])
image = (ART / "image-0825ef5c-idx113.bin").read_bytes()
orig = (ART / "blob-0825ef5c-orig.bin").read_bytes()
cb = (ART / "blob-0825ef5c-c.bin").read_bytes()
rb = (ART / "blob-0825ef5c-r.bin").read_bytes()
print("spec: case", capj["case"], "cap", capj["cap"], "regs",
      [hex(r) for r in regs], "pokes", pokes,
      "call_model", capj["call_model"], "cand_addr",
      hex(capj["cand_addr"]),
      "captured:", capj["leg"], capj["status"], capj["detail"])
for label, cand, ca in [("identity", orig, None), ("C pair", cb, None),
                        ("R pair", rb, capj["cand_addr"])]:
    ft.CAND_ADDR = ca
    try:
        st, det = ft.run_case(orig, cand, ADDR, regs, image,
                              pokes, 990000 + IDX, cap=capj["cap"],
                              call_model=None)
    finally:
        ft.CAND_ADDR = None
    print(f"mirror {label}: {st} {det}")
