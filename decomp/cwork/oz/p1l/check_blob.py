#!/usr/bin/env python3
"""OZ P1-L: compile C twin + Rust port via fn_diff's own compile path,
disassemble both blobs and the stock span; exit form (BL vs tail b.w)
is the verdict evidence. Usage: check_blob.py <addr>"""
import sys
from pathlib import Path
DECOMP = Path.home() / "workspace/airreps/oz-wt/decomp"
sys.path.insert(0, str(DECOMP / "cwork/tools")); sys.path.insert(0, str(DECOMP / "tools"))
import fn_diff_test as fdt
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB
addr = int(sys.argv[1], 16)
rec = fdt.resolve_record(addr, fdt.registry(), fdt.ledger())
print("rec:", {k: rec.get(k) for k in ("size","build","c_src","rs_src")})
orig, c_bytes, r_bytes = fdt.compile_candidates(addr, rec, fdt.registry())
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB)
for name, blob, base in (("stock", orig, addr), ("C", c_bytes, addr), ("Rust", r_bytes, addr)):
    if blob is None: print(f"{name}: None"); continue
    ins = list(md.disasm(blob, base))
    print(f"== {name} blob {len(blob)}B, {len(ins)} insns; last 14:")
    for i in ins[-14:]:
        print(f"  {i.address:#010x}: {i.mnemonic:8s} {i.op_str}")
    tails = [f"{i.address:#x}:{i.mnemonic} {i.op_str}" for i in ins if i.mnemonic in ("b.w","b","bx") ]
    print(f"  branch-insns: {tails}")
