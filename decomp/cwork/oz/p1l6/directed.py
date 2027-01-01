"""Directed legs for OZ P1-L6 — observe the restored
tail calls of ASM-AUDIT-P1K5 shard-5 records, P1-L5A /
P1-L5B construction. Capture stub over each tail target
stores arrival r0..r3 to a RAM slot and returns via bx lr;
stock and both candidates run under identical pokes, so
the pair runner's register + memory comparison covers the
capture words. stub_sp additionally stores the arrival
[sp] word at slot+16 (the cap5 form for 0x082609b8's and
0x081d4768's log calls: stock BLs, so a post-fix candidate
BL is modelled and writes nothing, exactly like stock,
while a sibcalling candidate tail-arrives and writes).

Usage: directed.py <tag|all>
"""
import sys, json
sys.path.insert(0, "/home/hatch/workspace/airreps/oz-wt/decomp/cwork/tools")
import fn_diff_test as fd
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS

CAP = 0x04006000
CAP2 = 0x04006040
RAM = 0x04006300

def stub(slot):
    return bytes([
        0xDF, 0xF8, 0x08, 0xC0,  # ldr.w ip, [pc, #8]
        0xAC, 0xE8, 0x0F, 0x00,  # stmia.w ip!, {r0, r1, r2, r3}
        0x70, 0x47,              # bx lr
        0x00, 0xBF,              # nop to literal
    ]) + slot.to_bytes(4, "little")

def stub_mask(slot, mask):
    # capture stub storing only the registers in mask
    # (live-at-target registers whose stock values the
    # record itself sets deterministically).
    return bytes([
        0xDF, 0xF8, 0x08, 0xC0,  # ldr.w ip, [pc, #8]
        0xAC, 0xE8, mask & 0xFF, (mask >> 8) & 0xFF,  # stmia.w ip!, {mask}
        0x70, 0x47,              # bx lr
        0x00, 0xBF,              # nop to literal
    ]) + slot.to_bytes(4, "little")

def stub_sp(slot):
    # capture r0..r3 at slot, arrival [sp] word at slot+16
    return bytes([
        0xDF, 0xF8, 0x10, 0xC0,  # ldr.w ip, [pc, #16]
        0xAC, 0xE8, 0x0F, 0x00,  # stmia.w ip!, {r0, r1, r2, r3}
        0x00, 0x98,              # ldr r0, [sp]
        0x4C, 0xF8, 0x00, 0x00,  # str.w r0, [ip]
        0x70, 0x47,              # bx lr
        0x00, 0xBF,              # nop
        0x00, 0xBF,              # nop
    ]) + slot.to_bytes(4, "little")

def stub_82832ec(slot):
    # 0x82832ec reads no entry register: it returns
    # word[0x1424142C] (0 in these cases) or tails on.
    # The stub proves arrival with a constant marker and
    # emulates the return: slot[0] = 0xABCD1234,
    # slot[1] = the global word. Pools at +16/+20/+24.
    return bytes([
        0x03, 0x4B,              # ldr r3, [pc, #12] -> global addr @+16
        0x1A, 0x68,              # ldr r0, [r3]
        0x03, 0x4B,              # ldr r3, [pc, #12] -> slot @+20
        0x04, 0x49,              # ldr r1, [pc, #16] -> marker @+24
        0x19, 0x60,              # str r1, [r3]
        0x58, 0x60,              # str r0, [r3, #4]
        0x70, 0x47,              # bx lr
        0x00, 0xBF,              # nop
    ]) + (0x1424142C).to_bytes(4, "little") \
      + slot.to_bytes(4, "little") + (0xABCD1234).to_bytes(4, "little")

def ret_stub(ptr):
    # movs r0, #0 via literal: ldr r0,[pc,#0]; bx lr; .word ptr
    return bytes([0x00, 0x48, 0x70, 0x47]) + ptr.to_bytes(4, "little")

def wd(v): return v.to_bytes(4, "little")
def hw(v): return v.to_bytes(2, "little")

CALL_MODELS = {}

# 082de568: capture only r0/r1/r2 — stock's r3 at the
# tail is loaded from its literal pool (0x04025B98),
# which the formed image does not reproduce for the
# stock side (ground-truth stock r3 reads the harness
# pattern 0x30004400); both candidate blobs materialise
# the exact architectural value 0x04025B98 before the
# b.w (blob-full-082de568.txt). r3 is a stock-state
# carry to a RAM-resident log body whose reads are not
# byte-visible here.
STUBKIND = {"082609b8": ("sp", None), "081d4768": ("sp", None), "082de568": ("mask", 0x7)}

BUF = 0x04006400

# tag -> (addr, [(stub_addr, slot)], [(case_name, {reg: val}, {poke_addr: bytes})])
RECS = {
 "082d0d90": (0x082D0D90, [(0x082D0830, CAP)], [
    ("selector 0", {0: RAM, 1: 0xAA, 2: BUF, 3: 0x33333333},
     {RAM: bytes([0]), RAM + 5: bytes([0]), BUF: hw(0x20)}),
    ("selector 1, byte-8 == 6, byte-2 != 0 (log subpath)",
     {0: RAM, 1: 0xAA, 2: BUF, 3: 0x33333333},
     {RAM: bytes([1]), BUF: hw(0x20), BUF + 0x20 - 8: bytes([6]),
      BUF + 0x20 - 2: bytes([3])}),
    ("selector 7 (log path)", {0: RAM, 1: 0xAA, 2: BUF, 3: 0x33333333},
     {RAM: bytes([7]), BUF: hw(0x20)}),
 ]),
 "0835e2b0": (0x0835E2B0, [(0x0834BBE0, CAP)], [
    ("all zero", {}, {}),
    ("a1/a2/a3 distinct", {1: 0x11111111, 2: 0x22222222, 3: 0x33333333}, {}),
 ]),
 "082d5f30": (0x082D5F30, [(0x082D5EFC, CAP)], [
    ("formed chain, value 0, hw bits clear",
     {1: 0x11111111},
     {0x0402445C + 32: wd(RAM), RAM + 28: wd(RAM + 0x100),
      RAM + 0x100 + 4: wd(RAM + 0x200), RAM + 0x200 + 4: wd(0)}),
 ]),
 "082de568": (0x082DE568, [(0x08309200, CAP)], [
    ("a0=RAM, head halfword 0x10", {0: RAM}, {RAM: hw(0x10)}),
 ]),
 "08249c34": (0x08249C34, [(0x081E640C, CAP)], [
    ("change path: cur 5, stored 3, table entry 0",
     {0: RAM}, {RAM: bytes([5]), 0x1423AE0E: bytes([3]),
                0x1423AE10 + 12: wd(0)}),
 ]),
 "081d4768": (0x081D4768, [(0x08309E10, CAP), (0x08309260, CAP2)], [
    ("out of range (a0=0)", {0: 0}, {}),
    ("in range (a0=0x9C4, cap5 log call)", {0: 0x9C4}, {}),
 ]),
 "08238dbc": (0x08238DBC, [(0x081D7880, CAP)], [
    ("linked record: link word nonzero",
     {0: RAM, 1: RAM + 0x400},
     {RAM + 36: wd(0x1234), RAM + 32: wd(0x5678)}),
    ("unlinked record: link word 0 (sanity)",
     {0: RAM, 1: RAM + 0x400}, {RAM + 36: wd(0)}),
 ]),
 "082609b8": (0x082609B8, [(0x08309260, CAP)], [
    ("a0=0, flag 0 (no change)", {0: 0}, {0x1423B45B: bytes([0])}),
    ("a0=1, flag 0 (change)", {0: 1}, {0x1423B45B: bytes([0])}),
 ]),
 "0821fd24": (0x0821FD24, [(0x0821FC88, CAP)], [
    ("mode path (mode byte 2)", {3: 0x33333333},
     {0x14234754 + 60: bytes([2])}),
    ("walk path (mode 0, table all zero)", {3: 0x33333333},
     {0x14234754 + 60: bytes([0]),
      **{0x14234754 + 0x14 + 4 * i: wd(0) for i in range(10)}}),
 ]),
}

def run_rec(tag):
    addr, stubs, cases = RECS[tag]
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB + CS_MODE_MCLASS)
    pokes_stub = {}
    kind = STUBKIND.get(tag)
    for sa, slot in stubs:
        if kind and kind[0] == "sp":
            st = stub_sp(slot)
        elif kind and kind[0] == "mask":
            st = stub_mask(slot, kind[1])
        elif kind and kind[0] == "marker82832ec":
            st = stub_82832ec(slot)
        else:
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
    cid = [fd.CASE0 + 950000]
    rows = []
    for name, regov, extra in cases:
        image, pokes = fd.ft.build_case(struct, "all-zero", prof0, img)
        pokes = {**pokes, **pokes_stub, **extra}
        regs = list(regs0)
        for k, v in regov.items():
            regs[k] = v
        cid[0] += 1
        cm = CALL_MODELS.get(tag)
        if cm:
            sc, dc = fd.ft.run_case(orig, c_bytes, addr, regs, image, pokes, cid[0], call_model=cm)
            sr, dr = fd.ft.run_case(orig, r_bytes, addr, regs, image, pokes, cid[0], call_model=cm)
        else:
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
