#!/usr/bin/env python3
"""OZ P1-H: compile one record's C twin via fn_diff's own
compile path and disassemble the blob; the fix is proven at
the byte level iff the ext call is a BL (not a tail b.w)
with the frame still allocated. Usage: check_blob.py <addr>"""
import sys
from pathlib import Path

DECOMP = Path.home() / "workspace/airreps/oz-wt/decomp"
sys.path.insert(0, str(DECOMP / "cwork/tools"))
sys.path.insert(0, str(DECOMP / "tools"))

import fn_diff_test as fdt  # noqa: E402
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB  # noqa: E402

addr = int(sys.argv[1], 16)
rec = fdt.resolve_record(addr, fdt.registry(), fdt.ledger())
_orig, c_bytes, _r = fdt.compile_candidates(addr, rec, fdt.registry())
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB)
print(f"C blob {len(c_bytes)}B for 0x{addr:08x}:")
for i in md.disasm(c_bytes, addr):
    print(f"{i.address:#010x}: {i.mnemonic:8s} {i.op_str}")
