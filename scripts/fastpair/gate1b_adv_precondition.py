"""Task KX gate 1b: the allocator precondition in the module's
adv-set usage (RESULTS-KX item 6).

JZ gate 1 derived the stock allocator's contract, including its
one-request-at-a-time precondition: the GAP pending-request cell
(ctx + 0x124) must be 0 at entry, else the allocator returns
0x03FFFFF4. The module's fp_adv_acquire must honour that contract
itself: with a request in flight it reports FP_ADV_BUSY WITHOUT
entering the allocator. This gate drives the compiled module
against the REAL stock allocator (gate 1's fabricated GAP context
and callee stubs) and counts allocator entries with a code hook,
so "did not enter" is measured, not inferred from the return.
"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from unicorn import UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_PC

from fp_harness_common import (Harness, Results, STOCK,
                               install_common_stubs, install_rom_stubs,
                               install_module_stubs)
import fp_module_build as mb

SCRIPTS = os.path.expanduser("~/workspace/airreps/fork-rewrite/scripts")
GAP = STOCK["gap_ctx"]
BITMAP = GAP + 0x13C
LIST_CELL = GAP + 0x138
PENDING = GAP + 0x124
MAXINT = GAP + 0x136
ALLOC = STOCK["allocate_adv_set"]
FP_ADV_BUSY = 1


def list_nodes(h):
    nodes = []
    node = h.rd32(LIST_CELL)
    while node:
        nodes.append(node)
        node = h.rd32(node)
    return nodes


def main():
    res = Results("KX gate 1b: adv-set acquire precondition")
    elf, syms = mb.build_module(True, "gate1b")
    h = Harness()
    install_common_stubs(h)
    install_rom_stubs(h)
    install_module_stubs(h, SCRIPTS)

    # gate 1's allocator callee stubs (faithful semantics).
    h.stub(STOCK["pool_new"], "pool_new",
           lambda hh, regs: hh.alloc(regs[3]))
    h.stub(STOCK["pool_alloc"], "pool_alloc",
           lambda hh, regs: hh.alloc(regs[2]))
    h.stub(STOCK["pool_free"], "pool_free", lambda hh, regs: 0)
    h.stub(STOCK["rollback"], "rollback", lambda hh, regs: 0)
    h.stub(STOCK["adv_set_config"], "adv_set_config",
           lambda hh, regs: 0)
    h.stub(STOCK["adv_schedule"], "adv_schedule", lambda hh, regs: 0)
    h.stub(STOCK["adv_remove_set"], "adv_remove_set",
           lambda hh, regs: 0)
    h.stub(STOCK["list_op_08274398"], "list_op_08274398",
           lambda hh, regs: 0)

    entries = {"n": 0}

    def _count(uc, address, size, _ud):
        entries["n"] += 1
    h.uc.hook_add(UC_HOOK_CODE, _count, begin=ALLOC, end=ALLOC + 2)

    h.wr16(MAXINT, 0xFFFF)
    h.wr32(PENDING, 0)
    h.wr32(LIST_CELL, 0)
    mb.load_module(h, elf)

    # 1. Pending cell clear: the module acquires its set.
    rc = h.call(syms["fp_adv_acquire"])
    nodes = list_nodes(h)
    res.check("pending clear: fp_adv_acquire() == 0 (allocator success)",
              rc == 0, "rc=%#x" % rc)
    res.check("pending clear: allocator entered exactly once",
              entries["n"] == 1, "entries=%d" % entries["n"])
    res.check("pending clear: handle 1 set exists (bitmap bit 1, "
              "one context, handle byte 1)",
              h.rd8(BITMAP) == 0x02 and len(nodes) == 1
              and h.rd8(nodes[0] + 4) == 1,
              "bitmap=%#x nodes=%s" % (h.rd8(BITMAP),
                                       [hex(n) for n in nodes]))

    # 2. A request in flight: busy, WITHOUT entering the allocator.
    h.wr32(PENDING, 0xDEADBEEF)
    before = (h.rd8(BITMAP), list_nodes(h))
    rc = h.call(syms["fp_adv_acquire"])
    res.check("pending set: fp_adv_acquire() == FP_ADV_BUSY (1)",
              rc == FP_ADV_BUSY, "rc=%#x" % rc)
    res.check("pending set: allocator NOT entered (entry count "
              "unchanged)", entries["n"] == 1,
              "entries=%d" % entries["n"])
    res.check("pending set: bitmap and set list untouched",
              (h.rd8(BITMAP), list_nodes(h)) == before)

    # 3. Pending clears: acquire works again (get-or-create
    #    reconfigure; still exactly one context for handle 1).
    h.wr32(PENDING, 0)
    rc = h.call(syms["fp_adv_acquire"])
    res.check("pending cleared: fp_adv_acquire() == 0 again",
              rc == 0, "rc=%#x" % rc)
    res.check("pending cleared: allocator entered a second time",
              entries["n"] == 2, "entries=%d" % entries["n"])
    res.check("pending cleared: still one handle-1 context",
              len(list_nodes(h)) == 1
              and h.rd8(list_nodes(h)[0] + 4) == 1)

    ok = res.summary()
    if ok:
        print("VERDICT: the module's adv-set acquire honours the "
              "allocator's one-request-at-a-time precondition: the "
              "busy path is the module's own return and the "
              "allocator is provably not entered.")
    return 0 if ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
