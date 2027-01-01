"""Directed leg for 0x081f8d70 (Task OZ P1-L2) — observes the
7 key-dispatch tail branches to handler entries below the
record, which the standard corpora only partially form (the
P1-J gate saw 1 failure, at the 0x220 block; blocks 9/16).

Construction (OE / P1-C pattern): poke a capture stub over
EACH handler entry. The stub stores the tail-arrival
registers r0, r1 (the only live arrival state: every handler
overwrites r2/r3 before any use — r3 = r1 is each handler's
first move) to RAM capture slot 0x04006000 and returns via
bx lr:

    <handler>: ldr.w   ip, [pc, #8]        ; ip = 0x04006000
               stmia.w ip!, {r0, r1}       ; capture arrival
               bx      lr
               nop (literal alignment)
               .word 0x04006000

Cases seed a RAM record at 0x04006100 with the key halfword
at +4 set to each accepted key (0x200, 0x201, 0x20E, 0x20F,
0x220, 0x240, 0x250) plus one rejected key (0x123, sanity:
no capture, return 0). a2 (the payload pointer, becomes the
handler's r1) = 0x04006200. Stock and both candidates run
under identical pokes and case ids, so the pair runner's
register + memory comparison covers the capture words: a
candidate that returns a0 without the tail never writes the
capture slot and FAILS the accepted cases; one that restores
the dispatch PASSES.
"""
import sys, json
sys.path.insert(0, "/home/hatch/workspace/airreps/oz-wt/decomp/cwork/tools")
import fn_diff_test as fd
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS

addr = 0x081F8D70
CAPTURE = 0x04006000
REC = 0x04006100
PAYLOAD = 0x04006200
HANDLERS = {0x200: 0x081F8A94, 0x201: 0x081F8AFE, 0x20E: 0x081F8BBA,
            0x20F: 0x081F8BFA, 0x220: 0x081F8C54, 0x240: 0x081F8C94,
            0x250: 0x081F8CC4}
stub = bytes([
    0xDF, 0xF8, 0x08, 0xC0,  # ldr.w ip, [pc, #8]  -> literal below
    0xAC, 0xE8, 0x03, 0x00,  # stmia.w ip!, {r0, r1}
    0x70, 0x47,              # bx lr
    0x00, 0xBF,              # nop to literal
]) + CAPTURE.to_bytes(4, "little")
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB + CS_MODE_MCLASS)
print("stub disassembly (self-check):")
for ins in md.disasm(stub[:12], HANDLERS[0x200]):
    print(f"  {ins.address:#010x}: {ins.mnemonic} {ins.op_str}")
print(f"  literal: {int.from_bytes(stub[12:16],'little'):#010x}")

reg = fd.registry(); led = fd.ledger()
rec = fd.resolve_record(addr, reg, led)
print("record:", json.dumps(rec))
img = fd.ft.IMAGE.read_bytes()
orig, c_bytes, r_bytes = fd.compile_candidates(addr, rec, reg)
struct = fd.ft.derive(addr, rec["size"], img)
prof0 = dict(fd.ft.PROFILES)["all-zero"]
regs0 = fd.ft.base_regs(struct)

cases = [(f"key=0x{k:03x}->handler 0x{h:08x}", k)
         for k, h in sorted(HANDLERS.items())]
cases.append(("key=0x123 rejected (sanity)", 0x123))

cid = [fd.CASE0 + 920000]
rows = []
for name, key in cases:
    image, pokes = fd.ft.build_case(struct, "all-zero", prof0, img)
    for h in HANDLERS.values():
        pokes[h] = stub
    pokes[REC + 4] = key.to_bytes(2, "little")
    pokes[REC + 1] = bytes([0x42])
    regs = list(regs0)
    regs[0] = REC
    regs[2] = PAYLOAD
    cid[0] += 1
    sc, dc = fd.run_pair(orig, c_bytes, addr, regs, image, pokes, cid[0])
    sr, dr = fd.run_pair(orig, r_bytes, addr, regs, image, pokes, cid[0])
    row = {"case": name, "c_status": sc, "c_detail": dc[:200],
           "r_status": sr, "r_detail": dr[:200]}
    rows.append(row)
    print(json.dumps(row))
npass_c = sum(1 for r in rows if r["c_status"] == "pass")
npass_r = sum(1 for r in rows if r["r_status"] == "pass")
print(f"SUMMARY: cases {len(rows)}  C pass {npass_c}  RS pass {npass_r}")
