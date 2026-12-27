#!/usr/bin/env python3
"""HF bench for the ft_formed.adjudicate batch path.

A/B: default (pair_batch engaged) vs --serial (ft_formed.
run_case wrapped, forcing _run_cases onto the serial loop).
Prints wall time + verdict + comparable count per record so
the two modes can be checked for identical outcomes.
"""
import json
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CWORK = DECOMP / "cwork"
sys.path.insert(0, str(CWORK / "tools"))
sys.path.insert(0, str(DECOMP / "tools"))
sys.path.insert(0, str(HERE))

import os
os.environ.setdefault("AE2RUN_HOST_OFF", "1")

import parity as P  # noqa: E402
import ft_formed as ft  # noqa: E402
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS  # noqa: E402

if "--serial" in sys.argv:
    orig_rc = ft.run_case

    def wrapped(*a, **kw):
        return orig_rc(*a, **kw)
    ft.run_case = wrapped

md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
md.detail = True
pay = json.loads((CWORK / "adjudication-gi.json").read_text())
for addr_s in ("0x081cb512", "0x081cba16"):
    t0 = time.perf_counter()
    res = ft.adjudicate(addr_s, pay[addr_s], P.IMG, md)
    dt = time.perf_counter() - t0
    print(f"ft {addr_s}: {dt:.2f} s "
          f"verdict={str(res.get('verdict'))[:40]} "
          f"comparable={res.get('comparable')}", flush=True)
