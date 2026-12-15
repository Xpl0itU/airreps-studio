#!/usr/bin/env python3
"""verify_ea — Task EA: the artefact/extent unblocks and the
long solo adjudication, then coverage-partial steering.

Items:
  1. 0x08289b0c — one uninterrupted solo adjudication
     (verify_dz.py run 0x08289b0c --mine equivalent, DZ's
     named next step; the record's emulation is slow and
     every windowed attempt died mid-ladder).
  2. The Unicorn ITSTATE artefact (0x082f50a0 proven in
     DZ §4; 0x082204f0 / 0x0830603e suspected): harness-level
     investigation in itstate_probe.py; fix + regression
     sweep if one exists.
  3. TBH extent pair (0x0824c12c, 0x0828fb28): adjudication
     at the corrected (true) extents, programme CO rule;
     SPAN overrides below carry the corrected spans.
  4. 0x08297810 — harness-completion class: the indirect
     (blx) callee's return modelled via the runners'
     "indirect" call_model key (ENV_MODEL below) plus a
     bespoke dispatch corpus.
  5. 0x082b506c — bespoke steering from 24/42.
  6. Coverage-partial remainder, smallest first.

Modes: run <addr> [--no-bespoke] [--std-cap N] [--mine]
Output: adjudication-ea.json (incremental, one entry per run).
"""
import importlib.util
import json
import os
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))


def _load(name, fn):
    spec = importlib.util.spec_from_file_location(name, HERE / fn)
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m


vdz = _load("verify_dz", "verify_dz.py")
vdn = vdz.vdn
vdp = vdz.vdp
vdw = vdz.vdw
ae2 = vdz.ae2

OUT = Path(os.environ["EA_OUT"]) if "EA_OUT" in os.environ \
    else DECOMP / "cwork/adjudication-ea.json"
vdz.OUT = OUT

# ------------------------------------------------------------ item 3
# TBH extent corrections (programme CO extent rule: the true
# function end is where the next function's code begins,
# recovered from the byte stream — a TBH case target must lie
# inside the span). Filled in by the extent analysis; the
# ledger keeps its recorded extent until the proof lands
# (stage_ea corrects it with the proof).
SPAN_EA = {"0x0824c12c": 1928, "0x0828fb28": 784}
vdz.SPAN.update(SPAN_EA)

# ------------------------------------------------------------ item 4
# 0x08297810: the indirect callee's return becomes the trip
# count of a loop over two further callees. Modelled return
# values are swept by the bespoke corpus; the std runner gets
# a small fixed count so the standard cases can complete at
# all (declared in the PASS text by ae2's call_model note).
DIRECT_08297810 = (0x81FC2E4, 0x81FC270, 0x81FC310, 0x8283798,
                   0x81FC7FC, 0x8281AF0, 0x81FC368, 0x829688C,
                   0x8281EA4, 0x82968CC, 0x82E6628)
ENV_MODEL_EA = {
    "0x08297810": {**{a: [0] for a in DIRECT_08297810},
                   "indirect": [0, 1, 2, 3]},
}
vdz.ENV_MODEL.update(ENV_MODEL_EA)


def _lit_word(insn_addr):
    """The word a pc-relative ldr at insn_addr loads, read
    from the image (literal-pool value = the global's
    address for the pointer variables of 0x08297810)."""
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, \
        CS_MODE_MCLASS
    import struct as _st
    img = vdz.IMG
    off = insn_addr - vdz.cprobe.FLASH_OF_RAW0
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    insn = next(md.disasm(img[off:off + 4], insn_addr))
    imm = insn.operands[1].mem.disp
    lit = ((insn_addr + 4) & ~3) + imm
    loff = lit - vdz.cprobe.FLASH_OF_RAW0
    return _st.unpack("<I", img[loff:loff + 4])[0]


def cases_08297810():
    """0x08297810 (span 678): a device self-test routine.
    It reads a byte count from an indirect callee (blx
    through a RAM function-pointer variable, argument
    0x800), accumulates it into a RAM counter global, then
    walks the received buffer in phases, calling two log
    callees per byte. Under pure abstraction the blx return
    is the entry r0 (a seeded pointer) and every loop over
    it is unbounded — the original completes zero cases
    (RESULTS-DZ section 2). The corpus pokes the four RAM
    globals (counter, buffer pointer, function pointer,
    callback pointer, gate word) to controlled values and
    models the indirect callee's return (the byte count)
    per case; all direct callees are modelled 0 except
    where a case says otherwise."""
    import struct as _st
    S = ae2.VMA_SCRATCH
    OBJ = S + 0x2000
    STUB = 0x08300000
    A_CTR = _lit_word(0x08297818)   # r4: counter variable
    A_BUF = _lit_word(0x0829781A)   # r6: buffer-ptr variable
    A_FN = _lit_word(0x08297824)    # first blx's variable
    A_CB = _lit_word(0x082978F0)    # callback variable
    A_G3 = _lit_word(0x0829796A)    # ==3 path's gate variable
    DIRECT = {a: [0] for a in DIRECT_08297810}

    def mk(seed, ctr0, n, buf, cb=0, g3=0, indirect2=None,
           af0=None):
        cm = dict(DIRECT)
        ind = [n] if indirect2 is None else [n, indirect2]
        cm["indirect"] = ind
        if af0 is not None:
            cm[0x8281AF0] = [af0]
        # The function-pointer variables hold Thumb pointers
        # (bit 0 set): with an even blx target the CPU would
        # switch to ARM state and the abstraction hook never
        # fires (the fetch faults first).
        pokes = {A_CTR: _st.pack("<I", ctr0),
                 A_BUF: _st.pack("<I", OBJ),
                 A_FN: _st.pack("<I", STUB | 1),
                 A_CB: _st.pack("<I", (STUB | 1) if cb else 0),
                 A_G3: _st.pack("<I", g3)}
        return vdw._case(vdw._regs(0, 0, 0, 0), seed=seed,
                         call_model=cm, pokes=pokes,
                         scratch=vdw.scr_with(
                             (OBJ - S, bytes(buf))))

    FF = [0xFF] * 8
    out = []
    # N=0: cbz exit, counter checks, phase-2 empty exit.
    out.append(mk(41001, 0, 0, FF))
    # ctr becomes 2, loop B: byte1 != 0xFF clears the flag,
    # phase 2 runs with byte0 == 1 (call + early return).
    out.append(mk(41002, 0, 2, [0x01, 0x10, 0xFF, 0xFF,
                                0xFF, 0xFF, 0xFF, 0xFF]))
    # ctr becomes 2, loop B all-0xFF: callback blx taken
    # (second indirect call), counter zeroed, exit.
    out.append(mk(41003, 0, 2, FF, cb=1, indirect2=0))
    # ctr becomes 3 (poked): ==3 scan, a non-0xFF byte
    # clears the flag -> phase-2 entry with counter 3.
    out.append(mk(41004, 2, 1, [0xFF, 0xFF, 0x20, 0xFF,
                                0xFF, 0xFF, 0xFF, 0xFF]))
    # ctr becomes 3, scan all-0xFF, gate word set:
    # callback via the ==3 route.
    out.append(mk(41005, 2, 1, FF, cb=1, g3=1, indirect2=0))
    # ctr becomes 3 by accumulation; loop A runs 3 trips.
    out.append(mk(41006, 0, 3, [0x00, 0x01, 0x02, 0x03,
                                0xFF, 0xFF, 0xFF, 0xFF]))
    # Phase 2 with byte0 == 2 (the +0x1c0 sub-path).
    out.append(mk(41007, 0, 2, [0x02, 0x10, 0xFF, 0xFF,
                                0xFF, 0xFF, 0xFF, 0xFF]))
    # Phase 2 with byte0 == 5 (the +0x1e6 sub-path into
    # the +0x188 merge and the 0x8281af0 gate, ret 0).
    out.append(mk(41008, 0, 2, [0x05, 0x10, 0xFF, 0xFF,
                                0xFF, 0xFF, 0xFF, 0xFF]))
    # Phase 2 with byte0 == 0 (the +0x206 block into the
    # same merge).
    out.append(mk(41009, 0, 2, [0x00, 0x10, 0xFF, 0xFF,
                                0xFF, 0xFF, 0xFF, 0xFF]))
    return out


def cases_082b506c():
    """0x082b506c (span 646): a state machine on byte [r4]
    (TBH dispatch on states 0..6), gated at entry by
    ext_082d2d38(byte[G+4], obj) != 0, where G is the
    struct pointed to by the RAM variable at 0x14242404.
    Case bodies set the next state and branch back to the
    dispatch, so one bespoke case can walk a transition
    chain. DZ adjudication: std PASS, generic 148+96,
    coverage 24/42 — the uncovered blocks are the state-0
    flag sub-block, the state-2 result chain, the state-4
    second chain, and the state-5/6 sub-paths. The corpus
    pokes the G pointer, builds G / the [G+0x118] object /
    the ext_082d287c result struct in scratch, and models
    the three result callees per case."""
    import struct as _st
    S = ae2.VMA_SCRATCH
    OBJ, G, P118, R7 = S + 0x2000, S + 0x3000, S + 0x3800, \
        S + 0x4000
    A_GVAR = 0x14242404
    BASE = {0x82D2D38: [1], 0x82CF654: [0], 0x82D2E0C: [0],
            0x829B5D8: [0], 0x82D2E18: [0], 0x82B4A04: [0],
            0x82D198A: [0], 0x81FD344: [0], 0x82D0E28: [0],
            0x83090A0: [0], 0x8309150: [0], 0x82D1942: [0],
            0x829C710: [0], 0x829CD7A: [0], 0x82D11A0: [0]}

    def W(off, val):
        return (off, _st.pack("<I", val))

    def H(off, val):
        return (off, _st.pack("<H", val))

    def B(off, val):
        return (off, bytes([val]))

    def mk(seed, state, cm_extra, g5=0, ge=0, p5=0, p4=0,
           r7hw=(0x10, 100, 40)):
        cm = dict(BASE)
        cm.update(cm_extra)
        # P118+4 is read both as a halfword (state 5) and
        # as two bytes (state 6): p4/p5 are its two bytes.
        scr = [B(OBJ - S, state),
               B(G - S + 4, 0x42), B(G - S + 5, g5),
               B(G - S + 0xE, ge),
               W(G - S + 0x118, P118),
               B(G - S + 0x111, 0x90), B(G - S + 0x112, 0x70),
               B(G - S + 0x114, 0xFF),
               H(G - S + 0x96, 0x20),
               B(P118 - S + 4, p4), B(P118 - S + 5, p5),
               H(R7 - S, r7hw[0]), H(R7 - S + 8, r7hw[1]),
               H(R7 - S + r7hw[0] + 3, r7hw[2])]
        return vdw._case(vdw._regs(OBJ, 0, 0, 0), seed=seed,
                         call_model=cm,
                         pokes={A_GVAR: _st.pack("<I", G)},
                         scratch=vdw.scr_with(*scr))

    out = []
    # state 0, byte[G+5] == 1: the flag sub-block, then
    # state 1 (exit).
    out.append(mk(42001, 0, {}, g5=1))
    # state 2, ext_082d287c returns 0: immediate exit.
    out.append(mk(42002, 2, {0x82D287C: [0]}))
    # state 2, result struct, ext_082b4918 returns 0: the
    # 51ae fixup block + 51c2, re-dispatch, second 287c
    # returns 0 -> exit.
    out.append(mk(42003, 2, {0x82D287C: [R7, 0],
                             0x82B4918: [0]}))
    # state 2, 4918 != 0, halfword diff negative (bmi):
    # ext_082afb5a returns 0 -> the 5178 block, exit 1.
    out.append(mk(42004, 2, {0x82D287C: [R7],
                             0x82B4918: [1],
                             0x82AFB5A: [0]},
                  r7hw=(0x10, 100, 40)))
    # state 2, same diff, 082afb5a returns a struct:
    # the 5152 block, exit 2.
    out.append(mk(42005, 2, {0x82D287C: [R7],
                             0x82B4918: [1],
                             0x82AFB5A: [P118]},
                  r7hw=(0x10, 100, 40)))
    # state 2, halfword diff positive small: the 5130
    # abs block into the 5182 block, state 6 set, exit 0.
    out.append(mk(42006, 2, {0x82D287C: [R7],
                             0x82B4918: [1]},
                  r7hw=(0x10, 40, 100)))
    # state 4, 287c returns 0: exit.
    out.append(mk(42007, 4, {0x82D287C: [0]}))
    # state 4, 287c returns the struct: the 51ee block,
    # state 5; [P118+4] == 0 -> 524e, 082b4a4c != 0 ->
    # 5258, state 6; 287c returns 0, byte[G+0xe] has bit
    # 3 set -> bmi exit.
    out.append(mk(42008, 4, {0x82D287C: [R7, 0],
                             0x82B4A4C: [1]},
                  ge=0x08))
    # state 5, [P118+4] == 0, 082b4a4c returns 0: exit 1.
    out.append(mk(42009, 5, {0x82B4A4C: [0]}))
    # state 5, [P118+4] != 0, 082b4a4c != 0: the 5226
    # block, exit 0.
    out.append(mk(42010, 5, {0x82B4A4C: [1]}, p4=0x22))
    # state 6, 287c returns 0, byte[G+0xe] bit 3 clear:
    # the 5284 block; byte[P118+5] == 0 -> 528e/529a,
    # 287c return was 0 -> the 516e exit 2.
    out.append(mk(42011, 6, {0x82D287C: [0]}, ge=0x00,
                  p5=0))
    # state 6, byte[P118+5] == 3: the 52d0 decrement
    # sub-path into 529a; 287c returned the struct ->
    # 8309150, exit 2.
    out.append(mk(42012, 6, {0x82D287C: [R7]}, p5=3))
    # state 6, byte[P118+5] == 0, byte[P118+4] == 1:
    # the 52da decrement sub-path into 529a/529e.
    out.append(mk(42013, 6, {0x82D287C: [0]}, p5=0,
                  p4=1))
    return out


BUILDERS_EA = {"0x08297810": cases_08297810,
               "0x082b506c": cases_082b506c}
vdz.BUILDERS.update(BUILDERS_EA)

if __name__ == "__main__":
    if sys.argv[1] == "run":
        sc = None
        if "--std-cap" in sys.argv:
            sc = int(sys.argv[sys.argv.index("--std-cap") + 1])
        if "--mine" in sys.argv:
            vdz.MINE.add(sys.argv[2])
        vdz.run_unit(sys.argv[2],
                     bespoke="--no-bespoke" not in sys.argv,
                     std_cap=sc)
