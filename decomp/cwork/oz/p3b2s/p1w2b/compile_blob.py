#!/usr/bin/env python3
"""Compile 0x0828f5bc's Rust port exactly as oa_fn_diff does
(relocated at cave 0x838fc08) and dump the blob for disassembly."""
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parents[3]
sys.path.insert(0, str(DECOMP / "cwork/tools"))
sys.path.insert(0, str(DECOMP / "tools"))

import fn_diff_test as fdt  # noqa: E402
import oa_reloc  # noqa: E402
import cprobe  # noqa: E402

addr = 0x0828F5BC
cave = 0x838FC08
rec = fdt.resolve_record(addr, fdt.registry(), fdt.ledger())
print(rec)
RS = fdt._load_rs_driver()
fdt.RS = RS
RS.RS_ENTRY_SYMBOL = rec.get("rs_symbol")
reloc = oa_reloc.make_relocated_compile(RS, cave)
cname, opt = rec["build"].split("@")
cfg = dict(cprobe.COMPILERS[cname])
cfg["extra"] = list(cfg.get("extra", [])) + \
    ["-include", str(DECOMP / "cwork/tools/ghidra_types.h")] + \
    list(fdt.ft.BUILD_EXTRA_FLAGS)
data = reloc(cfg, DECOMP / rec["rs_src"], opt, rec["rs_symbol"],
             addr, rec["size"], f"lz_r_{addr:08x}")
out = HERE / "blob-0828f5bc-rust-cave.bin"
out.write_bytes(data)
print("wrote", out, len(data), "bytes")
