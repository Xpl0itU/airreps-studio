#!/usr/bin/env python3
"""OW relayout — supplementary VMA leg for 0x08203e44.

The formed gate is vacuous for this record in BOTH layouts
(0 comparable: the original completes on no formed input —
its standing proof is the ae2_probe VMA ladder, Task GT:
semantic PASS, 8 seeded cases). This leg re-runs that exact
proof form through the production daemon
(ae2run_client.semantic_check_vma_rs — no Python
adjudication): stock-layout candidate (chain compile at the
stock entry) vs the shifted region slice, the latter with
cand_addr injected into the daemon job (run_job wrapper;
the OJ daemon honours cand_addr in VMA jobs as in pair
jobs). Writes vma-e44.json.

Run: AE2RUN_BIN=<production daemon> decomp-tools venv
     python vma_leg.py
"""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent.parent
sys.path.insert(0, str(DECOMP / "tools" / "gl"))
sys.path.insert(0, str(DECOMP / "cwork" / "tools"))
sys.path.insert(0, str(DECOMP / "tools"))

import ae2run_client as cl  # noqa: E402
import cprobe  # noqa: E402
import ft_formed as ft  # noqa: E402

ADDR, SIZE = 0x08203E44, 36
SRC = DECOMP / "src/app/0820/app_fn_08203e44.c"


def main():
    img = cprobe.IMAGE.read_bytes()
    orig = img[ADDR - cprobe.FLASH_OF_RAW0:
               ADDR - cprobe.FLASH_OF_RAW0 + SIZE]
    ft.VMA_LINK = True
    ft.PREFIX_MOD4_2 = True
    ft.BUILD_EXTRA_FLAGS = [
        "-fno-isolate-erroneous-paths-dereference",
        "-fno-delete-null-pointer-checks"]
    cfg = dict(cprobe.COMPILERS["gcc13"])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(DECOMP / "cwork/tools/ghidra_types.h")] + \
        list(ft.BUILD_EXTRA_FLAGS)
    stock_cand = ft.compile_candidate(cfg, SRC, "-Os",
                                      "fn_08203e44", ADDR, SIZE,
                                      "ow_e44_stock")
    stock = cl.semantic_check_vma_rs(orig, stock_cand, ADDR,
                                     cases=32)

    layout = json.loads((HERE / "layout.json").read_text())
    binb = (HERE / "region-shifted.bin").read_bytes()
    r = [x for x in layout["records"]
         if x["stock_addr"] == "0x08203e44"][0]
    cand = binb[r["blob_off"]:r["blob_off"] +
                r["compiled_text_bytes"]]
    caddr = int(r["shifted_addr"], 16)
    orig_run_job = cl.run_job

    def patched(job):
        job = dict(job)
        job["cand_addr"] = caddr
        return orig_run_job(job)

    cl.run_job = patched
    shifted = cl.semantic_check_vma_rs(orig, cand, ADDR,
                                       cases=32)
    out = {"address": "0x08203e44",
           "stock_layout": {"verdict": stock[0],
                            "detail": stock[1]},
           "shifted_layout": {"cand_addr": r["shifted_addr"],
                              "verdict": shifted[0],
                              "detail": shifted[1]}}
    (HERE / "vma-e44.json").write_text(json.dumps(out, indent=1))
    print(json.dumps(out, indent=1))
    assert stock[0] == shifted[0] == "PASS"
    assert stock[1] == shifted[1]


if __name__ == "__main__":
    main()
