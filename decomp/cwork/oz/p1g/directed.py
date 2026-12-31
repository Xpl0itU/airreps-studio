"""Directed legs for OZ P1-G — observe each record's tail
call, which the standard corpora cannot always see (OE
construction, as in p1c/directed_0825ef5c.py).

A capture stub is poked over each tail target entry: it
stores the tail-arrival registers r0..r3 to a RAM capture
slot and returns via bx lr:

    ldr.w   ip, [pc, #8]        ; ip = capture slot
    stmia.w ip!, {r0, r1, r2, r3}
    bx      lr
    nop
    .word <slot>

Stock and both candidates run under identical pokes and
case ids, so the pair runner's register + memory
comparison covers the capture words: a candidate that
returns without the tail never writes the slot and FAILS;
one that restores the tail PASSES.

Usage: directed.py <tag|all>   (tag e.g. 081ce4d0)
"""
import sys, json
sys.path.insert(0, "/home/hatch/workspace/airreps/oz-wt/decomp/cwork/tools")
import fn_diff_test as fd
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS

CAP = 0x04006000
CAP2 = 0x04006020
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
 "081ce4d0": (0x081CE4D0, [(0x08309DD0, CAP)], [
    ("toggle 0x40->0x41", {}, {0x14206D4C: bytes([0x40])}),
    ("toggle 0x01->0x00", {}, {0x14206D4C: bytes([0x01])}),
 ]),
 "081cee80": (0x081CEE80, [(0x081CEE50, CAP)], [
    ("word=0xDEADBEEF", {}, {0x142094D0: (0xDEADBEEF).to_bytes(4, "little")}),
    ("word=0x00000000", {}, {0x142094D0: (0).to_bytes(4, "little")}),
 ]),
 "081cd36a": (0x081CD36A, [(0x081CD67C, CAP)], [
    ("a0=0x11223344", {0: 0x11223344}, {}),
    ("a0=0", {0: 0}, {}),
 ]),
 "081cd7ec": (0x081CD7EC, [(0x081E5A60, CAP)], [
    ("entry regs pass through",
     {0: 0x11111111, 1: 0x22222222, 2: 0x33333333, 3: 0x44444444}, {}),
    ("all zero", {}, {}),
 ]),
 "081ce434": (0x081CE434, [(0x081CE3D8, CAP)], [
    ("a0=0 tail", {0: 0}, {}),
    ("a0=1 tail", {0: 1}, {}),
    ("a0=0x100 tail (uxtb)", {0: 0x100}, {}),
    ("a0=2 no-tail sanity", {0: 2}, {}),
 ]),
 "081cb500": (0x081CB500, [(0x081CB310, CAP), (0x081CB3E8, CAP2)], [
    ("byte0!=0 -> tail 081cb310", {1: BUF}, {BUF: bytes([0x55, 0xAA])}),
    ("byte0==0 -> tail 081cb3e8", {1: BUF}, {BUF: bytes([0x00, 0xAA])}),
    ("byte0!=0 byte1=0 -> 081cb310", {1: BUF}, {BUF: bytes([0x55, 0x00])}),
 ]),
 "081d0134": (0x081D0134, [(0x081D00FC, CAP)], [
    ("a0=0x2A", {0: 0x2A}, {}),
    ("a0=0", {0: 0}, {}),
 ]),
 "0828d694": (0x0828D694, [(0x082665C0, CAP)], [
    ("a3=0x77777777", {3: 0x77777777}, {}),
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
