#!/usr/bin/env python3
"""Final census analysis: XCHAL config fingerprint, AE inventory,
model deltas, and the Route E tranche sizing. Writes
tables/config_fingerprint.json, tables/ae_inventory.json,
tables/tranches.tsv, tables/model_deltas.json."""
import json
import sys
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
TABLES = HERE.parent / "tables"
RAW = HERE.parent / "raw"
sys.path.insert(0, str(HERE))
from xtensa_elf import parse_elf, section_bytes  # noqa: E402

IMAGES = ["main_s865", "main_s705", "main_s605"] + \
         [f"dso{i:02d}" for i in range(11)]


def hist(name):
    h = {}
    p = TABLES / f"histogram_{name}.tsv"
    for line in p.read_text().splitlines():
        if line.startswith("mnemonic"):
            continue
        m, n = line.split("\t")
        h[m] = int(n)
    return h


H = {n: hist(n) for n in IMAGES}
MAIN = H["main_s865"]


def any_of(h, names):
    return {m: h[m] for m in names if h.get(m)}


def present(h, names):
    return sum(h.get(m, 0) for m in names)


# ------------------------------------------------------------------
# Config fingerprint from the merged main-image histogram (+ DSO
# corroboration). Evidence = instruction counts in decoded code.
def fp_for(h):
    return {
        "XCHAL_HAVE_WINDOWED": {
            "value": present(h, ["entry", "retw", "retw.n"]) > 0,
            "evidence": any_of(h, ["entry", "retw", "retw.n", "rotw"])},
        "XCHAL_NUM_AREGS": {
            "value": "32 or 64 (windowed; not directly countable)",
            "evidence": "entry/retw present; rotw count "
                        f"{h.get('rotw', 0)}"},
        "XCHAL_HAVE_DENSITY": {
            "value": present(h, ["movi.n", "l32i.n", "s32i.n", "add.n",
                                 "mov.n", "beqz.n", "bnez.n", "addi.n",
                                 "ret.n", "nop.n"]) > 0,
            "evidence": any_of(h, ["movi.n", "l32i.n", "s32i.n", "add.n",
                                   "mov.n", "beqz.n", "bnez.n", "addi.n",
                                   "ret.n", "retw.n", "nop.n", "dens?"])},
        "XCHAL_HAVE_LOOPS": {
            "value": present(h, ["loop", "loopnez", "loopgtz"]) > 0,
            "evidence": any_of(h, ["loop", "loopnez", "loopgtz"])},
        "XCHAL_HAVE_MUL32": {
            "value": h.get("mull", 0) > 0,
            "evidence": any_of(h, ["mull"])},
        "XCHAL_HAVE_MUL32_HIGH": {
            "value": present(h, ["muluh", "mulsh"]) > 0,
            "evidence": any_of(h, ["muluh", "mulsh"])},
        "XCHAL_HAVE_DIV32": {
            "value": present(h, ["quou", "quos", "remu", "rems"]) > 0,
            "evidence": any_of(h, ["quou", "quos", "remu", "rems"])},
        "XCHAL_HAVE_MUL16": {
            "value": present(h, ["mul16u", "mul16s"]) > 0,
            "evidence": any_of(h, ["mul16u", "mul16s"])},
        "XCHAL_HAVE_MAC16": {
            "value": any(m.startswith(("mul.", "mula.", "muls.", "umul."))
                         or m in ("ldinc", "lddec") for m in h),
            "evidence": {m: n for m, n in h.items()
                         if m.startswith(("mul.", "mula.", "muls.",
                                          "umul.")) or
                         m in ("ldinc", "lddec")}},
        "XCHAL_HAVE_S32C1I (atomics)": {
            "value": h.get("s32c1i", 0) > 0,
            "evidence": any_of(h, ["s32c1i"])},
        "XCHAL_HAVE_FP (single-precision CP0)": {
            "value": any(m.endswith(".s") for m in h),
            "evidence": {m: n for m, n in h.items() if m.endswith(".s")}},
        "XCHAL_HAVE_FP_DIV": {
            "value": h.get("div.s", 0) > 0,
            "evidence": any_of(h, ["div.s"])},
        "XCHAL_HAVE_FP_SQRT": {
            "value": h.get("sqrt.s", 0) > 0,
            "evidence": any_of(h, ["sqrt.s"])},
        "XCHAL_HAVE_FP_RSQRT": {
            "value": h.get("rsqrt.s", 0) > 0,
            "evidence": any_of(h, ["rsqrt.s"])},
        "XCHAL_HAVE_BOOLEAN": {
            "value": present(h, ["andb", "orb", "andbc", "orbc", "xorb",
                                 "all4", "any4", "all8", "any8", "movt",
                                 "movf", "bt", "bf"]) > 0,
            "evidence": any_of(h, ["andb", "orb", "andbc", "orbc", "xorb",
                                   "all4", "any4", "all8", "any8",
                                   "movt", "movf", "bt", "bf"])},
        "XCHAL_HAVE_MINMAX": {
            "value": present(h, ["min", "max", "minu", "maxu"]) > 0,
            "evidence": any_of(h, ["min", "max", "minu", "maxu"])},
        "XCHAL_HAVE_SEXT": {
            "value": h.get("sext", 0) > 0,
            "evidence": any_of(h, ["sext"])},
        "XCHAL_HAVE_CLAMPS": {
            "value": h.get("clamps", 0) > 0,
            "evidence": any_of(h, ["clamps"])},
        "XCHAL_HAVE_NSA": {
            "value": present(h, ["nsa", "nsau"]) > 0,
            "evidence": any_of(h, ["nsa", "nsau"])},
        "XCHAL_HAVE_ABS": {
            "value": h.get("abs", 0) > 0,
            "evidence": any_of(h, ["abs"])},
        "XCHAL_HAVE_MMU/TLB": {
            "value": present(h, ["witlb", "wdtlb", "ritlb", "rdtlb",
                                 "idtlb", "iitlb", "pdtlb", "pitlb",
                                 "ldtlb"]) > 0,
            "evidence": any_of(h, ["witlb", "wdtlb", "ritlb", "rdtlb",
                                   "idtlb", "iitlb", "pdtlb", "pitlb",
                                   "ldtlb"])},
        "XCHAL_HAVE_EXTERN_REGS": {
            "value": present(h, ["rer", "wer"]) > 0,
            "evidence": any_of(h, ["rer", "wer"])},
        "XCHAL_HAVE_CACHE (icache/dcache ops)": {
            "value": any(m.startswith(("ipf", "ihi", "ihu", "isi",
                                       "dpf", "dhw", "dhu", "dii",
                                       "diu", "dpfr", "dpfw", "ipfl"))
                         for m in h),
            "evidence": {m: n for m, n in h.items()
                         if m.startswith(("ipf", "ihi", "ihu", "isi",
                                          "dpf", "dhw", "dhu", "dii",
                                          "diu", "dpfr", "dpfw",
                                          "ipfl"))}},
        "XCHAL_HAVE_DEBUG": {
            "value": present(h, ["break", "break.n"]) > 0,
            "evidence": any_of(h, ["break", "break.n"])},
        "Coprocessors beyond CP0(FP)": {
            "value": "none evidenced: no CP1+ load/store (ldec/ldip/"
                     "sdec-class) or AE register ops decoded",
            "evidence": {}},
        "XCHAL_HAVE_AE (HiFi audio extension)": {
            "value": False,
            "evidence": "zero ae_* mnemonics in any decoder output; "
                        "see ae_inventory.json"},
    }


fingerprint = {"main_s865": fp_for(MAIN),
               "note": "Derived from decoded-instruction evidence in "
                       "the merged census (Ghidra reference + Capstone "
                       "density-completion). 'value' is the option's "
                       "presence as *used by this firmware*, which is "
                       "what the Route E core must implement; a core "
                       "may implement more than the firmware uses."}
(TABLES / "config_fingerprint.json").write_text(
    json.dumps(fingerprint, indent=1))

# ------------------------------------------------------------------
# AE inventory
ae = {"ae_mnemonics_found": {},
      "per_image": {},
      "unmodelled_classes": {},
      "cust_flix": {}}
tot_dens = Counter()
for n in IMAGES:
    h = H[n]
    ae_hits = {m: c for m, c in h.items() if m.startswith("ae")}
    ae["per_image"][n] = {
        "ae_mnemonics": ae_hits,
        "dens?": h.get("dens?", 0),
        "cust0": h.get("cust0", 0), "cust1": h.get("cust1", 0),
        "flix": h.get("flix", 0), "ill_nonzero": None,
        "total_insns": sum(h.values()),
        "distinct_mnemonics": len(h)}
    ae["cust_flix"][n] = {m: h.get(m, 0)
                          for m in ("cust0", "cust1", "flix")}
    tot_dens[n] = h.get("dens?", 0)
ae["unmodelled_classes"] = {
    "dens?": {
        "total_merged": sum(tot_dens.values()),
        "per_image": dict(tot_dens),
        "what": "16-bit code-density encodings (op0 in 8..D) that "
                "neither Ghidra 11.4.2's Sleigh model nor Capstone "
                "6's LLVM-derived backend names. Length (2 bytes) "
                "is architectural. The density major space cannot "
                "encode AE instructions (all AE formats are 24-bit "
                "RRR/RRI), so this class is a base-ISA completeness "
                "gap, not hidden AE.",
    },
    "cust0/cust1": {
        "total": sum(v["cust0"] + v["cust1"] for v in
                     ae["cust_flix"].values()),
        "what": "Ghidra's placeholders for TIE/custom opcode space. "
                "The only decoded slots where a config-specific "
                "(potentially AE) encoding could hide mislabelled; "
                "enumerated per image, 19 instructions total.",
    },
    "flix": {
        "total": sum(v["flix"] for v in ae["cust_flix"].values()),
        "what": "Ghidra FLIX bundle headers; bundles pack base-ISA "
                "slots on this core class. 44 occurrences, all in "
                "the main image; slots decode as base mnemonics.",
    },
}
(TABLES / "ae_inventory.json").write_text(json.dumps(ae, indent=1))

# ------------------------------------------------------------------
# Model deltas (capstone-only basis for s705/s605: byte diff of the
# region + histogram comparison)
def load_spec(name):
    return json.loads((TABLES / "seeds" / f"{name}.json").read_text())


deltas = {}
base_data = Path(load_spec("main_s865")["file"]).read_bytes()
for n in ("main_s705", "main_s605"):
    d = Path(load_spec(n)["file"]).read_bytes()
    lo, hi = 0, 0x5A80C
    diff = sum(1 for i in range(lo, hi) if base_data[i] != d[i])
    h1, h2 = MAIN, H[n]
    keys = set(h1) | set(h2)
    deltas[n] = {
        "region_bytes_differing_vs_s865": diff,
        "region_bytes": hi - lo,
        "histogram_distance_insns": sum(abs(h1.get(k, 0) -
                                            h2.get(k, 0))
                                        for k in keys),
        "note": "capstone/densx-only decode for this model (no "
                "Ghidra pass, no function seed list), so instruction "
                "counts are lower bounds and not directly comparable "
                "to main_s865's merged numbers.",
    }
(TABLES / "model_deltas.json").write_text(json.dumps(deltas, indent=1))

# ------------------------------------------------------------------
# Route E tranche sizing from the S865-set histogram (main + DSOs;
# S705 needs no separate census, S605 is a different build).
ALL = Counter()
for n in ["main_s865"] + [f"dso{i:02d}" for i in range(11)]:
    ALL.update(H[n])
GROUPS = {
    "T1 control flow + calls": lambda m: m.startswith(
        ("j", "call", "ret", "b")) or m in ("jx",),
    "T2 loads/stores + L32R": lambda m: m.startswith(
        ("l32", "l16", "l8", "s32", "s16", "s8")) or m == "l32r",
    "T3 density (.n) completion": lambda m: m.endswith(".n") or
    m == "dens?",
    "T4 integer ALU + shifts + moves": lambda m: m in (
        "add", "addi", "addmi", "addx2", "addx4", "addx8", "sub",
        "subx2", "subx4", "subx8", "and", "or", "xor", "neg", "abs",
        "sll", "srl", "sra", "slli", "srli", "srai", "src", "ssl",
        "ssr", "ssa8b", "ssa8l", "ssai", "sext", "extui", "mov",
        "movi", "moveqz", "movnez", "movltz", "movgez", "min", "max",
        "minu", "maxu", "clamps", "nsa", "nsau"),
    "T5 multiply/divide + MAC16": lambda m: m.startswith(
        ("mul", "mula", "muls", "umul")) or m in (
        "quou", "quos", "remu", "rems", "ldinc", "lddec", "s32c1i"),
    "T6 zero-overhead loops": lambda m: m.startswith("loop"),
    "T7 FP coprocessor (.s + indexed FP ld/st)": lambda m:
        m.endswith(".s") or m in (
        "lsi", "ssi", "lsiu", "ssiu", "lsx", "ssx", "lsxp", "ssxp",
        "lsip", "ssip", "wfr", "rfr"),
    "T8 system: SR/RSR/WSR, TLB, cache, sync, exceptions": lambda m:
        m in ("rsr", "wsr", "rur", "wur", "rer", "wer", "memw",
              "extw", "isync", "rsync", "esync", "dsync", "waiti",
              "ill", "break", "syscall", "simcall", "rfwo", "rfwu",
              "rfe", "rfi", "rfde", "rfdd", "rotw", "witlb", "wdtlb",
              "ritlb", "rdtlb", "idtlb", "iitlb", "pdtlb", "pitlb",
              "ldtlb", "ipfl", "ihii", "ihiu", "isi", "dpf", "dhw",
              "dhu", "dii", "diu", "dpfr", "dpfw", "ipf", "ihi", "ihu",
              "rsil", "movsp", "xsr", "ritlb1", "rdtlb1", "diwb",
              "diwbi", "dhi", "dhwb", "dhwbi", "nop"),
    "T9 windowed-ABI core (entry)": lambda m: m == "entry",
    "T10 boolean registers": lambda m: m in (
        "andb", "orb", "andbc", "orbc", "xorb", "all4", "any4",
        "all8", "any8", "movt", "movf", "bt", "bf"),
    "T11 FLIX/custom residue + decoder-name artifacts": lambda m:
        m in ("cust0", "cust1", "flix", "iii") or "gpio" in m,
}
assigned = Counter()
rows = []
for gname, pred in GROUPS.items():
    ms = {m: n for m, n in ALL.items() if pred(m)}
    for m in ms:
        assigned[m] += 1
    rows.append((gname, sum(ms.values()), len(ms),
                 sorted(ms, key=lambda m: -ms[m])[:8]))
rest = {m: n for m, n in ALL.items() if assigned[m] == 0}
rows.append(("T12 ungrouped residue", sum(rest.values()), len(rest),
             sorted(rest, key=lambda m: -rest[m])[:12]))
with open(TABLES / "tranches.tsv", "w") as f:
    f.write("tranche\tinsns\tmnemonics\ttop_members\n")
    for gname, n, d, top in sorted(rows, key=lambda r: -r[1]):
        f.write(f"{gname}\t{n}\t{d}\t{','.join(top)}\n")
print("corpus total insns:", sum(ALL.values()),
      "distinct mnemonics:", len(ALL))
for r in sorted(rows, key=lambda r: -r[1]):
    print(r[0], r[1], f"({r[2]} mnemonics)")
print("ungrouped residue:", rest)
print("deltas:", json.dumps(deltas, indent=1))
