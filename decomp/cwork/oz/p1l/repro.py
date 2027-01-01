#!/usr/bin/env python3
"""OZ P1-L minimized reproduction (generic, corpus-a all-zero).

One fn_diff corpus-a case (all-zero: r0..r3 = 0, zero formed
image) run on stock / C twin / Rust port:
  mode "status": production daemon via ft.run_case (the
    adjudication route fn_diff itself uses).
  mode "values": Python ground-truth ae2._run_vma read-out
    of exit r0 per side (diagnosis only, AE2RUN_GROUND_TRUTH=1;
    no verdict is taken from this mode).
Usage: repro.py <addr_hex> <status|values>
Run with the decomp-tools venv python, cwd = decomp/.
"""
import json
import os
import sys
from pathlib import Path

DECOMP = Path.home() / "workspace/airreps/oz-wt/decomp"
sys.path.insert(0, str(DECOMP / "cwork/tools"))
sys.path.insert(0, str(DECOMP / "tools"))

import fn_diff_test as fdt  # noqa: E402

ft = fdt.ft


def main():
    addr = int(sys.argv[1], 16)
    mode = sys.argv[2]
    reg = fdt.registry()
    led = fdt.ledger()
    rec = fdt.resolve_record(addr, reg, led)
    orig, c_bytes, r_bytes = fdt.compile_candidates(addr, rec, reg)
    img = ft.IMAGE.read_bytes()
    struct = ft.derive(addr, rec["size"], img)
    prof = dict(ft.PROFILES)["all-zero"]
    image, pokes = ft.build_case(struct, "all-zero", prof, img)
    regs = list(ft.base_regs(struct))
    out = {"addr": f"0x{addr:08x}", "case": "corpus-a all-zero",
           "regs_in": regs, "rec": {k: rec.get(k) for k in
                                    ("size", "build", "c_src", "rs_src")}}
    if mode == "status":
        for name, cand in (("C", c_bytes), ("R", r_bytes)):
            st, detail = ft.run_case(orig, cand, addr, regs, image,
                                     pokes, 7)
            out[name] = {"status": st, "detail": detail}
    else:
        os.environ["AE2RUN_CHAIN"] = "0"
        os.environ["AE2RUN_GROUND_TRUTH"] = "1"
        import ae2_probe as ae2
        callees = ft._callees_for(orig, addr)
        out["callees_declared"] = [f"0x{c:08x}" for c in (callees or ())]
        for name, code in (("stock", orig), ("C", c_bytes),
                           ("R", r_bytes)):
            o, err, _ = ae2._run_vma(code, addr, regs, image, 7,
                                     pokes=pokes or None,
                                     callees=callees or None)
            if o is None:
                out[name] = {"error": err}
            else:
                out[name] = {"r0": f"0x{o[0][0]:08x}",
                             "sp": f"0x{o[1]:08x}",
                             "r4": f"0x{o[0][4]:08x}"}
    print(json.dumps(out, indent=1))


if __name__ == "__main__":
    main()
