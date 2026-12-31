"""Directed leg for 0x0825ef5c (Task OZ P1-C) — observes the
changed-path tail call to 0x0825C368, which the standard gate
cannot see (its corpora never take the changed path with the
tail target's global live, and on the paths they do take the
tail is observationally a plain return of res).

Construction (OE pattern): poke a capture stub over the tail
target entry 0x0825C368. The stub stores the tail-arrival
registers r0, r2, r3 (the deterministic, live arrival state:
r0 = the 0x08309260 result, r2 = the old cached byte,
r3 = the cached record pointer; r1 is dead — the target
overwrites it before any use) to RAM capture slot 0x04006000
and returns via bx lr:

    0x0825C368: ldr.w   ip, [pc, #8]        ; ip = 0x04006000
    0x0825C36C: stmia.w ip!, {r0, r2, r3}   ; capture tail args
    0x0825C370: bx      lr
    0x0825C372: nop (literal alignment)
    0x0825C374: .word 0x04006000

Cases seed the cached pointer word at 0x1423B3A0 with a RAM
record at 0x04006100 whose +12 byte differs from a0 (changed
path), equals a0 (unchanged path), or the pointer is 0.
Stock and both candidates run under identical pokes and case
ids, so the pair runner's register + memory comparison covers
the capture words: a candidate that returns res without the
tail never writes the capture slot and FAILS the changed
cases; one that restores the tail PASSES.
"""
import sys, json
sys.path.insert(0, "/home/hatch/workspace/airreps/oz-wt/decomp/cwork/tools")
import fn_diff_test as fd
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS

addr = 0x0825EF5C
STUB_ADDR = 0x0825C368
CAPTURE = 0x04006000
REC = 0x04006100
stub = bytes([
    0xDF, 0xF8, 0x08, 0xC0,  # ldr.w ip, [pc, #8]  -> 0x0825C374
    0xAC, 0xE8, 0x0D, 0x00,  # stmia.w ip!, {r0, r2, r3}
    0x70, 0x47,              # bx lr
    0x00, 0xBF,              # nop to literal
]) + CAPTURE.to_bytes(4, "little")
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB + CS_MODE_MCLASS)
print("stub disassembly (self-check):")
for ins in md.disasm(stub[:12], STUB_ADDR):
    print(f"  {ins.address:#010x}: {ins.mnemonic} {ins.op_str}")
print(f"  literal at 0x0825C374: {int.from_bytes(stub[12:16],'little'):#010x}")

reg = fd.registry(); led = fd.ledger()
rec = fd.resolve_record(addr, reg, led)
print("record:", json.dumps(rec))
img = fd.ft.IMAGE.read_bytes()
orig, c_bytes, r_bytes = fd.compile_candidates(addr, rec, reg)
struct = fd.ft.derive(addr, rec["size"], img)
prof0 = dict(fd.ft.PROFILES)["all-zero"]
regs0 = fd.ft.base_regs(struct)

def poke_word(a, v):
    return {a: v.to_bytes(4, "little")}

cases = []
# changed path: cached byte 0x11 != a0 0x42 -> stock tails
cases.append(("changed-a0=0x42,byte=0x11", 0x42,
              {**poke_word(0x1423B3A0, REC), REC + 12: bytes([0x11])}))
# changed path, byte 0x00 vs a0 0x01
cases.append(("changed-a0=0x01,byte=0x00", 0x01,
              {**poke_word(0x1423B3A0, REC), REC + 12: bytes([0x00])}))
# unchanged path: byte == a0 -> no store, no tail (sanity)
cases.append(("unchanged-a0=0x42,byte=0x42", 0x42,
              {**poke_word(0x1423B3A0, REC), REC + 12: bytes([0x42])}))
# null cached pointer -> no tail (sanity)
cases.append(("null-ptr", 0x42, {**poke_word(0x1423B3A0, 0)}))

cid = [fd.CASE0 + 910000]
rows = []
for name, a0, extra in cases:
    image, pokes = fd.ft.build_case(struct, "all-zero", prof0, img)
    pokes = {**pokes, STUB_ADDR: stub, **extra}
    regs = list(regs0)
    regs[0] = a0
    cid[0] += 1
    sc, dc = fd.run_pair(orig, c_bytes, addr, regs, image, pokes, cid[0])
    sr, dr = fd.run_pair(orig, r_bytes, addr, regs, image, pokes, cid[0])
    row = {"case": name, "a0": a0, "c_status": sc, "c_detail": dc[:200],
           "r_status": sr, "r_detail": dr[:200]}
    rows.append(row)
    print(json.dumps(row))
npass_c = sum(1 for r in rows if r["c_status"] == "pass")
npass_r = sum(1 for r in rows if r["r_status"] == "pass")
print(f"SUMMARY: cases {len(rows)}  C pass {npass_c}  RS pass {npass_r}")
