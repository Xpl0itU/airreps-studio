#!/usr/bin/env python3
"""ht_screen — Task HT population screen (static analysis
only; adjudicates nothing).

Family signature (traced on the specimen 0x081ca518,
RESULTS-HT step 1): a record whose body calls an in-image
helper whose contract is NOT AAPCS — the helper writes
callee-saved registers (r4..r11) as RESULTS (not
push/pop restores) and the caller reads those registers
after the call, before writing them. The formed chain
abstracts the callee under the AAPCS contract (r0 return,
callee-saved preserved), so the candidate never sees the
helper's outputs; the original executes the real helper.

Screen, per active asm row:
  caller Func (gen_band descent at the adjudicated span
  where a correction is on record, else the ledger span);
  for each bl/blx-imm target T != the row itself:
    callee extent = T's ledger/adjudicated span if T is
    a census row, else the rest of the caller's span if
    T is in-span, else out of scope;
    callee write set W(T) = r4..r11 destination registers
    of non-restore instructions in T's descent (descent
    floor = the caller's entry when T is in-span, so
    backward shared bodies below T are included);
    caller read-after-call = a dataflow walk from each
    call site's fall-through over the caller's block
    graph: a register in W(T) read while still unwritten
    on some path (pops/ldms count as writes) is a hit.

Output: ht-screen.json {addr: {span, hits: [{target,
regs, sites, callee_w, callee_pushes, callee_pop_pc}]}}.
"""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"
sys.path.insert(0, str(HERE))

from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, \
    CS_MODE_MCLASS, CS_AC_READ, CS_AC_WRITE, CS_OP_REG, \
    CS_OP_MEM  # noqa: E402
ARM_OP_REG, ARM_OP_MEM = CS_OP_REG, CS_OP_MEM
import gen_band  # noqa: E402
import hm_census1 as hc1  # noqa: E402

hc1.ORDER = hc1.ORDER + ["hm", "ha", "hb", "hd", "he",
                         "hg", "hl", "hq"]
MD = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
MD.detail = True

CS_REGS = {f"r{i}" for i in range(4, 12)}
ALIAS = {"sl": "r10", "sb": "r9", "fp": "r11"}


def rname(ins, regid):
    n = ins.reg_name(regid)
    return ALIAS.get(n, n)


def insn_rw(ins):
    """(reads, writes) register-name sets for one insn."""
    rd, wr = set(), set()
    for op in ins.operands:
        if op.type == ARM_OP_REG:
            n = rname(ins, op.reg)
            if op.access & CS_AC_READ:
                rd.add(n)
            if op.access & CS_AC_WRITE:
                wr.add(n)
        elif op.type == ARM_OP_MEM:
            if op.mem.base:
                rd.add(rname(ins, op.mem.base))
            if op.mem.index:
                rd.add(rname(ins, op.mem.index))
    return rd, wr


def is_restore(ins):
    m = gen_band.base_mnemonic(ins)
    return m in ("pop", "ldm", "ldmia", "ldmdb", "ldmib",
                 "ldmda")


def callee_writes(fn):
    """r4..r11 written as results (non-restore) in fn."""
    w = set()
    pushes = False
    pop_pc = False
    for ins in fn.insns.values():
        m = gen_band.base_mnemonic(ins)
        if m == "push":
            pushes = True
        if m == "pop" and gen_band.has_pc(ins):
            pop_pc = True
        if is_restore(ins):
            continue
        _rd, wr = insn_rw(ins)
        w |= (wr & CS_REGS)
    return w, pushes, pop_pc


def block_succs(fn):
    """block start -> [successor block starts] (in-span)."""
    succ = {}
    starts = set(fn.blocks)
    for st, insns in fn.blocks.items():
        out = []
        last = insns[-1]
        m = gen_band.base_mnemonic(last)
        fall = last.address + last.size
        if gen_band.is_branch(last) and \
                last.operands and \
                last.operands[-1].type == 2:
            t = last.operands[-1].imm & ~1
            if t in starts:
                out.append(t)
            if last.cc != 15 and fall in starts:
                out.append(fall)
        elif m in ("cbz", "cbnz"):
            t = last.operands[-1].imm & ~1
            if t in starts:
                out.append(t)
            if fall in starts:
                out.append(fall)
        elif m in ("tbb", "tbh"):
            for t in fn.tbb_targets.get(last.address, []):
                if t in starts:
                    out.append(t & ~1)
        elif fall in starts:
            out.append(fall)
        succ[st] = out
    return succ


def read_after_call(fn, succ, site_addr, w_out):
    """Registers of w_out read after the call at site_addr
    while still unwritten, over the caller's block graph.
    Returns the set of hit registers."""
    site = fn.insns[site_addr]
    fall = site_addr + site.size
    # block containing the fall-through
    start_block = None
    for st, insns in fn.blocks.items():
        if insns and insns[0].address <= fall <= \
                insns[-1].address + insns[-1].size:
            start_block = st
            break
    if start_block is None:
        return set()
    hits = set()
    ALL = frozenset(CS_REGS)
    seen = set()
    work = [(start_block, ALL, fall)]
    while work:
        blk, unwritten, from_addr = work.pop()
        key = (blk, unwritten, from_addr)
        if key in seen:
            continue
        seen.add(key)
        cur = set(unwritten)
        started = blk == start_block and from_addr is not None
        for ins in fn.blocks[blk]:
            if started and ins.address < from_addr:
                continue
            started = False
            rd, wr = insn_rw(ins)
            if is_restore(ins):
                wr |= (rd & CS_REGS)
                rd = set()
            hits |= (rd & cur & w_out)
            cur -= (wr & CS_REGS)
            if not cur:
                break
        if cur:
            for nx in succ.get(blk, []):
                work.append((nx, frozenset(cur), None))
    return hits


def main():
    led = json.loads((DECOMP / "ledger.json").read_text())
    priors = hc1.collect_priors()
    out = {}
    stats = {"asm_rows": 0, "descent_failed": 0,
             "targets_out_of_scope": 0, "callee_failed": 0,
             "rows_with_ext": 0}
    for addr_s, row in sorted(led.items()):
        cc = row.get("c_conversion") or {}
        if cc.get("form") != "asm":
            continue
        stats["asm_rows"] += 1
        addr = int(addr_s, 16)
        span = row["size"]
        prior = priors.get(addr_s)
        if prior:
            sc = prior[1].get("size_correction")
            if sc and sc.get("adjudicated_span"):
                span = sc["adjudicated_span"]
        try:
            fn = gen_band.Func(addr, span, MD)
        except Exception:
            stats["descent_failed"] += 1
            continue
        if not fn.ext_calls:
            continue
        stats["rows_with_ext"] += 1
        succ = None
        hits = []
        for t in sorted(fn.ext_calls):
            if t == addr:
                continue
            trow = led.get(f"0x{t:08x}")
            if trow:
                tspan = trow["size"]
                tp = priors.get(f"0x{t:08x}")
                if tp:
                    sc = tp[1].get("size_correction")
                    if sc and sc.get("adjudicated_span"):
                        tspan = sc["adjudicated_span"]
                tlo = addr if addr <= t < addr + span else t
            elif addr <= t < addr + span:
                tspan = addr + span - t
                tlo = addr
            else:
                stats["targets_out_of_scope"] += 1
                continue
            try:
                cfn = gen_band.Func(t, tspan, MD, lo=tlo)
            except Exception:
                stats["callee_failed"] += 1
                continue
            w_out, pushes, pop_pc = callee_writes(cfn)
            if not w_out:
                continue
            if succ is None:
                succ = block_succs(fn)
            regs = set()
            sites = []
            for a, ins in sorted(fn.insns.items()):
                if gen_band.base_mnemonic(ins) in \
                        ("bl", "blx") and ins.operands and \
                        ins.operands[-1].type == 2 and \
                        (ins.operands[-1].imm & ~1) == t:
                    r = read_after_call(fn, succ, a, w_out)
                    if r:
                        regs |= r
                        sites.append(f"0x{a:08x}")
            if regs:
                hits.append({
                    "target": f"0x{t:08x}",
                    "regs": sorted(regs),
                    "sites": sites,
                    "callee_w": sorted(w_out),
                    "callee_pushes": pushes,
                    "callee_pop_pc": pop_pc,
                    "callee_census_row": trow is not None})
        if hits:
            out[addr_s] = {"span": span, "hits": hits}
    (CW / "ht-screen.json").write_text(
        json.dumps({"stats": stats, "population": out},
                   indent=1))
    print(json.dumps(stats, indent=1))
    print(f"population: {len(out)} rows")
    for a, e in out.items():
        for h in e["hits"]:
            print(a, "->", h["target"], h["regs"],
                  "sites", h["sites"],
                  "pop_pc" if h["callee_pop_pc"] else "",
                  "pushes" if h["callee_pushes"] else "")


if __name__ == "__main__":
    main()
