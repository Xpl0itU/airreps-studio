#!/usr/bin/env python3
"""P1-W2 identity control: stock bytes vs stock bytes at
cave 0x838fc08, corpus-b case set, through oa_fn_diff's own
relocation wrappers (run_pair_reloc with both blobs = the
stock slice; CAND_ADDR toggles to the cave for the
'candidate' side, which is byte-identical stock). Any
divergence convicts the instrument/daemon, not a record.
Also runs the same pair in-place (no CAND_ADDR)."""
import json, sys
sys.path.insert(0, "cwork/tools")
import fn_diff_test as fdt
import oa_fn_diff as oa  # noqa: F401  (installs nothing until main; wrappers replicated below)

ADDR, CAVE = 0x0828F5BC, 0x838FC08
ft = fdt.ft
rec = fdt.resolve_record(ADDR, fdt.registry(), fdt.ledger())
img = ft.IMAGE.read_bytes()
orig = img[ADDR - ft.FLASH: ADDR - ft.FLASH + rec["size"]]
struct, cases = fdt.boundary_cases(ADDR, rec, img, 160)

for label, cand_addr in (("in-place", None), ("at-cave", CAVE)):
    ft.CAND_ADDR = cand_addr
    try:
        rows, _min = fdt.exec_cases(ADDR, orig, orig, orig, struct, cases, img)
    finally:
        ft.CAND_ADDR = None
    tally = {}
    div = []
    for r in rows:
        tally[(r["c_status"], r["r_status"])] = tally.get((r["c_status"], r["r_status"]), 0) + 1
        if r["c_status"] != r["r_status"]:
            div.append(r)
    print(label, "cases", len(rows), "tally", {str(k): v for k, v in tally.items()},
          "divergent", len(div))
    for r in div[:5]:
        print(" DIV", json.dumps(r, default=str)[:400])
