#!/usr/bin/env python3
"""gx_fragment — Task GX structural fragment analysis.

For every GX formed FAIL record, disassemble the census
span and test the fragment (mid-function slice) shape:
  * a callee-saved register (r4-r11) is READ before it is
    written in the span (live-in state established before
    the span), or written without any push/pop pairing in
    the span (live-out state consumed after the span);
  * control leaves the span by a branch to an out-of-span
    target (not only by bx lr / pop {.., pc} returns).
A record is classed FRAGMENT when the registers that
diverged in its failing case are all callee-saved AND
the span shows either live-in reads or unpaired
callee-saved writes. Output: gx-fragment.json.
"""
import json
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import cprobe  # noqa: E402
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB  # noqa: E402

CW = HERE.parent
FLASH = cprobe.FLASH_OF_RAW0
img = (CW.parent / "tools").joinpath()  # placeholder, replaced below
import ft_formed as ft  # noqa: E402
IMG = ft.IMAGE.read_bytes()

CS_REGS = {f"r{i}" for i in range(4, 12)}
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB)
md.detail = True


def regname(r):
    n = md.reg_name(r).lower()
    return {"fp": "r11", "ip": "r12", "sl": "r10"}.get(n, n)


def analyse(addr, size):
    blob = IMG[addr - FLASH: addr - FLASH + size]
    written = set()
    livein = set()
    writes_cs = set()
    push_cs = set()
    pop_cs = set()
    exits_out = 0
    returns = 0
    for ins in md.disasm(blob, addr):
        # capstone 5.0.7 leaves regs_read/regs_write empty
        # for ARM; derive from operands (access 1=read,
        # 2=write) and memory base/index registers.
        reads, writes = set(), set()
        for op in ins.operands:
            if op.type == 1:  # REG
                if op.access & 1:
                    reads.add(regname(op.reg))
                if op.access & 2:
                    writes.add(regname(op.reg))
            elif op.type == 3:  # MEM
                for rr in (op.mem.base, op.mem.index):
                    if rr:
                        reads.add(regname(rr))
        mnem = ins.mnemonic
        if mnem in ("push", "stmdb"):
            push_cs |= {r for r in reads if r in CS_REGS}
        if mnem in ("pop", "ldmia") and "pc" in writes:
            pop_cs |= {r for r in reads if r in CS_REGS}
            returns += 1
        if mnem == "bx" and "lr" in reads:
            returns += 1
        if mnem.startswith("b") or mnem in ("cbz", "cbnz"):
            for op in ins.operands:
                if op.type == 2:  # IMM
                    tgt = op.imm
                    if not (addr <= tgt < addr + size) and \
                            tgt != ins.address + ins.size:
                        exits_out += 1
        for r in reads & CS_REGS:
            if r not in written:
                livein.add(r)
        for r in writes & CS_REGS:
            written.add(r)
            writes_cs.add(r)
    return {"livein_cs": sorted(livein),
            "writes_cs": sorted(writes_cs),
            "push_cs": sorted(push_cs), "pop_cs": sorted(pop_cs),
            "exits_out": exits_out, "returns": returns}


def main():
    rows = json.loads(open("/tmp/gx-formed-rows.json").read())
    pop = {r["address"]: r for r in
           json.loads((CW / "population-gx-formed.json")
                      .read_text())["functions"]}
    out = {}
    for addr_s, v in sorted(rows.items()):
        if v.get("verdict") != "FAIL":
            continue
        d = v.get("fail_detail") or ""
        m = re.search(r"\b(r\d+|sp|lr) differs", d)
        diffreg = m.group(1) if m else None
        a = analyse(int(addr_s, 16), pop[addr_s]["size"])
        unpaired = set(a["writes_cs"]) - set(a["push_cs"])
        is_frag = bool(diffreg in CS_REGS and
                       (a["livein_cs"] or unpaired))
        out[addr_s] = {**a, "diff_reg": diffreg,
                       "fail_detail": d[:120],
                       "fragment": is_frag}
    (CW / "gx-fragment.json").write_text(json.dumps(out, indent=1))
    from collections import Counter
    print("FAILs analysed:", len(out))
    print("fragment-classed:", sum(1 for v in out.values()
                                   if v["fragment"]))
    print("diff regs:", Counter(v["diff_reg"] for v in out.values()))


if __name__ == "__main__":
    main()
