"""Directed legs for OZ P1-L5B — P1-C/P1-G capture-stub form.

081dc1c0 / 082d09dc (cap5): a stub poked over the final
callee's entry stores the arrival registers r0..r3 AND the
word at the arrival [sp] (the stack-passed argument slot)
to a RAM capture slot, then returns via bx lr:

    ldr.w   ip, [pc, #12]       ; ip = capture slot
    stmia.w ip!, {r0, r1, r2, r3}
    ldr     r3, [sp]
    str     r3, [ip]
    bx      lr
    nop
    .word <slot>

A candidate that sibling-calls arrives with the entry SP,
so its captured [sp] word is caller-leftover, not the
stack argument stock stores; a candidate that drops the
stack argument likewise. A BL candidate that passes the
argument captures it exactly.

082de898 (fill): a stub poked over the memset entry
0x82665c0 captures r0..r3, then performs the memset
itself (splat byte r1 over r2 bytes at r0) and returns
the original r0:

    ldr.w   ip, [pc, #24]       ; ip = capture slot
    stmia.w ip!, {r0, r1, r2, r3}
    mov     r3, r0
  L: cmp    r2, #0
    beq     done
    strb    r1, [r0]
    adds    r0, #1
    subs    r2, #1
    bne     L
  done: mov r0, r3
    bx      lr
    nop
    .word <slot>

The target window at 0x142453B4 is seeded with nonzero
bytes, so the fill of 0 is observable: a candidate that
never calls the memset leaves the seed in place and the
pair comparison (registers + memory, capture slot
included) FAILS; one that calls with the stock
tail-entry registers zeroes the window identically to
stock and PASSES.

Stock and both candidates run under identical pokes and
case ids. Usage: directed.py <tag|all>
"""
import sys, json
sys.path.insert(0, "/home/hatch/workspace/airreps/oz-wt/decomp/cwork/tools")
import fn_diff_test as fd
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS

CAP = 0x04006000

def cap5_stub(slot):
    return bytes([
        0xDF, 0xF8, 0x0C, 0xC0,  # ldr.w ip, [pc, #12]
        0xAC, 0xE8, 0x0F, 0x00,  # stmia.w ip!, {r0, r1, r2, r3}
        0x00, 0x9B,              # ldr r3, [sp]
        0x63, 0x60,              # str r3, [ip]
        0x70, 0x47,              # bx lr
        0x00, 0xBF,              # nop to literal
    ]) + slot.to_bytes(4, "little")

def fill_stub(slot):
    return bytes([
        0xDF, 0xF8, 0x18, 0xC0,  # ldr.w ip, [pc, #24]
        0xAC, 0xE8, 0x0F, 0x00,  # stmia.w ip!, {r0, r1, r2, r3}
        0x03, 0x46,              # mov r3, r0
        0x00, 0x2A,              # cmp r2, #0
        0x03, 0xD0,              # beq done
        0x01, 0x70,              # strb r1, [r0]
        0x01, 0x30,              # adds r0, #1
        0x01, 0x3A,              # subs r2, #1
        0xFB, 0xD1,              # bne loop
        0x18, 0x46,              # mov r0, r3
        0x70, 0x47,              # bx lr
        0x00, 0xBF,              # nop to literal
    ]) + slot.to_bytes(4, "little")

SEED_A5 = {0x142453B4: bytes([0xA5] * 0x50)}
SEED_5A = {0x142453B4: bytes([0x5A] * 0x50)}

# tag -> (addr, stub_addr, stub_bytes, [(case_name, {reg: val}, {poke_addr: bytes})])
RECS = {
 "081dc1c0": (0x081DC1C0, 0x08309260, cap5_stub(CAP), [
    ("all zero", {}, {}),
    ("a1=0x1234, a2=0x77", {1: 0x1234, 2: 0x77}, {}),
 ]),
 "082d09dc": (0x082D09DC, 0x081FD344, cap5_stub(CAP), [
    ("all zero", {}, {}),
    ("a0=3, a1=0xAABBCCDD (stack arg = a1)", {0: 3, 1: 0xAABBCCDD}, {}),
 ]),
 "082de898": (0x082DE898, 0x082665C0, fill_stub(CAP), [
    ("all zero, window seeded 0xA5", {}, SEED_A5),
    ("all zero, window seeded 0x5A", {}, SEED_5A),
 ]),
}

def run_rec(tag):
    addr, sa, st, cases = RECS[tag]
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB + CS_MODE_MCLASS)
    print(f"stub @0x{sa:08x} slot 0x{CAP:08x}:")
    for ins in md.disasm(st[:-4], sa):
        print(f"  {ins.address:#010x}: {ins.mnemonic} {ins.op_str}")
    reg = fd.registry(); led = fd.ledger()
    rec = fd.resolve_record(addr, reg, led)
    print("record:", json.dumps(rec))
    img = fd.ft.IMAGE.read_bytes()
    orig, c_bytes, r_bytes = fd.compile_candidates(addr, rec, reg)
    struct = fd.ft.derive(addr, rec["size"], img)
    prof0 = dict(fd.ft.PROFILES)["all-zero"]
    regs0 = fd.ft.base_regs(struct)
    cid = [fd.CASE0 + 950000]
    rows = []
    for name, regov, extra in cases:
        image, pokes = fd.ft.build_case(struct, "all-zero", prof0, img)
        pokes = {**pokes, sa: st, **extra}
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
