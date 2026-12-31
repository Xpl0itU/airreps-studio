#!/usr/bin/env python3
"""Directed legs for OZ P2-B — capture-stub observation of tail
calls / gate-blind branches, under the OY RAM model.

Adapted from p1g/directed.py (same stub construction and pair
runner); the only change is that ft_formed.run_case is wrapped
to merge ram_model.build_overlay() into every case's pokes
(per-case pokes win), exactly as oy/ram_gate.py does — no gate
fork. A capture stub poked over a callee entry stores the
arrival registers r0..r3 to a RAM capture slot and returns via
bx lr; stock and both candidates run under identical pokes, so
the pair runner's register + memory comparison covers the
capture words: a candidate that never makes the call never
writes the slot and FAILS.

Usage: directed.py <tag|all>
Env: AE2RUN_BIN = production Blood daemon pin.
"""
import sys, json
sys.path.insert(0, "/home/hatch/workspace/airreps/oy-wt/decomp/cwork/oy")
sys.path.insert(0, "/home/hatch/workspace/airreps/oz-wt/decomp/cwork/tools")
import ram_model  # noqa: E402
import fn_diff_test as fd  # noqa: E402
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS

OVERLAY = ram_model.build_overlay()
_orig = fd.ft.run_case


def _wrap(orig, cand, addr, regs, image, pokes, case, cap=40000,
          call_model=None):
    p = dict(OVERLAY)
    if pokes:
        p.update(pokes)
    return _orig(orig, cand, addr, regs, image, p, case,
                 cap=cap, call_model=call_model)


fd.ft.run_case = _wrap

CAP = 0x04006000
CAP2 = 0x04006020
CAP3 = 0x04006040
BUF = 0x04006100


def stub(slot):
    return bytes([
        0xDF, 0xF8, 0x08, 0xC0,  # ldr.w ip, [pc, #8]
        0xAC, 0xE8, 0x0F, 0x00,  # stmia.w ip!, {r0, r1, r2, r3}
        0x70, 0x47,              # bx lr
        0x00, 0xBF,              # nop to literal
    ]) + slot.to_bytes(4, "little")


# tag -> (addr, [(stub_addr, slot)], [(case_name, {reg: val}, {poke_addr: bytes})])
RECS = {
 # The conditional diagnostic call at 0x081fc7fc is gate-blind
 # on the fn_diff comparable set (the OC Rust fix dropped it
 # and still passed 0/0): stub both it and the tail target.
 "082827a8": (0x082827A8, [(0x081FC2E4, CAP3), (0x081FC7FC, CAP), (0x08283798, CAP2)], [
    ("limit<=sum, sum>=limit: both calls fire",
     {0: BUF, 1: 0x10, 2: 0x22222222, 3: 0x20},
     {BUF - 4: (0x10).to_bytes(4, "little")}),
    ("limit>sum: neither conditional call fires, tail still fires",
     {0: BUF, 1: 0x10, 2: 0x22222222, 3: 0x20},
     {BUF - 4: (0x1000).to_bytes(4, "little")}),
 ]),
 "082d901c": (0x082D901C, [(0x08309650, CAP)], [
    ("all zero", {}, {}),
 ]),
 "082deafc": (0x082DEAFC, [(0x08309200, CAP)], [
    ("all zero", {}, {}),
 ]),
 "082dec90": (0x082DEC90, [(0x08309200, CAP)], [
    ("all zero", {}, {}),
 ]),
 "0833b188": (0x0833B188, [(0x0833FEF0, CAP)], [
    ("all zero", {}, {}),
 ]),
 "08309870": (0x08309870, [(0x14201E24, CAP)], [
    ("entry regs pass through",
     {0: 0x11111111, 1: 0x22222222, 2: 0x33333333, 3: 0x44444444}, {}),
    ("all zero", {}, {}),
 ]),
}


def run_rec(tag):
    addr, stubs, cases = RECS[tag]
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB + CS_MODE_MCLASS)
    pokes_stub = {}
    for sa, slot in stubs:
        st = stub(slot)
        print(f"stub @0x{sa:08x} slot 0x{slot:08x}:")
        for ins in md.disasm(st[:12], sa):
            print(f"  {ins.address:#010x}: {ins.mnemonic} {ins.op_str}")
        pokes_stub[sa] = st
    reg = fd.registry(); led = fd.ledger()
    rec = fd.resolve_record(addr, reg, led)
    print("record:", json.dumps(rec))
    img = fd.ft.IMAGE.read_bytes()
    orig, c_bytes, r_bytes = fd.compile_candidates(addr, rec, reg)
    struct = fd.ft.derive(addr, rec["size"], img)
    prof0 = dict(fd.ft.PROFILES)["all-zero"]
    regs0 = fd.ft.base_regs(struct)
    cid = [fd.CASE0 + 920000]
    rows = []
    for name, regov, extra in cases:
        image, pokes = fd.ft.build_case(struct, "all-zero", prof0, img)
        pokes = {**pokes, **pokes_stub, **extra}
        regs = list(regs0)
        for k, v in regov.items():
            regs[k] = v
        cid[0] += 1
        sc, dc = fd.run_pair(orig, c_bytes, addr, regs, image, pokes, cid[0])
        sr, dr = fd.run_pair(orig, r_bytes, addr, regs, image, pokes, cid[0])
        row = {"case": name, "c_status": sc, "c_detail": dc[:200],
               "r_status": sr, "r_detail": dr[:200]}
        rows.append(row)
        print(json.dumps(row), flush=True)
    npass_c = sum(1 for r in rows if r["c_status"] == "pass")
    npass_r = sum(1 for r in rows if r["r_status"] == "pass")
    print(f"SUMMARY {tag}: cases {len(rows)}  C pass {npass_c}  RS pass {npass_r}")


if __name__ == "__main__":
    which = sys.argv[1] if len(sys.argv) > 1 else "all"
    for tag in (RECS if which == "all" else [which]):
        run_rec(tag)
