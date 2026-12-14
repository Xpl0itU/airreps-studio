#!/usr/bin/env python3
"""Decoder differential for the CM4 core (emulator/cm4.ts) against a
reference decode (Capstone, ARM Thumb + M-class) — Task CL, audit
item 8 (I-2/V-2). This is the CM4 analogue of
dsp-emu/tools/xtensa_decode_check.ts: where the Xtensa core exposes
decodeAt() mnemonics, the CM4 core records the mnemonic its dispatch
leaf executed (Cm4Core.lastDecode), and this tool compares that name,
the instruction length, and the accept/undefined classification
against Capstone over every visited instruction stream the project
has:

  * the three app censuses' visited streams (S865/S705/S605),
    re-derived with the census tools' own run_census() and checked
    against the shipped census JSON (function count and visited
    count must reproduce exactly, or the tool fails loud);
  * the boot-region census stream: CFG traversal (the census
    engine's semantics) seeded from the 149 census entries over the
    reconstruction the census ran on (byte-identical to the
    source-built bootregion.bin);
  * the RAM-resident visited stream: every instruction the S865
    mapped boot actually executes in the sysram and RAM2 windows,
    extracted from a boot trace (cm4_classify.ts --ram-trace);
  * the exhaustive 16-bit encoding space (every halfword that is
    not a 32-bit prefix), which enumerates the core's
    accept/undefined boundary exactly for that space.

Core-side classification is by sandbox execution of each unique
encoding (cm4_classify.ts): "undefined" means the core threw
UndefinedInstruction; anything else means it dispatched the encoding
(a bus fault or halt on sentinel operand state is still a decode).

Disagreements are reported in classes and must all be accounted for
in the tables below — a labelling difference (same instruction, two
names), an expected-undefined family (reference decodes, core fails
loud, with the credibility verdict recorded), or a defect. An
unaccounted class makes the tool exit non-zero. The tables are the
record; extending them requires the evidence the entry names.

Run (from the repo root, Capstone importable):
  python3 emulator/tools/cm4_decode_check.py [--stream NAME ...]
Streams: s865 s705 s605 boot ram enc16 (default: all).
"""
import argparse
import json
import struct
import subprocess
import sys
import tempfile
from collections import Counter, defaultdict
from pathlib import Path

from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
from capstone.arm import ARM_OP_IMM, ARM_OP_MEM, ARM_OP_REG
from capstone.arm_const import ARM_REG_PC

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "decomp" / "tools"))

# ---------------------------------------------------------------------------
# Accounted disagreement classes. Keys are (core_name, capstone_name)
# after normalisation; the value is the verdict. A mismatch class not
# listed here fails the run.
LABELLING = {
    # Capstone names the alias; the core names the encoding's
    # architectural operation. Same semantics either way.
    ("orr", "mov"): "MOV (register) is ORR with Rn=1111",
    ("orrs", "movs"): "MOVS (register) is ORRS with Rn=1111",
    ("add", "adr"): "ADR.W is ADD with Rn=1111 (imm12/modified-imm)",
    ("sub", "adr"): "ADR.W is SUB with Rn=1111",
    ("lsls", "movs"): "MOVS (register) is LSLS with imm5=0",
    ("stm", "push"): "PUSH.W is STMDB sp!",
    ("stmdb", "push"): "PUSH.W is STMDB sp!",
    ("ldm", "pop"): "POP.W is LDMIA sp!",
    ("vpush", "vstmdb"): "VPUSH is VSTMDB sp!",
    ("vpop", "vldmia"): "VPOP is VLDMIA sp!",
    ("bx", "bxns"): "BXNS low bits are SBZ on ARMv7E-M; core executes BX",
    ("blx", "blxns"): "BLXNS low bits are SBZ on ARMv7E-M; core executes BLX",
    # DP-register ORR with Rn=1111 is the MOV-shift alias family;
    # the core executes ORR 0|shifted(Rm), which is the same result.
    ("orr", "lsl"): "LSL (register) is ORR Rn=1111 with LSL shift",
    ("orr", "lsr"): "LSR (register) is ORR Rn=1111 with LSR shift",
    ("orr", "asr"): "ASR (register) is ORR Rn=1111 with ASR shift",
    ("orr", "ror"): "ROR (register) is ORR Rn=1111 with ROR shift",
    ("orr", "rrx"): "RRX is ORR Rn=1111 with RRX shift",
    ("orrs", "lsls"): "LSLS (register) is ORRS Rn=1111 with LSL shift",
    ("orrs", "lsrs"): "LSRS (register) is ORRS Rn=1111 with LSR shift",
    ("orrs", "asrs"): "ASRS (register) is ORRS Rn=1111 with ASR shift",
    ("orrs", "rors"): "RORS (register) is ORRS Rn=1111 with ROR shift",
    ("orrs", "rrxs"): "RRXS is ORRS Rn=1111 with RRX shift",
}

# Capstone rejects the encoding, the core executes it. Keyed by the
# core's name; verdict records why the over-acceptance is kept.
EXPECTED_OVERACCEPT = {
    "blx": "BLX with SBZ low bits [2:0] != 000/100: Capstone rejects, "
           "core ignores the SBZ field (as it does for BX, whose "
           "nonzero-low-bit sites Capstone itself decodes as BX in "
           "the census streams). No stream site executes one.",
}

# Reference decodes, core fails loud (UndefinedInstruction). Keyed by
# Capstone mnemonic; verdict records the credibility assessment over
# the streams. A family not listed here fails the run.
_COPROC = ("cdp", "cdp2", "mcr", "mcr2", "mrc", "mrc2", "mcrr", "mcrr2",
           "stc", "stc2", "stcl", "stc2l", "ldc", "ldc2", "ldcl", "ldc2l")
_NEON = ("vadd.f32", "vcge.u16", "vcge.u8", "vcgt.f16", "vcgt.s8",
         "vcvt.u32.f32", "vext.32", "vhsub.u8", "vmlal.s32", "vqadd.u32",
         "vqdmulh.s32", "vrhadd.s8", "vrhadd.u16", "vshl.u16", "vshr.u32",
         "vshr.u64", "vtbl.8", "vst1.8", "vst2.8", "vhadd.u8", "vhadd.u16",
         "vaddl.u32", "vceq.i8", "vceq.i16", "vceq.i32", "vpmin.u16",
         "vqshrun.s32", "vqshrun.s64", "vmlal.u16", "vpmax.f16",
         "vsub.i16")
EXPECTED_UNDEFINED = {
    **{m: "generic coprocessor space: every stream site is a data "
          "misdecode (literal-pool words, typically hw1=0x0830, an "
          "address high half, inside heuristic/probable extents); "
          "zero credible sites in any stream at Task CL"
       for m in _COPROC},
    **{m: "NEON space (the core has no NEON unit; Cortex-M4 has "
          "none): every stream site is a singleton data misdecode "
          "with incoherent operands (d31/q10 destinations, repeated "
          "table words); zero credible sites at Task CL"
       for m in _NEON},
    "smlald": "FB-page dual multiply, unimplemented: one site per "
              "app census, the same data-table word in each "
              "(smlald fp, r5, pc, r0 amid incoherent neighbours; "
              "the audit's §3.2 site). Zero credible sites.",
}

# Both sides reject: Capstone mnemonic for a permanently-undefined
# encoding and the core throws. Counted as agreement, listed here so
# the class is explicit.
BOTH_UNDEFINED = {"udf", "trap"}  # trap = UDF #0xFE alias

COND_SUFFIXES = ("eq", "ne", "cs", "cc", "mi", "pl", "vs", "vc",
                 "hi", "ls", "ge", "lt", "gt", "le", "hs", "lo")


def normalise(mnemonic: str) -> str:
    """Capstone mnemonic -> the core's canonical name space."""
    m = mnemonic
    if m.endswith(".w"):
        m = m[:-2]
    if m.startswith("b") and m[1:] in COND_SUFFIXES:
        return "b"
    if m.startswith("it") and set(m[2:]) <= {"t", "e"}:
        return "it"
    return m


# ---------------------------------------------------------------------------
# Core-side classification (cm4_classify.ts via esbuild)

class Classifier:
    def __init__(self):
        self.cache = {}
        tmp = Path(tempfile.mkdtemp(prefix="cm4-decode-check-"))
        self.bundle = tmp / "cm4_classify.mjs"
        subprocess.run(
            [str(ROOT / "node_modules" / ".bin" / "esbuild"),
             str(ROOT / "emulator" / "tools" / "cm4_classify.ts"),
             "--bundle", "--platform=node", "--format=esm",
             f"--outfile={self.bundle}", "--log-level=error"],
            check=True, cwd=ROOT)

    def classify(self, encodings):
        """encodings: iterable of (hw0, hw1). Returns {(hw0,hw1): (class, name)}."""
        todo = sorted({e for e in encodings if e not in self.cache})
        if todo:
            inp = "\n".join(f"{h0:x} {h1:x}" for h0, h1 in todo) + "\n"
            out = subprocess.run(["node", str(self.bundle)], input=inp,
                                 capture_output=True, text=True, cwd=ROOT)
            if out.returncode != 0:
                raise RuntimeError(f"classifier failed: {out.stderr}")
            lines = out.stdout.strip().split("\n")
            assert len(lines) == len(todo), (len(lines), len(todo))
            for enc, line in zip(todo, lines):
                cls, _, name = line.partition(" ")
                self.cache[enc] = (cls, name)
        return {e: self.cache[e] for e in encodings}

    def ram_trace(self):
        out = subprocess.run(["node", str(self.bundle), "--ram-trace"],
                             capture_output=True, text=True, cwd=ROOT)
        if out.returncode != 0:
            raise RuntimeError(f"ram trace failed: {out.stderr}")
        rows = [json.loads(line) for line in out.stdout.strip().split("\n")]
        meta = json.loads(out.stderr.strip().split("\n")[-1])
        return rows, meta


# ---------------------------------------------------------------------------
# Streams. Each returns (rows, note) where a row is
# (addr, size, capstone_mnemonic, op_str, hw0, hw1).

def census_stream(name):
    import census as census_mod
    import census_s605
    import census_s705
    if name == "s865":
        raw = census_s705.RAW_865.read_bytes()
        app = raw[0xA8000:0xA8000 + 0x19D000]
        cz, funcs, _ = census_s705.run_census(
            app, 0x19D000, census_mod.KNOWN, census_mod.WINDOWS, census_s705.VT_865)
    elif name == "s705":
        raw = census_s705.RAW_705.read_bytes()
        app = raw[0xA8000:0xA8000 + 0x195000]
        vt = census_s705.find_vector_table(app)
        assert len(vt) == 1, vt
        cz, funcs, _ = census_s705.run_census(
            app, 0x195000, census_s705.KNOWN_705, census_s705.WINDOWS_705, vt[0])
    else:
        raw = census_s605.RAW_605.read_bytes()
        app = raw[0xBE000:0xBE000 + 0x199000]
        vt = census_s605.find_vector_table(app)
        assert len(vt) == 1, vt
        cz, funcs, _ = census_s605.run_census(
            app, 0x199000, census_s605.KNOWN_605, census_s605.WINDOWS_605, vt[0])
    shipped = json.loads((ROOT / "decomp" / f"census-{name}.json").read_text())
    if len(funcs) != len(shipped["functions"]) or \
            len(cz.insns) != shipped["summary"]["instructions_visited"]:
        raise RuntimeError(
            f"{name}: census re-run diverges from shipped census "
            f"({len(funcs)} vs {len(shipped['functions'])} functions, "
            f"{len(cz.insns)} vs {shipped['summary']['instructions_visited']} visited)")
    rows = []
    for addr, ins in cz.insns.items():
        hw0, hw1 = struct.unpack_from("<HH", app, addr - 0x081CA000)
        rows.append((addr, ins.size, ins.mnemonic, ins.op_str,
                     hw0, hw1 if ins.size == 4 else 0))
    return rows, f"{len(funcs)} functions, census reproduced exactly"


def traverse(app, base, entries):
    """CFG traversal with the census engine's semantics (census.py
    Census.traverse), seeded from a fixed entry set. Used for the
    boot region, whose census is a span partition with no visited
    set of its own."""
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    end = base + len(app)
    insns, data = {}, set()

    def decode(addr):
        if addr in insns:
            return insns[addr]
        if addr in data or not (base <= addr < end):
            return None
        got = list(md.disasm(app[addr - base:addr - base + 4], addr, count=1))
        if not got:
            return None
        insns[addr] = got[0]
        return got[0]

    entry_set = {e & ~1 for e in entries}
    for root in sorted(entry_set):
        seen, stack = set(), [root]
        while stack:
            addr = stack.pop()
            while True:
                if addr in seen or addr in data:
                    break
                ins = decode(addr)
                if ins is None:
                    break
                seen.add(addr)
                m, ops = ins.mnemonic, ins.operands
                if m.startswith("ldr") and "[pc" in ins.op_str:
                    for op in ops:
                        if op.type == ARM_OP_MEM and op.mem.base == ARM_REG_PC:
                            ea = ((addr + 4) & ~3) + op.mem.disp
                            if base <= ea < end:
                                for a in range(ea, ea + 4, 2):
                                    data.add(a)
                nxt = addr + ins.size
                if m in ("bl", "blx") and ops and ops[0].type == ARM_OP_IMM:
                    addr = nxt
                    continue
                if m == "blx":
                    addr = nxt
                    continue
                if m in ("b", "b.w") and ops and ops[0].type == ARM_OP_IMM:
                    t = ops[0].imm & ~1
                    if t == root or (base <= t < end and t not in entry_set):
                        stack.append(t)
                    break
                if m.startswith("b") and m not in ("bic", "bfc", "bfi", "bkpt", "blx") \
                        and ops and ops[0].type == ARM_OP_IMM and ins.cc != 0:
                    stack.append(ops[0].imm & ~1)
                    addr = nxt
                    continue
                if m in ("cbz", "cbnz") and ops and ops[-1].type == ARM_OP_IMM:
                    stack.append(ops[-1].imm & ~1)
                    addr = nxt
                    continue
                if m in ("tbb", "tbh"):
                    break
                if m in ("pop", "pop.w") and any(
                        o.type == ARM_OP_REG and o.reg == ARM_REG_PC for o in ops):
                    break
                if m == "bx":
                    break
                if m.startswith("ldr") and ins.op_str.startswith("pc,"):
                    break
                if m == "mov" and ins.op_str.replace(" ", "") == "pc,lr":
                    break
                addr = nxt
    return insns


def boot_stream():
    census = json.loads((ROOT / "decomp" / "census-bootregion.json").read_text())
    region = (ROOT / "decomp" / "build" / "bootregion" / "reconstruction.bin").read_bytes()
    built = (ROOT / "decomp" / "build" / "bootregion" / "bootregion.bin").read_bytes()
    assert region == built, "reconstruction != source-built boot region"
    seg = census["summary"]["segment"]
    base = seg["base"] + seg["raw_offset"]
    app = region[seg["raw_offset"]:seg["raw_offset"] + seg["length"]]
    insns = traverse(app, base, [f["address"] for f in census["functions"]])
    rows = []
    for addr, ins in insns.items():
        hw0, hw1 = struct.unpack_from("<HH", app, addr - base)
        rows.append((addr, ins.size, ins.mnemonic, ins.op_str,
                     hw0, hw1 if ins.size == 4 else 0))
    return rows, f"{len(census['functions'])} census entries seeded"


def ram_stream(classifier):
    trace, meta = classifier.ram_trace()
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    rows = []
    for e in trace:
        code = struct.pack("<HH", e["hw0"], e["hw1"])
        got = list(md.disasm(code, e["pc"], count=1))
        if got:
            rows.append((e["pc"], got[0].size, got[0].mnemonic, got[0].op_str,
                         e["hw0"], e["hw1"] if got[0].size == 4 else 0))
        else:
            rows.append((e["pc"], 0, "<capstone-fail>", "", e["hw0"], e["hw1"]))
    sysram = sum(1 for r in rows if (r[0] & 0x0FFFFFFF) < 0x04030000)
    note = (f"mapped boot, {meta['instructions']} instructions, assert at "
            f"{meta['assertAt']}, {meta['ramSteps']} RAM steps; "
            f"{sysram} sysram + {len(rows) - sysram} RAM2 unique sites")
    return rows, note


def enc16_stream():
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    rows = []
    for hw in range(0x10000):
        if (hw >> 13) == 0x7 and ((hw >> 11) & 0x3) != 0:
            continue  # 32-bit prefix: not a 16-bit encoding
        got = list(md.disasm(struct.pack("<H", hw), 0x1000, count=1))
        if got:
            rows.append((0x1000, got[0].size, got[0].mnemonic, got[0].op_str, hw, 0))
        else:
            rows.append((0x1000, 0, "<capstone-fail>", "", hw, 0))
    return rows, "every non-prefix halfword"


# ---------------------------------------------------------------------------

def check_stream(name, rows, note, classifier):
    encodings = [(r[4], r[5]) for r in rows]
    cls = classifier.classify(encodings)
    total = len(rows)
    agree = labelling = both_undef = 0
    mismatch = Counter()
    undefined = Counter()
    capstone_fail_core_ok = Counter()
    size_bad = 0
    examples = {}
    for addr, size, mnemonic, op_str, hw0, hw1 in rows:
        core_cls, core_name = cls[(hw0, hw1)]
        core_len = 4 if (hw0 >> 13) == 0x7 and ((hw0 >> 11) & 0x3) != 0 else 2
        if size and size != core_len:
            size_bad += 1
        ref = normalise(mnemonic)
        if core_cls == "undefined":
            if mnemonic == "<capstone-fail>" or ref in BOTH_UNDEFINED:
                both_undef += 1
            else:
                undefined[ref] += 1
                examples.setdefault(("undef", ref), (addr, mnemonic, op_str, hw0, hw1))
            continue
        if mnemonic == "<capstone-fail>":
            capstone_fail_core_ok[core_name] += 1
            examples.setdefault(("capfail", core_name), (addr, mnemonic, op_str, hw0, hw1))
            continue
        if core_name == ref:
            agree += 1
        elif (core_name, ref) in LABELLING:
            labelling += 1
            mismatch[(core_name, ref)] += 1
        else:
            mismatch[(core_name, ref)] += 1
            examples.setdefault(("mismatch", core_name, ref),
                                (addr, mnemonic, op_str, hw0, hw1))
    print(f"\n== {name}: {total} instructions ({note})")
    print(f"   mnemonic agreement: {agree}/{total} ({100 * agree / total:.2f}%)"
          f"  + labelling {labelling}  + both-undefined {both_undef}")
    print(f"   size agreement: {total - size_bad}/{total}")
    unaccounted = []
    for (core_name, ref), n in mismatch.most_common():
        tag = "labelling" if (core_name, ref) in LABELLING else "UNACCOUNTED"
        if tag == "UNACCOUNTED":
            unaccounted.append((core_name, ref))
        ex = examples.get(("mismatch", core_name, ref))
        exs = f"  e.g. {ex[0]:#x} {ex[1]} {ex[2]} [{ex[3]:04x} {ex[4]:04x}]" if ex else ""
        print(f"   mismatch core={core_name} ref={ref}: {n} [{tag}]{exs}")
    for ref, n in undefined.most_common():
        tag = "expected-undefined" if ref in EXPECTED_UNDEFINED else "UNACCOUNTED"
        if tag == "UNACCOUNTED":
            unaccounted.append(("undefined", ref))
        ex = examples[("undef", ref)]
        print(f"   core-undefined ref={ref}: {n} [{tag}]"
              f"  e.g. {ex[0]:#x} {ex[1]} {ex[2]} [{ex[3]:04x} {ex[4]:04x}]")
    for core_name, n in capstone_fail_core_ok.most_common():
        ex = examples[("capfail", core_name)]
        tag = "expected-overaccept" if core_name in EXPECTED_OVERACCEPT else "UNACCOUNTED"
        if tag == "UNACCOUNTED":
            unaccounted.append(("capstone-fail", core_name))
        print(f"   capstone-fail core={core_name}: {n} [{tag}]"
              f"  e.g. [{ex[3]:04x} {ex[4]:04x}]")
    return unaccounted


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--stream", action="append",
                    choices=["s865", "s705", "s605", "boot", "ram", "enc16"])
    args = ap.parse_args()
    streams = args.stream or ["s865", "s705", "s605", "boot", "ram", "enc16"]
    classifier = Classifier()
    unaccounted = []
    for name in streams:
        if name in ("s865", "s705", "s605"):
            rows, note = census_stream(name)
        elif name == "boot":
            rows, note = boot_stream()
        elif name == "ram":
            rows, note = ram_stream(classifier)
        else:
            rows, note = enc16_stream()
        unaccounted += check_stream(name, rows, note, classifier)
    if unaccounted:
        print(f"\nFAIL: {len(unaccounted)} unaccounted disagreement classes: "
              f"{sorted(set(unaccounted))}")
        return 1
    print("\nOK: every disagreement class is accounted for in the tables.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
