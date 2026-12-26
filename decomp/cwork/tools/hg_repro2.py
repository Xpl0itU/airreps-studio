#!/usr/bin/env python3
"""hg_repro2 — Task HG: overlay-leak conviction test.
Captures one case's run_case inputs on the Python
reference (gate harness, ground truth only), then calls
the daemon pair job with the identical inputs three
times in one daemon session. If the pooled code overlay
leaks a previous run's candidate bytes into the image
window, call 1 (pristine pool) passes and later calls
fail; a cold-pool control (AE2RUN_POOL=0) passes always.

Usage: hg_repro2.py 0xADDR CASE
"""
import json
import os
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
os.environ["AE2RUN_CHAIN"] = "0"
os.environ["AE2RUN_GROUND_TRUTH"] = "1"

import ft_formed as ft  # noqa: E402
import gi_formed  # noqa: E402
import fw_readjudicate as fwr  # noqa: E402

ft.BUILD_EXTRA_FLAGS = [
    "-fno-isolate-erroneous-paths-dereference",
    "-fno-delete-null-pointer-checks"]
ft.PREFIX_MOD4_2 = True
ft.VMA_LINK = True
ft.FRAME_RELATIVIZE = True
ft.ENTRY_APSR = 0
ft.JOINT_STEERING = True
ft.JOINT_MAX_DEPTH = 12
ft.JOINT_BUDGET = 48
ft.GI_EXT = True
ft.M1 = False

IMG = ft.IMAGE.read_bytes()
ADDR, WANT = sys.argv[1], int(sys.argv[2], 0)

pop = {}
for r in json.loads((HERE.parent / "population-gx-formed.json")
                    .read_text())["functions"]:
    pop[r["address"]] = r
rec = pop[ADDR]

CAP = {}
_real_run_case = ft.run_case


def spy(orig, cand, addr, regs, image, pokes, case, cap=40000,
        call_model=None, **kw):
    st, det = _real_run_case(orig, cand, addr, regs, image, pokes,
                             case, cap=cap, call_model=call_model)
    if case == WANT and "args" not in CAP:
        CAP["args"] = (orig, cand, addr, list(regs), image, pokes,
                       cap, call_model)
        CAP["python"] = (st, det)
    return st, det


ft.run_case = spy
gi_formed.run_case = spy
gi_formed.adjudicate_sized(ADDR, rec["prior"], IMG, fwr.MD,
                           rec["size"])
print(f"python case {WANT}: {CAP['python']}")
orig, cand, addr, regs, image, pokes, cap, call_model = CAP["args"]
print(f"orig len={len(orig)} cand len={len(cand)} "
      f"addr={addr:#x} span_pages orig="
      f"{(addr + len(orig) - 1) // 0x1000 - addr // 0x1000 + 1} "
      f"cand={(addr + len(cand) - 1) // 0x1000 - addr // 0x1000 + 1}")

os.environ["AE2RUN_CHAIN"] = "1"
for i in range(3):
    st, det = _real_run_case(orig, cand, addr, regs, image, pokes,
                             WANT, cap=cap, call_model=call_model)
    print(f"daemon call {i + 1}: ({st},{det!r})")
