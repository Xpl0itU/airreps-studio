#!/usr/bin/env python3
"""gen_dp — generate sim-backend candidates for arbitrary
address/size pairs (Task DP item 3: combined enclosing+fragment
units and standalone mini-functions whose ledger tier keeps them
out of gen_band's census filter). Reuses gen_band.Func/Sim.
Usage: gen_dp.py addr:size [addr:size ...]  (hex addr, dec size)
Output: cwork/dp/func_<addr>__<addr>.c
"""
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))

import gen_band  # noqa: E402

OUT = DECOMP / "cwork" / "dp"
OUT.mkdir(parents=True, exist_ok=True)


def gen(addr, size, lo=None):
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    fn = gen_band.Func(addr, size, md, lo=lo)
    name = f"func_{addr:08x}"
    sim = gen_band.Sim(fn)
    body, helpers = sim.render(name)
    extdecls = "".join(
        f"uint32_t ext_{t:08x}(uint32_t, uint32_t, uint32_t, "
        f"uint32_t);\n" for t in sorted(fn.ext_calls))
    dis = "\n".join(f" *   0x{i.address:08x}  {i.mnemonic} {i.op_str}"
                    for _, i in sorted(fn.insns.items()))
    src = f"""/*
 * {name} — S865 CM4 image, flash 0x{addr:08X}, {size} bytes.
 * GENERATED candidate (tools/gen_dp.py, gen_band sim backend)
 * from the original:
{dis}
 * Proof decides: this file converts nothing until the
 * differential ladder records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

{extdecls}{gen_band.HELPERS if helpers else ''}{body}"""
    p = OUT / f"{name}__{addr:08x}.c"
    p.write_text(src)
    print("wrote", p, "blocks", len(fn.blocks), "ext", sorted(fn.ext_calls))
    return p


if __name__ == "__main__":
    for arg in sys.argv[1:]:
        a, s = arg.split(":")
        try:
            gen(int(a, 16), int(s))
        except Exception as e:
            print(arg, "FAILED", type(e).__name__, e)
