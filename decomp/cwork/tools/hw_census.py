#!/usr/bin/env python3
"""hw_census — Task HW below-entry class census.

Class: a census row is in the entry-offset class when
its unit extent extends BELOW its entry — execution
from the entry reaches image code at addresses < addr
belonging to the same unit, which the pair runner's
entry-anchored original span abstraction-completes
(the 0x081ca76c shape, RESULTS-HT §4). Two shapes:

  * DIRECT — the plain chain descent (the growth
    ladder adjudication itself uses, no fold) reaches
    a block that plain-branches (B/Bcc, not a call)
    below the entry into non-entry code (the Task DW
    multi-entry shape; for 0x081ca76c the reaching
    block is the unit's own 0x081ca8c8 arm, branching
    to 0x081ca5f6). A target in [cluster_lo, addr)
    that is itself a census entry is excluded (a
    branch to another row's entry is a tail call —
    an exit, not unit extent). Call targets below the
    entry are NOT the class: out-of-span calls are
    declared callees, abstracted identically on both
    sides. The descent is an over-approximation (it
    follows every direct edge, fall-throughs included),
    so a DIRECT/HELPER hit is class membership by the
    chain's own block map; individual conviction still
    takes the HT-style trace.
  * HELPER — an executed in-span helper (BL/BLX target
    inside the entry span, so the chain executes it,
    not abstracts it) whose own region reaches below
    the entry: gen_band fold descent (fold = the
    in-span call targets, window floor = the base of
    the maximal contiguous cluster of census spans
    containing the entry) yields a fold-region block
    below addr.

Descent failures (the known gen_band blind spots) are
counted, never silently skipped. Checkpointed:
hw-census.json is rewritten per row.

Usage: hw_census.py [--limit N]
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
from capstone.arm import ARM_INS_B, ARM_INS_BL, \
    ARM_INS_BLX, ARM_OP_IMM  # noqa: E402
import gen_band  # noqa: E402

MD = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
MD.detail = True

OUT = CW / "hw-census.json"


def main():
    limit = None
    if "--limit" in sys.argv:
        limit = int(sys.argv[sys.argv.index("--limit") + 1])
    led = json.loads((DECOMP / "ledger.json").read_text())
    rows = []
    entries = set()
    for a_s, r in led.items():
        cc = r.get("c_conversion") or {}
        if (cc.get("form") or "").startswith("dissolved"):
            continue
        rows.append((int(a_s, 16), r["size"], a_s))
        entries.add(int(a_s, 16))
    rows.sort()
    clusters = []  # maximal contiguous [lo, hi) of spans
    for addr, size, _ in rows:
        if clusters and addr <= clusters[-1][1]:
            clusters[-1][1] = max(clusters[-1][1], addr + size)
        else:
            clusters.append([addr, addr + size])

    def cluster_lo(addr):
        for lo, hi in clusters:
            if lo <= addr < hi:
                return lo
        return addr

    out = {}
    if OUT.exists():
        out = json.loads(OUT.read_text())
    done = 0
    for addr, size, a_s in rows:
        if a_s in out:
            continue
        if limit is not None and done >= limit:
            break
        done += 1
        rec = {"size": size}
        lo = cluster_lo(addr)
        rec["cluster_lo"] = f"0x{lo:08x}"
        fn = None
        for growth in (0, 64, 256, 512, 1024, 2048, 4096):
            try:
                fn = gen_band.Func(addr, size + growth, MD)
                break
            except Exception:
                continue
        if fn is None:
            rec["class"] = "descent-failed"
            out[a_s] = rec
            OUT.write_text(json.dumps(out, indent=1))
            continue
        targets = set()
        direct = None
        for blk in fn.blocks.values():
            for ins in blk:
                if not ins.operands or \
                        ins.operands[0].type != ARM_OP_IMM:
                    continue
                t = ins.operands[0].imm & ~1
                if ins.id in (ARM_INS_BL, ARM_INS_BLX):
                    if addr <= t < addr + size and t != addr:
                        targets.add(t)
                elif ins.id == ARM_INS_B and \
                        lo <= t < addr and t not in entries:
                    # a plain branch below the entry into
                    # non-entry code (calls excluded: see
                    # the header note)
                    direct = t if direct is None \
                        else min(direct, t)
        if direct is not None:
            rec["class"] = "direct"
            rec["min_block"] = f"0x{direct:08x}"
            out[a_s] = rec
            OUT.write_text(json.dumps(out, indent=1))
            continue
        if not targets:
            rec["class"] = "none"
            out[a_s] = rec
            OUT.write_text(json.dumps(out, indent=1))
            continue
        rec["inspan_calls"] = len(targets)
        try:
            ffn = gen_band.Func(addr, size, MD, lo=lo,
                                fold=frozenset(targets))
        except Exception as e:
            rec["class"] = "fold-descent-failed"
            rec["error"] = f"{type(e).__name__}: {e}"
            out[a_s] = rec
            OUT.write_text(json.dumps(out, indent=1))
            continue
        below = [b for b in ffn.fold_blocks if b < addr]
        if below:
            rec["class"] = "helper"
            rec["min_block"] = f"0x{min(below):08x}"
        else:
            rec["class"] = "none"
        out[a_s] = rec
        OUT.write_text(json.dumps(out, indent=1))
    from collections import Counter
    print(Counter(r["class"] for r in out.values()))
    print("rows done:", len(out), "of", len(rows))


if __name__ == "__main__":
    main()
