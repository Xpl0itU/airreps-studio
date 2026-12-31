#!/usr/bin/env python3
"""OY-A handler mechanism probe: stock-vs-stock identity pair
through ft_formed.run_case (daemon adjudication) for the two
fatal handlers 0x08267dd4 / 0x08267e20, with and without the
derived-constraint call_model {0x081E4F7A: [0]}.

pass = stock completes and matches itself; skip = stock leg
faults / does not return under the model (the crash path).
"""
import sys
from pathlib import Path

WT = Path("/home/hatch/workspace/airreps/oy-wt")
sys.path.insert(0, str(WT / "decomp" / "cwork" / "tools"))
sys.path.insert(0, str(WT / "decomp" / "tools"))

import ft_formed as ft  # noqa: E402

img = ft.IMAGE.read_bytes()
CHECK = 0x081E4F7A
SIZES = {0x08267DD4: 64, 0x08267E20: 70}
# formed-ish argument registers: message ptr, base ptr, len, aux
REGS = [0x0601B3D0 + 0x36, 0x0601B3D0, 0x204, 0x1423035C] + [0] * 9
SCRATCH = bytes(0x10000)

for addr, size in SIZES.items():
    code = img[addr - ft.FLASH: addr - ft.FLASH + size]
    for tag, model in (("plain-abstraction", None),
                       ("check-modelled-0", {CHECK: [0]}),
                       ("check-modelled-1", {CHECK: [1]})):
        st, detail = ft.run_case(code, code, addr, REGS, SCRATCH,
                                 {}, 424242, call_model=model)
        print(f"0x{addr:08x} {tag}: {st} :: {detail}", flush=True)
print("DONE")
