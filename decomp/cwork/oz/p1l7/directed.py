"""Directed legs for OZ P1-L7 — observe the restored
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

CALL_MODELS = {"08279960": {0x08282A20: [1], 0x08281AF0: [0x12345000]}}

# 082de568: capture only r0/r1/r2 — stock's r3 at the
# tail is loaded from its literal pool (0x04025B98),
# which the formed image does not reproduce for the
# stock side (ground-truth stock r3 reads the harness
# pattern 0x30004400); both candidate blobs materialise
# the exact architectural value 0x04025B98 before the
# b.w (blob-full-082de568.txt). r3 is a stock-state
# carry to a RAM-resident log body whose reads are not
# byte-visible here.
STUBKIND = {"08266534": ("sp", None)}

BUF = 0x04006400

# tag -> (addr, [(stub_addr, slot, kind)], cases)
# kind: None=full capture, "sp"=cap5 (r0..r3 + arrival [sp]),
# ("mask", m)=capture only registers in m.
RECS = {
 "082263f0": (0x082263F0, [(0x082263BC, CAP, None)], [
    ("distinct args", {0: 0x11111111, 1: 0x22222222, 2: 0x33333333, 3: 0x44444444}, {}),
    ("all zero", {}, {}),
 ]),
 "082d4a34": (0x082D4A34, [(0x082D11A0, CAP, ("mask", 0x3))], [
    ("a3=0, head hw 0x20", {0: RAM, 1: 0xAA, 2: BUF, 3: 0}, {RAM: hw(0x20)}),
 ]),
 "0829bda2": (0x0829BDA2, [(0x082D11A0, CAP, ("mask", 0x3))], [
    ("formed: buf hw 0x20", {0: RAM, 1: RAM + 0x400, 2: 0x22222222, 3: 0x33333333},
     {RAM + 0x400: hw(0x20)}),
 ]),
 "08279960": (0x08279960, [(0x08279918, CAP, None)], [
    ("main exit, a2=0", {0: RAM, 1: RAM + 0x400, 2: 0, 3: 0x33333333},
     {RAM + 0x400 + 2: hw(0x10)}),
 ]),
 "0825fa00": (0x0825FA00, [(0x0824AA70, CAP, None)], [
    ("success path", {0: 0x11111111, 1: 0x40, 2: 1, 3: 0x44444444}, {}),
 ]),
 "082d1942": (0x082D1942, [(0x08309150, CAP, None), (0x083091C0, CAP2, "sp")], [
    ("matched: link fields equal", {0: RAM, 1: 0x11111111, 2: 0x22222222, 3: 0x33333333},
     {RAM: wd(RAM + 0x100), RAM + 4: wd(0x55), RAM + 0x100 + 8: wd(0x55),
      RAM + 0x100 + 12: wd(0x99)}),
    ("mismatch: link fields differ (cap5 mid call)", {0: RAM, 1: 0x11111111, 2: 0x22222222, 3: 0x33333333},
     {RAM: wd(RAM + 0x100), RAM + 4: wd(0x55), RAM + 0x100 + 8: wd(0x66),
      RAM + 0x100 + 12: wd(0x99)}),
 ]),
 "08266534": (0x08266534, [(0x08309E10, CAP, "sp")], [
    ("steering: arg0=4, arg1=0, arg2=2, stored byte 2", {0: 4, 1: 0, 2: 2, 3: 0x33333333},
     {0x1424050A + 15: bytes([2])}),
 ]),
}

def run_rec(tag):
    addr, stubs, cases = RECS[tag]
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB + CS_MODE_MCLASS)
    pokes_stub = {}
    for sa, slot, kind in stubs:
        if kind == "sp":
            st = stub_sp(slot)
        elif isinstance(kind, tuple) and kind[0] == "mask":
            st = stub_mask(slot, kind[1])
        elif kind and kind[0] == "marker82832ec":
            st = stub_82832ec(slot)
        else:
            st = stub(slot)
        print(f"stub @0x{sa:08x} slot 0x{slot:08x} kind {kind}:")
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
