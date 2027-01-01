"""Directed legs for OZ P1-L5A — observe the restored
tail calls of ASM-AUDIT-P1K4 shard-4 records, OE / P1-G /
P1-L4 construction.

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
one that restores the tail with the stock registers
PASSES. 0x0836173c has no tail: its directed case forms
the walk structure in RAM and compares the return value
directly. 0x08202eb8's tail target is data-dependent: its
case pokes a return-pointer stub over the modelled
lookup callee and points word[result+0x14] at the capture
stub (thumb bit set, as stock's formed pointers carry).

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

CALL_MODELS = {"08202eb8": {0x08202D60: [RAM]},
               "081d4440": {0x081D341C: [0]}}

STUBKIND = {"08204fc4": ("mask", 0x3), "0825d288": ("mask", 0x3),
            "082954dc": ("marker82832ec", None)}

# tag -> (addr, [(stub_addr, slot)], [(case_name, {reg: val}, {poke_addr: bytes})])
RECS = {
 "081d6a90": (0x081D6A90, [(0x081D6A4C, CAP)], [
    ("all zero", {}, {}),
    ("a1/a2/a3 distinct", {1: 0x11111111, 2: 0x22222222, 3: 0x33333333}, {}),
 ]),
 "08202eb8": (0x08202EB8, [(0x081D6A4C, CAP)], [
    # lookup callee modelled (call_model in CALL_MODELS)
    # to return RAM; word[RAM+0x14] points at the capture
    # stub (thumb bit set, as stock's formed pointers
    # carry).
    ("indirect tail via formed pointer", {1: 0},
     {RAM + 0x14: wd(0x081D6A4D)}),
 ]),
 "08204fc4": (0x08204FC4, [(0x081FA474, CAP)], [
    ("all zero (main path)", {}, {}),
 ]),
 "0822ba44": (0x0822BA44, [(0x0822B738, CAP)], [
    ("all zero", {}, {}),
    ("a2=7 (saved=2 arm)", {2: 7}, {}),
 ]),
 "08255fd8": (0x08255FD8, [(0x08255CA0, CAP), (0x08256E10, CAP2)], [
    ("state=1 (tail 0x8255ca0)", {1: RAM}, {RAM: bytes([1])}),
    ("state=4 (tail 0x8256e10)", {1: RAM}, {RAM: bytes([4])}),
    ("state=6 (plain return, sanity)", {1: RAM}, {RAM: bytes([6])}),
 ]),
 "0825d288": (0x0825D288, [(0x08244074, CAP)], [
    ("mode=2, a0=1 (tail; callee writes via capture)",
     {0: 1}, {0x14207D1E: bytes([2])}),
    ("mode=2, a0=0 (plain return, sanity)",
     {0: 0}, {0x14207D1E: bytes([2])}),
 ]),
 "082603a0": (0x082603A0, [(0x081FA474, CAP)], [
    ("all zero", {}, {}),
 ]),
 "082867b0": (0x082867B0, [(0x08286768, CAP)], [
    ("a0=RAM, field=0", {0: RAM}, {RAM + 16: wd(0)}),
    ("a0=RAM, field=0x500 (callee chain differs)",
     {0: RAM}, {RAM + 16: wd(0x500)}),
 ]),
 "082954dc": (0x082954DC, [(0x082832EC, CAP)], [
    ("all zero", {}, {}),
    ("code=0x34", {0: 0x34}, {}),
 ]),
 "081d4440": (0x081D4440, [(0x081DD85C, CAP)], [
    ("a0=5, guards on (the K4 joint case)",
     {0: 5}, {0x14209B0A: bytes([1]), 0x14209E74: hw(1)}),
 ]),
 "0836173c": (0x0836173C, [], [
    # tag 0x40: (tag & 6) != 6, (tag & 0x11) == 0 -> walk.
    # list count 2; node1 flag odd, node2 flag even ->
    # stock walks both nodes and returns 0; the pre-fix
    # twins start at index 0x40 and return 1 at once.
    ("walk: tag=0x40, count=2, node2 flag even",
     {0: RAM},
     {RAM: bytes([0x40]), RAM + 564: wd(RAM + 0x100),
      RAM + 0x100 + 68: wd(RAM + 0x200), RAM + 0x100 + 6: bytes([2]),
      RAM + 0x200 + 1: bytes([1]), RAM + 0x200 + 568: wd(RAM + 0x300),
      RAM + 0x300 + 1: bytes([0])}),
 ]),
}

def run_rec(tag):
    addr, stubs, cases = RECS[tag]
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB + CS_MODE_MCLASS)
    pokes_stub = {}
    kind = STUBKIND.get(tag)
    for sa, slot in stubs:
        if kind and kind[0] == "mask":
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
