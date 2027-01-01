"""Directed capture legs for OZ P1-L8.

0833e464: stub over the tail target 0x833ec54 captures the
arrival r0..r3, then returns via bx lr. Stock tail-arrives
(pop done, SP restored); a fixed candidate BL-arrives and
returns the stub's r0. A candidate that drops the tail
never writes the capture slot -> FAIL.

0828f1a8: stub over the veneer 0x828380c captures the
arrival r0..r3, then returns via bx lr. Cases run the
loop-exit path (head word at [0x14241904+4] == 0 at the
loop head). Stock tail-arrives with (0x14241904, 0, 0x10,
r3=head0=0); a candidate that drops the tail never writes
the capture -> FAIL.

Usage: directed.py <tag|all>
"""
import sys, json
sys.path.insert(0, "/home/hatch/workspace/airreps/oz-wt/decomp/cwork/tools")
import fn_diff_test as fd
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS

CAP = 0x04006000

def cap_stub(slot):
    return bytes([
        0xDF, 0xF8, 0x0C, 0xC0,  # ldr.w ip, [pc, #12]
        0xAC, 0xE8, 0x0F, 0x00,  # stmia.w ip!, {r0, r1, r2, r3}
        0x70, 0x47,              # bx lr
        0x00, 0xBF,              # nop to literal
        0x00, 0xBF,
    ]) + slot.to_bytes(4, "little")

RECS = {
 "0833e464": (0x0833E464, 0x0833EC54, cap_stub(CAP), [
    ("all zero (a0=0 path)", {}, {}),
    ("a0=0, a3=0x12345678", {3: 0x12345678}, {}),
 ]),
 "0828f1a8": (0x0828F1A8, 0x0828380C, cap_stub(CAP), [
    ("all zero (head==0 at loop head)", {}, {}),
    ("entry args distinct junk, head==0", {0: 0x11111111, 1: 2, 2: 3, 3: 0x44444444}, {}),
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
    try:
        orig, c_bytes, r_bytes = fd.compile_candidates(addr, rec, reg)
    except Exception as e:
        print("compile_candidates failed:", e)
        orig, c_bytes, r_bytes = None, None, None
        # Rust-only fallback via fn_diff internals is not available;
        # report and stop for this record.
        return
    struct = fd.ft.derive(addr, rec["size"], img)
    prof0 = dict(fd.ft.PROFILES)["all-zero"]
    regs0 = fd.ft.base_regs(struct)
    cid = [fd.CASE0 + 960000]
    rows = []
    for name, regov, extra in cases:
        image, pokes = fd.ft.build_case(struct, "all-zero", prof0, img)
        pokes = {**pokes, sa: st, **extra}
        regs = list(regs0)
        for k, v in regov.items():
            regs[k] = v
        cid[0] += 1
        row = {"case": name}
        if c_bytes is not None:
            sc, dc = fd.run_pair(orig, c_bytes, addr, regs, image, pokes, cid[0])
            row.update({"c_status": sc, "c_detail": dc[:200]})
        if r_bytes is not None:
            sr, dr = fd.run_pair(orig, r_bytes, addr, regs, image, pokes, cid[0])
            row.update({"r_status": sr, "r_detail": dr[:200]})
        rows.append(row)
        print(json.dumps(row), flush=True)
    for leg in ("c_status", "r_status"):
        if any(leg in r for r in rows):
            n = sum(1 for r in rows if r.get(leg) == "pass")
            print(f"SUMMARY {tag} {leg}: pass {n}/{len(rows)}")

if __name__ == "__main__":
    which = sys.argv[1] if len(sys.argv) > 1 else "all"
    for tag in (RECS if which == "all" else [which]):
        run_rec(tag)
