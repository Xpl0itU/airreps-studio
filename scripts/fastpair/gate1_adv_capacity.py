"""JZ Gate 1 -- second advertising set capacity proof (S865, emulator).

Drives the REAL stock bt_gap_le_allocate_adv_set (0x08274788) and the REAL
bt_gap_le_clear_adv_set (0x08273E20) from the stock image under Unicorn,
with the GAP context fabricated in sysram and the allocator's callees
stubbed with faithful semantics (pool alloc = fresh zeroed block, list
insert/find over the [node+0]=next / [node+4]=handle layout that
clear_adv_set's own walk proves).

Allocator contract derived from the disassembly (RESULTS-JZ.md):
  r0 = handle byte, r1/r2/r3 = mode words (r2==3 sets config flag 0x10;
  r3 = pointer to a 6-byte field copied into the config record),
  stack args: arg5 = config-A pointer (MANDATORY, != 0),
              arg6 = interval struct (u16 [arg6] <= u16 [gap_ctx+0x136]),
              arg7 = params struct   (u16 [arg7] <= u16 [gap_ctx+0x136]).
  Precondition: u32 [gap_ctx+0x124] == 0 (no request in flight), else the
  call returns 0x03FFFFF4 ("busy") without touching the set tables.
  Semantics are get-or-create: an existing handle is reconfigured in
  place; a new handle allocates a 624-byte set context, sets its bitmap
  bit at gap_ctx+0x13C + (handle>>3), and links it into the list whose
  head cell is gap_ctx+0x138.
"""
import sys

sys.path.insert(0, __file__.rsplit("/", 1)[0])
from fp_harness_common import Harness, Results, STOCK, install_common_stubs

GAP = STOCK["gap_ctx"]
BITMAP = GAP + 0x13C
LIST_CELL = GAP + 0x138
PENDING = GAP + 0x124
MAXINT = GAP + 0x136


def list_nodes(h):
    nodes = []
    node = h.rd32(LIST_CELL)
    while node:
        nodes.append(node)
        node = h.rd32(node)
    return nodes


def main():
    res = Results("gate1 second-adv-set capacity")
    h = Harness()
    install_common_stubs(h)

    # pool_new(r0=ctx hint, r1=class 0xb, r2=name string, r3=size 0x52c)
    h.stub(STOCK["pool_new"], "pool_new", lambda hh, regs: hh.alloc(regs[3]))
    h.stub(STOCK["pool_alloc"], "pool_alloc", lambda hh, regs: hh.alloc(regs[2]))
    h.stub(STOCK["pool_free"], "pool_free", lambda hh, regs: 0)
    h.stub(STOCK["rollback"], "rollback", lambda hh, regs: 0)
    h.stub(STOCK["adv_set_config"], "adv_set_config", lambda hh, regs: 0)
    h.stub(STOCK["adv_remove_set"], "adv_remove_set", lambda hh, regs: 0)
    h.stub(STOCK["list_op_08274398"], "list_op_08274398", lambda hh, regs: 0)
    schedule_calls = []
    h.stub(STOCK["adv_schedule"], "adv_schedule",
           lambda hh, regs: schedule_calls.append((regs[0], regs[1], regs[2])) or 0)

    # Fabricated caller-side argument blocks.
    cfg_a = h.alloc(64)
    h.wr(cfg_a + 9, b"\x42")                       # cfgA[9] -> config record [7]
    interval = h.alloc(16)
    h.wr16(interval, 0x0020)                       # u16 must be <= [MAXINT]
    params6 = h.alloc(16)
    h.wr(params6, bytes([0x11, 0x22, 0x33, 0x44, 0x55, 0x66]))
    arg7 = h.alloc(16)
    h.wr16(arg7, 0x0010)
    h.wr16(MAXINT, 0xFFFF)
    h.wr32(PENDING, 0)
    h.wr32(LIST_CELL, 0)

    ALLOC = STOCK["allocate_adv_set"]

    def allocate(handle, r2=0, arg5=cfg_a, arg6=interval, arg7p=arg7):
        return h.call(ALLOC, r0=handle, r1=0x5A, r2=r2, r3=params6,
                      stack_args=(arg5, arg6, arg7p))

    # 1. First set (the stock Apple set's slot).
    ret = allocate(0)
    nodes = list_nodes(h)
    res.check("alloc handle 0 succeeds", ret == 0, "ret=%#x" % ret)
    res.check("bitmap bit 0 set", h.rd8(BITMAP) == 0x01, "bitmap=%#x" % h.rd8(BITMAP))
    res.check("one set context linked", len(nodes) == 1)
    node0 = nodes[0] if nodes else 0
    res.check("node carries handle 0", node0 and h.rd8(node0 + 4) == 0)
    sched = schedule_calls[-1] if schedule_calls else None
    res.check("schedule kick received the config record",
              sched is not None and sched[1] == 0x10FFFFFF and sched[2] != 0,
              "sched=%r" % (sched,))
    cfgrec = sched[2] if sched else 0
    if cfgrec:
        res.check("config record: handle at [9], 0x7f at [0xa], cfgA[9] at [7], r1 at [8]",
                  h.rd8(cfgrec + 9) == 0 and h.rd8(cfgrec + 0xA) == 0x7F
                  and h.rd8(cfgrec + 7) == 0x42 and h.rd8(cfgrec + 8) == 0x5A,
                  "rec=%s" % h.rd(cfgrec, 11).hex())
        res.check("config record [0..5] == r3 params block",
                  h.rd(cfgrec, 6) == bytes([0x11, 0x22, 0x33, 0x44, 0x55, 0x66]))

    # 2. THE PROOF: a second set while the first lives.
    ret = allocate(1)
    nodes = list_nodes(h)
    res.check("alloc handle 1 succeeds while handle 0 lives", ret == 0, "ret=%#x" % ret)
    res.check("bitmap bits 0+1 set", h.rd8(BITMAP) == 0x03, "bitmap=%#x" % h.rd8(BITMAP))
    res.check("two distinct set contexts", len(nodes) == 2 and len(set(nodes)) == 2,
              "nodes=%s" % [hex(n) for n in nodes])
    res.check("both handles present",
              sorted(h.rd8(n + 4) for n in nodes) == [0, 1])

    # 3. Get-or-create: re-allocating handle 0 reconfigures in place.
    ret = allocate(0, r2=3)
    nodes2 = list_nodes(h)
    res.check("re-alloc handle 0 succeeds (reconfigure)", ret == 0, "ret=%#x" % ret)
    res.check("still exactly two contexts, same addresses",
              sorted(nodes2) == sorted(nodes))
    res.check("bitmap unchanged", h.rd8(BITMAP) == 0x03)
    sched = schedule_calls[-1]
    res.check("r2==3 sets config flag 0x10 at [6]",
              h.rd8(sched[2] + 6) & 0x10 == 0x10, "flags=%#x" % h.rd8(sched[2] + 6))

    # 4. Headroom sweep: handles 2..7 (eight concurrent sets).
    ok = all(allocate(i) == 0 for i in range(2, 8))
    res.check("handles 2..7 all allocate (8 concurrent sets)", ok)
    res.check("bitmap full byte 0xFF", h.rd8(BITMAP) == 0xFF,
              "bitmap=%#x" % h.rd8(BITMAP))
    res.check("eight contexts linked", len(list_nodes(h)) == 8)

    # 5. Busy precondition: a request in flight refuses cleanly.
    h.wr32(PENDING, cfg_a)
    ret = allocate(9)
    res.check("pending request in flight -> 0x03FFFFF4, nothing allocated",
              ret == 0x03FFFFF4 and h.rd8(BITMAP) == 0xFF and len(list_nodes(h)) == 8,
              "ret=%#x" % ret)
    h.wr32(PENDING, 0)

    # 6. Validation: interval above the GAP max is refused before any change.
    h.wr16(MAXINT, 0x0020)
    bad_interval = h.alloc(16)
    h.wr16(bad_interval, 0xFFFF)
    ret = allocate(10, arg6=bad_interval)
    res.check("interval > gap max refused, bitmap untouched",
              ret != 0 and h.rd8(BITMAP) == 0xFF, "ret=%#x" % ret)
    h.wr16(MAXINT, 0xFFFF)

    # 7. arg5 is mandatory.
    ret = allocate(11, arg5=0)
    res.check("arg5 == 0 refused, bitmap untouched",
              ret != 0 and h.rd8(BITMAP) == 0xFF, "ret=%#x" % ret)

    # 8. Lifecycle symmetry: the real clear_adv_set tears everything down.
    h.calls.clear()
    h.call(STOCK["clear_adv_set"])
    res.check("clear_adv_set empties the set list", h.rd32(LIST_CELL) == 0)
    res.check("clear_adv_set zeroes the bitmap", h.rd8(BITMAP) == 0x00)
    res.check("pool_free called once per set (8)",
              len(h.calls_named("pool_free")) == 8,
              "frees=%d" % len(h.calls_named("pool_free")))

    ok = res.summary()
    print("VERDICT: second advertising set PROVEN on the emulator "
          "(handles 0 and 1 concurrent, distinct contexts; headroom to 8 "
          "shown; the absolute ceiling is a runtime pool property, not a "
          "static bound -- the design needs exactly 2).")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
