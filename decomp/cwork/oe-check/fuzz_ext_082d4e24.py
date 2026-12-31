"""Directed leg for 0x082d4e24 (Task OE) — observes the a0=4
arm's tail arguments to 0x8309900, which the standard gate
cannot see (tail target is the veneer at 0x08309900, which
bx's to RAM 0x040052A5; unseeded RAM execution faults the
stock leg and both legs skip identically).

Construction: poke a stub over the RAM thunk target at
0x040052A4 (thumb address 0x040052A5). The stub stores the
tail-arrival registers r0..r3 to a fixed RAM capture slot
0x04006000 and returns via bx lr:

    0x040052A4: ldr.w ip, [pc, #8]       ; ip = 0x04006000
    0x040052A8: stmia.w ip!, {r0,r1,r2,r3} ; capture tail args
    0x040052AC: bx   lr
    0x040052AE: nop (literal alignment)
    0x040052B0: .word 0x04006000

Stock and both candidates tail into the same veneer -> stub
under identical pokes and the same case id (identical seeded
RAM), so the pair runner's register + memory-write comparison
now covers exactly the tail arguments: r0 via the return
value, r1/r2/r3 via the captured words at 0x04006000.
A candidate whose tail args differ FAILS; one that matches
stock PASSES. Run against the pre-fix (oc-p1c) twins this leg
must convict; against the fixed twins it must pass.
"""
import sys, json
sys.path.insert(0, "/home/hatch/workspace/airreps/oe-wt/decomp/cwork/tools")
import fn_diff_test as fd
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS

addr = 0x082D4E24
STUB_ADDR = 0x040052A4
CAPTURE = 0x04006000
stub = bytes([
    0xDF, 0xF8, 0x08, 0xC0,  # ldr.w ip, [pc, #8]  -> 0x040052B0
    0xAC, 0xE8, 0x0F, 0x00,  # stmia.w ip!, {r0, r1, r2, r3}
    0x70, 0x47,              # bx lr
    0x00, 0xBF,              # nop to literal
]) + CAPTURE.to_bytes(4, "little")
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB + CS_MODE_MCLASS)
print("stub disassembly (self-check):")
for ins in md.disasm(stub[:12], STUB_ADDR):
    print(f"  {ins.address:#010x}: {ins.mnemonic} {ins.op_str}")
print(f"  literal at 0x040052B0: {int.from_bytes(stub[12:16],'little'):#010x}")

reg = fd.registry(); led = fd.ledger()
rec = fd.resolve_record(addr, reg, led)
print("record:", json.dumps(rec))
img = fd.ft.IMAGE.read_bytes()
orig, c_bytes, r_bytes = fd.compile_candidates(addr, rec, reg)
print("candidate disassembly (tail form check):")
for name, blob in (("C", c_bytes), ("RS", r_bytes)):
    print(f" [{name}]")
    for ins in md.disasm(blob, addr):
        print(f"  {ins.address:#010x}: {ins.mnemonic} {ins.op_str}")
struct = fd.ft.derive(addr, rec["size"], img)
prof0 = dict(fd.ft.PROFILES)["all-zero"]
regs0 = fd.ft.base_regs(struct)
print("base regs r0..r3:", [hex(x) for x in regs0[:4]])

A2S = [0x11110005, 0x22220006, 0x33337FFF, 0x44448000,
       0x5555FFFF, 0x66660001, 0x77770000, 0x13572468,
       0x24681357, 0x0F0F0F0F]
A1S = [5, 6, 0x7FFF, 0x8000, 0xFFFF, 0x10001, 0x20000,
       0x7FFFFFFF, 0x80000000, 0xFFFFFFFE]
cases = []
# minimized reproduction first
cases.append(("repro-a0=4,a1=0", 4, 0, 0xA2A2A2A2, 0xA3A3A3A3))
for i, a1 in enumerate(A1S):
    cases.append((f"sweep-a0=4,a1={a1:#x}", 4, a1, A2S[i], 0xC0FFEE00 + i))
# sanity: other arms through the same stub + out-of-range returns
for a0, a1 in ((1, 0), (1, 2), (2, 1), (2, 5), (3, 0), (3, 2), (0, 0), (5, 1)):
    cases.append((f"sanity-a0={a0},a1={a1}", a0, a1, 0x0BADF00D, 0x0D15EA5E))

cid = [fd.CASE0 + 900000]
rows = []
for name, a0, a1, a2, a3 in cases:
    image, pokes = fd.ft.build_case(struct, "all-zero", prof0, img)
    pokes = {**pokes, STUB_ADDR: stub}
    regs = list(regs0)
    regs[0], regs[1], regs[2], regs[3] = a0, a1, a2, a3
    cid[0] += 1
    sc, dc = fd.run_pair(orig, c_bytes, addr, regs, image, pokes, cid[0])
    sr, dr = fd.run_pair(orig, r_bytes, addr, regs, image, pokes, cid[0])
    # expected stock tail (in-range arms only)
    exp = None
    if 1 <= a0 <= 4:
        code = {1: 3, 2: (0xC if a1 <= 1 else 0xE),
                3: (8 if a1 <= 1 else 0xA),
                4: (4 if a1 in (1, 2) else 6)}[a0]
        exp = (code, code, a2, a3)
    row = {"case": name, "a0": a0, "a1": a1, "a2": a2, "a3": a3,
           "expected_stock_tail_r0_r1_r2_r3": exp,
           "c_status": sc, "c_detail": dc[:160],
           "r_status": sr, "r_detail": dr[:160]}
    rows.append(row)
    print(json.dumps(row))
npass_c = sum(1 for r in rows if r["c_status"] == "pass")
npass_r = sum(1 for r in rows if r["r_status"] == "pass")
print(f"SUMMARY: cases {len(rows)}  C pass {npass_c}  RS pass {npass_r}")
