#!/usr/bin/env python3
"""ht_screen2 — Task HT population refinement.

ht_screen's raw signature (callee writes r4..r11,
caller reads after the call) is the AAPCS norm — 1,896
rows. The specimen's discriminator (traced, RESULTS-HT
step 1): the helper writes callee-saved registers it
NEVER SAVED — no push of its own — so the writes are
outputs into the caller's live register file, not
locals behind a save/restore pair. An AAPCS callee's
writes are all to registers in its own save set.

Refinement per (caller, target) hit from ht-screen:
  saved(T) = registers in T's push / stmdb-sp! /
  str-preindex save set;
  W'(T) = W(T) - saved(T)  (unsaved result writes);
  the hit survives iff its read-after-call registers
  intersect W'(T).

Output: ht-screen2.json {population, stats}.
"""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"
sys.path.insert(0, str(HERE))

from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, \
    CS_MODE_MCLASS, CS_OP_REG  # noqa: E402
import gen_band  # noqa: E402
import hm_census1 as hc1  # noqa: E402
from ht_screen import callee_writes, rname, CS_REGS  # noqa: E402

hc1.ORDER = hc1.ORDER + ["hm", "ha", "hb", "hd", "he",
                         "hg", "hl", "hq"]
MD = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
MD.detail = True


def saved_regs(fn):
    saved = set()
    for ins in fn.insns.values():
        m = gen_band.base_mnemonic(ins)
        if m == "push":
            for op in ins.operands:
                if op.type == CS_OP_REG:
                    saved.add(rname(ins, op.reg))
        elif m in ("stmdb", "stm") and ins.writeback:
            base = ins.operands[0]
            if base.type == CS_OP_REG and \
                    rname(ins, base.reg) == "sp":
                for op in ins.operands[1:]:
                    if op.type == CS_OP_REG:
                        saved.add(rname(ins, op.reg))
        elif m == "str" and ins.writeback and \
                len(ins.operands) >= 2:
            mem = ins.operands[1]
            if mem.type != CS_OP_REG and \
                    rname(ins, mem.mem.base) == "sp" and \
                    mem.mem.disp < 0:
                saved.add(rname(ins, ins.operands[0].reg))
    return saved & CS_REGS


def main():
    led = json.loads((DECOMP / "ledger.json").read_text())
    priors = hc1.collect_priors()
    raw = json.loads((CW / "ht-screen.json").read_text())
    rawpop = raw["population"]
    cache = {}
    out = {}
    n_pairs = n_survive = 0
    for addr_s, e in sorted(rawpop.items()):
        addr = int(addr_s, 16)
        span = e["span"]
        hits = []
        for h in e["hits"]:
            t = int(h["target"], 16)
            key = (addr, t)
            if key not in cache:
                trow = led.get(h["target"])
                if trow:
                    tspan = trow["size"]
                    tp = priors.get(h["target"])
                    if tp:
                        sc = tp[1].get("size_correction")
                        if sc and sc.get("adjudicated_span"):
                            tspan = sc["adjudicated_span"]
                    tlo = addr if addr <= t < addr + span \
                        else t
                else:
                    tspan = addr + span - t
                    tlo = addr
                try:
                    cfn = gen_band.Func(t, tspan, MD, lo=tlo)
                    w, _p, _pc = callee_writes(cfn)
                    cache[key] = (w, saved_regs(cfn))
                except Exception:
                    cache[key] = (set(), set())
            w, saved = cache[key]
            unsaved = w - saved
            keep = [r for r in h["regs"] if r in unsaved]
            n_pairs += 1
            if keep:
                n_survive += 1
                hh = dict(h)
                hh["regs"] = keep
                hh["callee_w_unsaved"] = sorted(unsaved)
                hh["callee_saved"] = sorted(saved)
                hits.append(hh)
        if hits:
            out[addr_s] = {"span": span, "hits": hits}
    stats = {"raw_rows": len(rawpop), "pairs": n_pairs,
             "pairs_surviving": n_survive,
             "rows_surviving": len(out)}
    (CW / "ht-screen2.json").write_text(
        json.dumps({"stats": stats, "population": out},
                   indent=1))
    print(json.dumps(stats, indent=1))
    for a, e in out.items():
        for h in e["hits"]:
            print(a, "->", h["target"], h["regs"],
                  "unsaved", h["callee_w_unsaved"],
                  "sites", h["sites"],
                  "pop_pc" if h["callee_pop_pc"] else "",
                  "row" if h["callee_census_row"] else "in-span")


if __name__ == "__main__":
    main()
