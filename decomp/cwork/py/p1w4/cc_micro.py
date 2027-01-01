#!/usr/bin/env python3
"""Micro-measure: compile_candidate raw vs ccache-hit cost for
the control record's C candidate, in-process."""
import os, sys, time
from pathlib import Path

os.environ["AE2RUN_CCACHE"] = "1"
PYWT = Path(__file__).resolve().parents[4]
sys.path.insert(0, str(PYWT / "decomp/cwork/tools"))
sys.path.insert(0, str(PYWT / "decomp/tools/gl"))
os.chdir(PYWT / "decomp")

import fn_diff_test as fdt
import cprobe

ADDR = 0x0834615C
reg = fdt.registry()
led = fdt.ledger()
rec = fdt.resolve_record(ADDR, reg, led)
src_text = (fdt.DEFF if False else (PYWT / "decomp") / rec["c_src"]).read_text()
sym = fdt.derive_symbol(src_text, ADDR, reg)
cname, opt = rec["build"].split("@")
cfg = dict(cprobe.COMPILERS[cname])
cfg["extra"] = list(cfg.get("extra", [])) + \
    ["-include", str(PYWT / "decomp/cwork/tools/ghidra_types.h")] + \
    list(fdt.ft.BUILD_EXTRA_FLAGS)
src = (PYWT / "decomp") / rec["c_src"]

for label, fn in (("raw", fdt.ORIG_COMPILE_RAW),
                  ("cached", fdt._cached_compile),
                  ("cached2", fdt._cached_compile)):
    t0 = time.perf_counter()
    data = fn(cfg, src, opt, sym, ADDR, rec["size"], "micro")
    print(f"{label}: {time.perf_counter() - t0:.3f}s "
          f"bytes={len(data)} sha={__import__('hashlib').sha256(data).hexdigest()[:16]}")
