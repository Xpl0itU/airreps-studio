#!/usr/bin/env python3
"""verify_ei — Task EI: frame-poke + entry-state tranche.

Item 1: the frame-poke harness model (frame_poke.py) —
cases for FRAME_POKE_RECORDS have their absolute stack
pokes converted to candidate `_frame` pokes
(split_pokes), applied after the candidate's entry
zeroing; the original receives them at the absolute
addresses. Declared per record here, like the other
environment models.

Item 2: 0x082e87dc — EG's "entry-flag" ceiling audited:
no residual gate consumes entry APSR (the first
flag-affecting instruction in the span is the `orrs` at
0x082e87fe, inside the span). The six residual blocks
are gated on CALLER stack arguments ([sp+0x78..0x90] at
entry = [E+0x00..0x18], E = entry SP) and entry
registers; they are hand-formed below, delivered to the
candidate through the frame-poke model (offsets at and
above FRAME_PAD are the caller-memory region).

Item 3: 0x081d8aa8 hand steering (the synthesiser's
unsatisfiable edge at 0x081d8aec is a solver provenance
loss — see RESULTS-EI).

Item 4: synthesis-first (synth-ei/, falling back to
EG's synth-eg/) + hand residual over the EG stay slice.

Modes: run <addr> [--no-bespoke] [--std-cap N] [--mine]
Output: adjudication-ei.json (incremental).
"""
import importlib.util
import json
import os
import struct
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
ss = _load("steering_synth", "steering_synth.py")
fp = _load("frame_poke", "frame_poke.py")
vdw = vdz.vdw
ae2 = vdz.ae2

OUT = Path(os.environ["EI_OUT"]) if "EI_OUT" in os.environ \
    else DECOMP / "cwork/adjudication-ei.json"
vdz.OUT = OUT

SYNTH_DIRS = [DECOMP / "cwork" / "synth-ei",
              DECOMP / "cwork" / "synth-eg"]

# Records whose bespoke cases are delivered through the
# frame-poke model (Task EI item 1). Per-record, like
# RELATIVIZE / SP_SHIFT in verify_dz.
FRAME_POKE_RECORDS = {"0x0824e3c8", "0x082e87dc"}

# Task EI: 0x0824e3c8's hand case A returns a
# stack-derived pointer (r0 differs by the constant
# frame delta 0x420) — the Task DY frame-pointer
# relativization class, declared per record here.
vdz.RELATIVIZE.add("0x0824e3c8")

HAND = {}


def _synth_cases(addr_s):
    # Cases from every synth dir are COMBINED (EI's own
    # pass first, then EG's): an EI synth file with zero
    # solved targets must not shadow EG's cases for the
    # record (found in EI's first slice pass: several
    # records' block counts dropped purely because the
    # empty synth-ei file hid the synth-eg corpus).
    cases = []
    for d in SYNTH_DIRS:
        p = d / f"{addr_s}.json"
        if p.exists():
            cases += ss.load_cases(str(p), addr_s)
    return cases


def _convert(case):
    """Move a case's absolute stack pokes into
    frame_pokes (frame-poke model)."""
    c = dict(case)
    fpk, rest = fp.split_pokes(c.get("pokes"))
    if fpk:
        c["pokes"] = rest or None
        c["frame_pokes"] = fpk
    return c


def _builder(addr_s):
    def build():
        cases = _synth_cases(addr_s)
        if addr_s in HAND:
            cases = cases + HAND[addr_s]()
        if addr_s in FRAME_POKE_RECORDS:
            cases = [_convert(c) for c in cases]
        return cases
    return build


# ------------------------------------------------- item 2

def _cases_082e87dc():
    """Hand-formed caller-stack cases for the six
    residual blocks (see module docstring for the gate
    audit). E = entry SP = 0x20008000; the function's
    [sp+0x78..0x90] loads read [E+0x00..0x18]. All stack
    pokes are delivered via the frame-poke model.
    Entry registers: r1 is the base pointer the
    0x082e8890 block dereferences (r3 = entry r3 = 0
    keeps its arithmetic at r1 itself); scratch is
    zero-filled, so unpoked slots read 0 on both sides.
    """
    E = fp.SP0
    S = ae2.VMA_SCRATCH
    OBJ = S + 0xC000

    def W(off, val):
        return (E + off, struct.pack("<I", val))

    def H(off, val):
        return (E + off, struct.pack("<H", val))

    def mk(pokes, a0, a1, a2, a3, seed):
        return vdw._case(vdw._regs(a0, a1, a2, a3), seed=seed,
                         pokes=dict(pokes))

    out = []
    # Case A -> 0x082e88ac, 0x082e8902, 0x082e8906:
    # ldrsh[E+4] = ldrsh[E+8] = 1 (orrs at 0x082e87fe
    # != 0 -> 881c branch; cmp at 0x082e88a8 compares
    # register r3 = ldrsh[E+4] against [sp+8] =
    # ldrsh[E+8] — equal, fall through to 88ac);
    # entry r3 == entry r2 == 0 (beq at 88b0 -> 8902);
    # word[E+0xc] == word[E+0x10] == 0 (bne at 8904
    # not taken -> 8906).
    out.append(mk([H(4, 1), H(8, 1)], OBJ, OBJ, 0, 0, 71001))
    # Case B -> 0x082e88de, 0x082e88e8: ldrsh[E+4] = 3
    # (orrs != 0), word[E+0] = 5 != [sp+8] = ldrsh[E+8]
    # = 0 (bne at 88a8 -> 88b2); word[E+0x18] = 0 (blt
    # at 88d0 not taken -> 88d2); [sp+8] == 0 (bne at
    # 88da not taken -> 88de); entry r0 != entry r1
    # (beq at 88e4 not taken -> 88e8).
    out.append(mk([H(4, 3), W(0, 5)], OBJ, OBJ + 0x100, 0, 0,
                  71002))
    # Case C -> 0x082e890c: as B, but word[E+0x18] = 4
    # (blt at 88d0 taken -> 890c); entry r2 is a valid
    # pointer for the 890c loop's [r2] load.
    out.append(mk([H(4, 3), W(0, 5), W(0x18, 4)],
                  OBJ, OBJ + 0x100, OBJ + 0x200, 0, 71003))
    return out


HAND["0x082e87dc"] = _cases_082e87dc


# ------------------------------------------------- item 1 residual

def _cases_0824e3c8():
    """Hand cases for 0x0824e3c8's four residual blocks
    (RESULTS-EI item 1). Base: synthesis case 1 (forms
    the local buffer at running-sp+0x34 via a 112-byte
    blob at SP0-0x70; 0x824daec and 0x82652f0 modelled).
    The function's own entry calls are abstracted, so
    the formed bytes survive to the gates.
    Case A -> 0x0824e626: buffer byte +0x34 = 3 (gate
    at 0x0824e446 not taken; sum gate at 0x0824e458
    3+0 != 2 -> 0x0824e482, where r8 = 3); 0x824daec
    returns 1 (r5 != 0: at 0x0824e50e r7 = 2, the
    0x0824e52e path joins 0x0824e5f8; at 0x0824e61e
    cbz r5 not taken; cmp r8, #2 at 0x0824e620 fails
    low-or-same -> 0x0824e626).
    Case B -> 0x0824e65c, 0x0824e670: 0x824daec
    returns 0 (r5 == 0); byte +0x34 = 1 (beq at
    0x0824e44c -> 0x0824e54c; byte +0x35 = 0 != 1 ->
    back to 0x0824e44e; sum 1+0 != 2 -> 0x0824e482,
    r8 = 1, sb = 0); r7 = 1 at 0x0824e528 -> 0x0824e5f8;
    cbz r5 -> 0x0824e63c; orrs r8|sb != 0 -> 0x0824e648;
    byte +0x36 = 1 -> beq 0x0824e65c; byte +0x42 = 1
    -> beq 0x0824e670.
    Block 0x0824e5f6 is NOT targeted: it is the beq
    target at 0x0824e51c (r7 == 0), but the ite at
    0x0824e510..514 assigns r7 = 2 (r5 != 0) or 1
    (r5 == 0) unconditionally and nothing between
    0x0824e514 and 0x0824e51c writes r7 (the
    0x82652f0 call is abstracted in the harness and
    preserves callee-saved r7 under AAPCS in the
    firmware) — proven unreachable, see RESULTS-EI.
    """
    import copy
    base = _synth_cases("0x0824e3c8")[1]
    blob_addr = fp.SP0 - 0x70
    out = []
    a = copy.deepcopy(base)
    pk = dict(a.get("pokes") or {})
    blob = bytearray(pk[blob_addr])
    blob[0x34] = 3
    blob[0x35] = 0
    pk[blob_addr] = bytes(blob)
    a["pokes"] = pk
    out.append(a)
    b = copy.deepcopy(base)
    cm = dict(b.get("call_model") or {})
    cm[0x824DAEC] = [0]
    b["call_model"] = cm
    pk = dict(b.get("pokes") or {})
    blob = bytearray(pk[blob_addr])
    blob[0x34] = 1
    blob[0x35] = 0
    blob[0x36] = 1
    blob[0x42] = 1
    pk[blob_addr] = bytes(blob)
    b["pokes"] = pk
    out.append(b)
    return out


HAND["0x0824e3c8"] = _cases_0824e3c8


# ------------------------------------------------- item 3

def _cases_081d8aa8():
    """Hand steering for 0x081d8aa8's downstream blocks
    (RESULTS-EI item 3). Entry gates to the 0x081d8aec
    region: entry r1 <= 3 (bls at 0x081d8aba), entry
    r2 in {1,2} (subs/cmp/bls at 0x081d8ad4..d8), entry
    r3 bit 7 clear (lsls/bpl at 0x081d8ae2..e4). Past
    the memset call (0x82665c0, abstracted): sb = entry
    r0 gates 0x081d8c54 (r0 == 0, beq at 0x081d8b1c);
    the flash byte at [r8 + entry r1 * 6] gates
    0x081d8c1c (nonzero, bne at 0x081d8b22). Variants
    sweep the downstream forks."""
    S = ae2.VMA_SCRATCH
    OBJ = S + 0x2000
    out = []
    seed = 72001
    for a0 in (0, OBJ):
        for a1 in (1, 2):
            for a3 in (0, 1, 0x40):
                out.append(vdw._case(
                    vdw._regs(a0, a1, a1, a3), seed=seed))
                seed += 1
    # Targeted cases for the residual blocks. The
    # record table is a RAM structure at 0x1420a14e
    # (literal at 0x081d8d30), stride 6: byte0 gates
    # 0x081d8c1c / 0x081d8d00, byte4 is compared with
    # r7 = entry r2, byte5 with r5 = entry r3, the
    # halfword at +2 drives 0x081d8c70 / ccc / cda /
    # cec through its minus-one value. All formed by
    # pokes (record index 1). The 0x081d8ca6..cbc
    # halfwords live in the register block at
    # 0xa2020308 (r4 <= 1 selection).
    R = 0x1420A14E + 6
    G = 0xA2020308

    def rec(b0, hw, b4, b5):
        return {R: bytes([b0]), R + 2: struct.pack("<H", hw),
                R + 4: bytes([b4]), R + 5: bytes([b5])}

    # D1 -> 0x081d8c24, 0x081d8c28 (nonzero-entry path):
    # byte4 == r7, byte5 == r5.
    out.append(vdw._case(vdw._regs(OBJ, 1, 1, 0x11),
                         seed=seed, pokes=rec(1, 1, 1, 0x11)))
    seed += 1
    # D2 -> 0x081d8d00: r0 == 0 path, table byte0 == 0.
    out.append(vdw._case(vdw._regs(0, 1, 1, 0x11),
                         seed=seed, pokes=rec(0, 1, 1, 0x11)))
    seed += 1
    # D3 -> 0x081d8c60, 0x081d8c64, 0x081d8c70,
    # 0x081d8cc0: byte4/byte5 match, halfword == 1
    # (minus-one == 0 -> c70). At 0x081d8ca6 r8 is
    # the table base itself (watch-verified) and the
    # four halfwords read are the +2 slots of
    # records 0..3; the driver's own slot (record 1,
    # base+8) is zeroed by the strh at 0x081d8c92
    # before the reads, so only the other three
    # slots are poked to zero (cbnz at 0x081d8cbe
    # not taken -> cc0).
    pk = rec(1, 1, 2, 0x22)
    for off in (2, 0xE, 0x14):
        pk[0x1420A14E + off] = b"\x00\x00"
    out.append(vdw._case(vdw._regs(0, 1, 2, 0x22),
                         seed=seed, pokes=pk))
    seed += 1
    # D4 -> 0x081d8ccc, 0x081d8cec: halfword 3
    # (minus-one 2 != 0 -> ccc; r7 = 2 >= 0 -> cec).
    out.append(vdw._case(vdw._regs(0, 1, 2, 0x22),
                         seed=seed, pokes=rec(1, 3, 2, 0x22)))
    seed += 1
    # D5 -> 0x081d8cda: halfword 0 (minus-one -1 ->
    # ccc, then blt -> cda).
    out.append(vdw._case(vdw._regs(0, 1, 2, 0x22),
                         seed=seed, pokes=rec(1, 0, 2, 0x22)))
    seed += 1
    # D6 -> 0x081d8d0e: as D3, but one register-block
    # halfword nonzero (cbnz taken -> d0e).
    pk = rec(1, 1, 2, 0x22)
    pk[G + 2] = b"\x01\x00"
    for off in (8, 0xE, 0x14):
        pk[G + off] = b"\x00\x00"
    out.append(vdw._case(vdw._regs(0, 1, 2, 0x22),
                         seed=seed, pokes=pk))
    seed += 1
    # D7 -> 0x081d8bfa: nonzero-entry path with the
    # record's byte0 == 0 (fall through at
    # 0x081d8b22 to the 0x82263f0 call) and entry
    # r2 = 2 != 1 (bne at 0x081d8b68 -> bfa).
    out.append(vdw._case(vdw._regs(OBJ, 1, 2, 0),
                         seed=seed, pokes=rec(0, 1, 9, 9)))
    seed += 1
    return out


HAND["0x081d8aa8"] = _cases_081d8aa8


def _cases_08278ce0():
    """Hand steering for the two residual blocks
    (0x08278f3e, 0x08278f82), from the gate analysis in
    the record's EG ledger reason. Entry r0 != 0x40
    takes the 0x08278dfe route; 0x82752bc modelled to
    return a fresh object, so the field-copy chain at
    0x08278e34 runs into the 0x08278eac loop. The loop
    count cell and the 0x08278f2a comparison cell are
    the same word ([0x08278fb0] = 0x1424144c): poking
    it to 1 gives exactly one loop iteration; with
    0x8283808 modelled to return 0 the iteration takes
    0x08278f82 (r7 becomes 1), the loop then exits with
    r7 == [0x1424144c] == 1, satisfying the
    0x08278f2e comparison; fp (the byte at entry r2)
    is formed 0x10 <= 0x15 so the 0x08278eec branch
    reaches 0x08278f2a, and the second 0x82752bc call
    is modelled to return 0, falling through to
    0x08278f3e."""
    import struct
    S = ae2.VMA_SCRATCH
    OBJ1, OBJ2, OBJ3, TB = S + 0x100, S + 0x400, S + 0x800, S + 0xC00
    P = 0x1424144C
    c = vdw._case(vdw._regs(0x41, OBJ1, OBJ2, 0), seed=73001,
                  pokes={P: struct.pack("<I", 1),
                         P + 0x10: struct.pack("<I", TB),
                         OBJ2: b"\x10"},
                  call_model={0x82752BC: [OBJ3, 0],
                              0x8283808: [0],
                              0x8282D38: [0]})
    return [c]


HAND["0x08278ce0"] = _cases_08278ce0

# Every EG-stay record in this tranche's slice gets a
# synthesis-first builder (synth-ei preferred, synth-eg
# fallback); hand cases ride on top where present.
SLICE = ["0x0824e3c8", "0x082e87dc", "0x081d8aa8",
         "0x082d9840", "0x082b3600", "0x081e87d8",
         "0x08246728", "0x081f0f90", "0x0821a874",
         "0x0829c930", "0x082a386c", "0x08210bcc",
         "0x081ec670", "0x083540dc", "0x081fab14",
         "0x0823e0a8", "0x082aa388", "0x082c61cc",
         "0x0835c668", "0x08290670", "0x082f4b30",
         "0x082ca640", "0x08278ce0", "0x083453c0",
         "0x08306904", "0x0829efb8", "0x0827590c"]
for _a in SLICE:
    vdz.BUILDERS[_a] = _builder(_a)

if __name__ == "__main__":
    if sys.argv[1] == "run":
        sc = None
        if "--std-cap" in sys.argv:
            sc = int(sys.argv[sys.argv.index("--std-cap") + 1])
        if "--mine" in sys.argv:
            vdz.MINE.add(sys.argv[2])
        out = vdz.run_unit(
            sys.argv[2], bespoke="--no-bespoke" not in sys.argv,
            std_cap=sc)
        if sys.argv[2] in FRAME_POKE_RECORDS:
            data = json.loads(OUT.read_text())
            data[sys.argv[2]]["frame_poke_model"] = True
            OUT.write_text(json.dumps(data, indent=1) + "\n")
