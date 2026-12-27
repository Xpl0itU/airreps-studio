import sys
from pathlib import Path

def body_of(cand_path):
    text = Path(cand_path).read_text()
    end = text.index('*/') + 2
    return text[end:].lstrip('\n')

HDR = """/*
 * {name} — boot-region function at 0x{addr}, promoted to C
 * (Task HP, 2026-12-27). Tier C-semantic: {proof}
 * but no compiler in the ladder reproduces the
 * bytes, so the build keeps the .byte body in the band file;
 * this source is the proven-equivalent C form.
 * Candidate form: register-file simulation candidate (gen_band.py SIM backend).
 * Proof record: decomp/cwork/RESULTS-HP.md;
 * ledger: decomp/ledger-bootregion.json.
 */
"""
jobs = [
    ("boot_080061d0", "080061D0", "decomp/cwork/boot-ho/cand/boot_080061d0.c",
     "the call-stubbing differential against the original extent passes\n * (207 seeded cases (0 skipped): AAPCS registers + non-stack memory identical (call-stubbed model; steering contributed via 103 plan(s)); full block coverage 15/15; frame-private stack bytes differed in 207 case(s) (not gated, band model)),"),
    ("boot_08006424", "08006424", "decomp/cwork/boot-ho/cand/boot_08006424.c",
     "the call-stubbing differential agrees on the full case\n * family under the entry model recorded in RESULTS-HP item 1\n * (identity family 104 cases: the only divergences, 2, are\n * mechanically attributed to the entry value of r5 read across\n * the stubbed, never-returning call to 0x08006592; with that\n * entry value at the candidate model's 0 the family agrees\n * 104/104, the directed family 103/103, the steered family\n * 224/224; full block coverage 20/20),"),
    ("boot_080068b0", "080068B0", "decomp/cwork/boot-ho/cand/boot_080068b0.c",
     "the call-stubbing differential against the original extent passes\n * (104 seeded cases (0 skipped): AAPCS registers + non-stack memory identical (call-stubbed model); full block coverage 5/5; frame-private stack bytes differed in 104 case(s) (not gated, band model)),"),
]
for name, addr, cand, proof in jobs:
    out = HDR.format(name=name, addr=addr, proof=proof) + body_of(cand)
    Path(f"decomp/src/boot/{name}.c").write_text(out)
    print("wrote", name, len(out))
