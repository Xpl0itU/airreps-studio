#!/usr/bin/env python3
"""hy_gen — Task HY cross-row-fold candidate generation.

Regenerates the 0x081ca76c candidate (Task HT's folded
unit: entry 0x081ca76c, helper 0x081ca8da folded) with
the gen_band descent floor lowered from the helper
base 0x081ca6b4 to the pack-tail head 0x081ca5f6.

Why: block 0x081ca8c8 (the gradual-underflow arm)
exits only via `b #0x81ca5f6` (0x081ca8d2) into the
pack tail inside the SIBLING row 0x081ca518's span —
shared compiler tail-merging: both entries push
{r4,r5,r6,lr} and the tail's pop {r4,r5,r6,pc} exits
return through whichever entry's stacked LR is live.
Task HX trace-proved the original enters the block
and faults only in the pair runner's out-of-span
completion (PC := LR, LR clobbered to 0). Lowering
the descent floor renders the tail (blocks 0x081ca5f6,
0x081ca5fa, 0x081ca608, 0x081ca610, 0x081ca614,
0x081ca64c, 0x081ca67c, plus its bgt successor
0x081ca750) as ordinary internal blocks of this unit,
so the candidate executes the same code the original
executes in place under the widened
ft_formed.UNIT_LO_RECORDS floor. The sibling row
0x081ca518's standing is untouched (Task GY rule: a
unit proof converts only the row it adjudicates; the
sibling stands on its own Task HT proof).

Fold soundness gates A-F are Task HT's, re-checked
via ht_gen.check_gates + Sim construction. The tail
region contains no call instruction (verified over
the sibling's descent in the report), so no new
abstraction decision arises on either side.

Output: hy-gen/sim/*.c + population-hy.json +
hy-gen-report.json (incl. the render delta vs the
ht-gen candidate).
"""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"
sys.path.insert(0, str(HERE))

from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, \
    CS_MODE_MCLASS  # noqa: E402
import gen_band  # noqa: E402
import ht_gen  # noqa: E402

MD = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
MD.detail = True

ADDR = 0x081CA76C
UNIT_SIZE = 464
OLD_LO = 0x081CA6B4
NEW_LO = 0x081CA5F6
FOLD = {0x081CA8DA}
CENSUS_SPAN = 348


def main():
    out_dir = CW / "hy-gen" / "sim"
    out_dir.mkdir(parents=True, exist_ok=True)
    report = {}
    entry = {"address": f"0x{ADDR:08x}", "size": CENSUS_SPAN,
             "unit_size": UNIT_SIZE,
             "fold": [f"0x{t:08x}" for t in sorted(FOLD)],
             "lo_old": f"0x{OLD_LO:08x}",
             "lo_new": f"0x{NEW_LO:08x}"}
    try:
        plain = gen_band.Func(ADDR, UNIT_SIZE, MD, lo=OLD_LO)
        cur = gen_band.Func(ADDR, UNIT_SIZE, MD, lo=OLD_LO,
                            fold=FOLD)
        fn = gen_band.Func(ADDR, UNIT_SIZE, MD, lo=NEW_LO,
                           fold=FOLD)
    except Exception as e:
        entry["refusal"] = f"descent: {type(e).__name__}: {e}"
        report[f"0x{ADDR:08x}"] = entry
        (CW / "hy-gen-report.json").write_text(
            json.dumps(report, indent=1))
        print(json.dumps(report, indent=1))
        return 1
    refusal = ht_gen.check_gates(fn, plain)
    if refusal:
        entry["refusal"] = refusal
        report[f"0x{ADDR:08x}"] = entry
        (CW / "hy-gen-report.json").write_text(
            json.dumps(report, indent=1))
        print(json.dumps(report, indent=1))
        return 1
    try:
        sim = gen_band.Sim(fn)
    except Exception as e:
        entry["refusal"] = (f"gate F (delta): "
                            f"{type(e).__name__}: {e}")
        report[f"0x{ADDR:08x}"] = entry
        (CW / "hy-gen-report.json").write_text(
            json.dumps(report, indent=1))
        print(json.dumps(report, indent=1))
        return 1
    missing = [f"0x{b:08x}" for b in sorted(fn.blocks)
               if b not in sim.delta_in]
    if missing:
        entry["refusal"] = (f"gate F: blocks without a "
                            f"delta: {missing}")
        report[f"0x{ADDR:08x}"] = entry
        (CW / "hy-gen-report.json").write_text(
            json.dumps(report, indent=1))
        print(json.dumps(report, indent=1))
        return 1
    entry["blocks_old"] = len(cur.blocks)
    entry["blocks_new"] = len(fn.blocks)
    entry["blocks_added"] = [
        f"0x{b:08x}" for b in
        sorted(set(fn.blocks) - set(cur.blocks))]
    entry["ext_calls"] = [f"0x{t:08x}" for t in
                          sorted(fn.ext_calls)]
    name = f"fn_{ADDR:08x}"
    body, helpers = sim.render(name)
    extdecls = "".join(
        f"uint32_t ext_{t:08x}(uint32_t, uint32_t, "
        f"uint32_t, uint32_t);\n"
        for t in sorted(fn.ext_calls))
    dis = "\n".join(
        f" *   0x{i.address:08x}  {i.mnemonic} {i.op_str}"
        for _, i in sorted(fn.insns.items()))
    src = f"""/*
 * {name} — S865 CM4 image, flash 0x{ADDR:08X}, {UNIT_SIZE} bytes
 * (unit extent; census span {CENSUS_SPAN}).
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) with the Task HT fold of the
 * internal helper 0x081ca8da rendered as internal blocks,
 * and the Task HY cross-row fold: the descent floor is
 * 0x081ca5f6, the head of the shared pack tail inside the
 * sibling row 0x081ca518's span, so the gradual-underflow
 * block 0x081ca8c8's exit branch (0x081ca8d2) lands on
 * rendered internal blocks instead of leaving the unit.
 * From the original:
{dis}
 * Proof decides: this file converts nothing until ae2_probe
 * records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

{extdecls}{gen_band.HELPERS if helpers else ''}{body}"""
    fname = f"{name}__{ADDR:08x}.c"
    (out_dir / fname).write_text(src)
    entry["generated"] = f"cwork/hy-gen/sim/{fname}"
    entry["fold_blocks"] = len(fn.fold_blocks)
    pop = {"functions": [{
        "address": f"0x{ADDR:08x}", "size": CENSUS_SPAN,
        "prior": {
            "probe_source": f"cwork/hy-gen/sim/{fname}",
            "probe_semantic_build": "gcc13@-Os",
            "size_correction": {
                "census_span": CENSUS_SPAN,
                "adjudicated_span": UNIT_SIZE}}}]}
    (CW / "population-hy.json").write_text(
        json.dumps(pop, indent=1))
    report[f"0x{ADDR:08x}"] = entry
    (CW / "hy-gen-report.json").write_text(
        json.dumps(report, indent=1))
    print(json.dumps(report, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main())
