#!/usr/bin/env python3
"""Task IH object-level byte compare: shipped (unprototyped)
vs corrected candidate .text under the chain's standalone
compile recipe (the fw_opt_driver recipe: cprobe section
build + ghidra_types.h include + the chain's BUILD_EXTRA
flags).  A byte-identical .text proves the correction is
candidate-neutral: no verdict anywhere can be an effect of
the fix's semantics.
"""
import hashlib
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))

import cprobe  # noqa: E402

EXTRA = ["-include", str(HERE / "ghidra_types.h"),
         "-fno-isolate-erroneous-paths-dereference",
         "-fno-delete-null-pointer-checks"]

JOBS = [
    ("0x08285538", "fn_08285538",
     DECOMP / "src/app/0828/app_fn_08285538.c",
     DECOMP / "cwork/ih-variants/app_fn_08285538.c"),
    ("0x082b2a48", "fn_082b2a48",
     DECOMP / "src/app/082b/app_fn_082b2a48.c",
     DECOMP / "cwork/ih-variants/app_fn_082b2a48.c"),
]


def section(cc_name, src, symbol, tag):
    cfg = dict(cprobe.COMPILERS[cc_name])
    cfg["extra"] = list(cfg.get("extra", [])) + EXTRA
    obj = cprobe.compile_obj(cfg, src, "-Os", tag)
    return cprobe.section_bytes(cfg, obj, symbol, tag + "_x")


def main():
    out = {}
    for addr, symbol, shipped, variant in JOBS:
        row = {}
        for cc in ("gcc13", "gcc15"):
            for kind, src in (("shipped", shipped),
                              ("corrected", variant)):
                tag = f"ih_{addr[2:]}_{cc}_{kind}"
                try:
                    data = section(cc, src, symbol, tag)
                    row[f"{cc}_{kind}"] = {
                        "bytes": len(data),
                        "sha256": hashlib.sha256(data).hexdigest(),
                    }
                except Exception as e:  # compile failure is data
                    row[f"{cc}_{kind}"] = {"error": str(e)[:300]}
        for cc in ("gcc13", "gcc15"):
            a, b = row.get(f"{cc}_shipped"), row.get(f"{cc}_corrected")
            if a and b and "sha256" in a and "sha256" in b:
                row[f"{cc}_identical"] = a["sha256"] == b["sha256"]
        out[addr] = row
    print(json.dumps(out, indent=1))
    (HERE.parent / "ih-bytecmp.json").write_text(
        json.dumps(out, indent=1) + "\n")


if __name__ == "__main__":
    main()
