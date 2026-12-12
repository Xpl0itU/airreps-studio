#!/usr/bin/env python3
"""Readability cleanup for the asm-exact leaf set (decomp/src/func_*.S).

NOTE (Task Q restructure): the flat func_<addr>.S layout this tool
was written for no longer exists — the leaves now live merged in
per-module files under decomp/src/<module>/ (see
tools/restructure.py, decomp/MODULES.md). This tool is kept for the
record; do not run it against the merged tree. New readability work
follows decomp/STYLE.md at generation time.

For every promoted leaf file this tool:
  * classifies the function's instruction pattern from its own source
    text (loads/stores/returns/loops/arithmetic on AAPCS registers),
  * derives a systematic descriptive name  <stem>__<addrhex>  plus a
    plain-English behaviour summary (see decomp/STYLE.md),
  * rewrites the file header in the STYLE.md format, and
  * adds the descriptive name as an alias symbol at the same address
    (.global + label). An extra label at an existing address emits no
    bytes, so the assembled .text section is unchanged — and the tool
    proves that itself: it assembles the old and new source with the
    pipeline toolchain and byte-compares the extracted sections,
    reverting (not writing) any file whose bytes would change.

Known identities (census "known" evidence / builder records) keep
their canonical names: scatter_copy, scatter_zero, nvdm_cksum_section.

Usage: readability_cleanup.py [--dry-run] [--only <addrhex>]
Nothing here touches hardware; assembly is local.
"""
import argparse
import json
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import pipeline as P  # noqa: E402

SRC = P.SRC
NAMES_JSON = P.DECOMP / "names.json"

KNOWN = {
    0x081CA180: ("scatter_copy",
                 "Word copy loop: copies words from src (r1) to dst (r2) "
                 "until dst reaches end (r3); ITTT-predicated body.",
                 "known"),
    0x081CA190: ("scatter_zero",
                 "Word zero loop: stores zero words at dst (r2) until "
                 "dst reaches end (r3); ITTT-predicated body.",
                 "known"),
}

LOAD = {"ldr": ("u32", 4), "ldrh": ("u16", 2), "ldrb": ("u8", 1),
        "ldrsh": ("s16", 2), "ldrsb": ("s8", 1), "ldrd": ("u64", 8)}
STORE = {"str": "u32", "strh": "u16", "strb": "u8", "strd": "u64"}


def parse_insns(text):
    """Instruction lines of a generated .S file: (mnemonic, ops)."""
    out = []
    for line in text.splitlines():
        m = re.match(r"^    ([a-z][a-z0-9.]*)[ \t]+(.*)$", line)
        if m and not line.strip().startswith("."):
            out.append((m.group(1), m.group(2).strip()))
        elif re.match(r"^    (bx|nop)\b", line):
            out.append((line.strip().split()[0], line.strip()[len(line.strip().split()[0]):].strip()))
    return out


KNOWN_STEMS = {
    "mov", "movs", "mvn", "mvns", "ldr", "ldrh", "ldrb", "ldrsh", "ldrsb",
    "ldrd", "str", "strh", "strb", "strd", "add", "adds", "adc", "adcs",
    "sub", "subs", "sbc", "sbcs", "rsb", "rsbs", "mul", "muls", "and",
    "ands", "orr", "orrs", "eor", "eors", "bic", "bics", "lsl", "lsls",
    "lsr", "lsrs", "asr", "asrs", "ror", "rors", "cmp", "cmn", "tst",
    "teq", "bx", "blx", "push", "pop", "cbz", "cbnz", "ite", "itt",
    "ittt", "itet", "itte", "nop", "ubfx", "sbfx", "bfc", "bfi", "uxth",
    "uxtb", "sxth", "sxtb", "rev", "rev16", "clz", "sdiv", "udiv",
    "mla", "mls", "umull", "smull", "ldm", "stm", "ldmia", "stmia",
    "b", "bl", "svc", "cpsid", "cpsie", "isb", "dsb", "dmb", "mrs", "msr",
}


def split_cc(mn):
    """Split a rendered mnemonic into (stem, cc, wide).

    The bare mnemonic wins when it is a known stem (so the flag-setting
    's' of movs/adds/... is never mistaken for a condition code)."""
    wide = mn.endswith(".w")
    if wide:
        mn = mn[:-2]
    if mn in KNOWN_STEMS:
        return mn, "", wide
    for cc in ("eq", "ne", "hs", "lo", "mi", "pl", "vs", "vc",
               "hi", "ls", "ge", "lt", "gt", "le", "al"):
        if mn.endswith(cc) and mn[:-len(cc)] in KNOWN_STEMS:
            return mn[:-len(cc)], cc, wide
    return mn, "", wide


def classify(addr, insns, size):
    """Return (stem, summary, regs_note). Pattern-derived only."""
    core = [(split_cc(m)[0], split_cc(m)[1], ops) for m, ops in insns]
    stems = [c[0] for c in core]
    has_loop = any(s.startswith("b") and not s.startswith(("bic", "bfc", "bfi"))
                   and ".L" in ops for s, _, ops in core)
    # --- single-instruction returns -------------------------------------
    if len(core) == 2 and core[1][0] == "bx":
        s, _, ops = core[0]
        m = re.match(r"r0, #(-?\d+|0x[0-9a-fA-F]+)$", ops)
        if s in ("movs", "mov") and m:
            v = m.group(1)
            return (f"ret_const_{v.replace('-', 'neg').replace('0x', '0x')}",
                    f"Returns the constant {v}.", "out: r0 = constant")
        m = re.match(r"r0, (r\d+)$", ops)
        if s == "mov" and m:
            return (f"ret_{m.group(1)}", f"Returns its argument in {m.group(1)} unchanged.",
                    f"in: {m.group(1)}; out: r0 = {m.group(1)}")
        m = re.match(r"(r0|r1), \[r0(?:, #(0x[0-9a-f]+|\d+))?\]$", ops)
        if s in LOAD and m:
            ty, _ = LOAD[s]
            off = m.group(2) or "0"
            return (f"field{ty[1:]}_load_r{m.group(1)[1]}_off{off}",
                    f"Loads the {ty} field at offset {off} of the struct "
                    f"pointed to by r0 and returns it in {m.group(1)}.",
                    "in: r0 = struct pointer; out: loaded field value")
        m = re.match(r"(r\d+), \[r0(?:, #(0x[0-9a-f]+|\d+))?\]$", ops)
        if s in STORE and m:
            off = m.group(2) or "0"
            return (f"field{STORE[s][1:]}_store_off{off}",
                    f"Stores {m.group(1)} into the {STORE[s]} field at "
                    f"offset {off} of the struct pointed to by r0.",
                    f"in: r0 = struct pointer, {m.group(1)} = value; side effect: one field write")
        if s in ("adds", "add", "subs", "sub", "ands", "and", "orrs", "orr",
                 "eors", "eor", "muls", "mul", "lsls", "lsl", "lsrs", "lsr",
                 "asrs", "asr", "rsb", "rsbs"):
            return (f"arith_{s}_{ops.replace(', ', '_').replace(' ', '').replace('#', 'imm')}",
                    f"Single arithmetic/logic operation: {s} {ops}; result returned in r0.",
                    "in: operand registers; out: r0 = result")
    # --- loops ------------------------------------------------------------
    if has_loop:
        ld = [s for s in stems if s in LOAD]
        st = [s for s in stems if s in STORE]
        if ld and st:
            return ("word_copy_loop",
                    "Loop copying data word-by-word (load/store pair inside "
                    "a backward-branch loop, typically ITTT-predicated).",
                    "in: source/destination/end pointers per AAPCS order; side effect: memory copy")
        if st and not ld:
            return ("fill_loop",
                    "Loop storing a value repeatedly (fill/zero loop with a "
                    "backward branch).",
                    "side effect: repeated memory stores")
        if ld and not st:
            return ("scan_loop",
                    "Loop loading repeatedly (scan/compare-style loop with a "
                    "backward branch); result in r0.",
                    "out: r0 = loop result")
    # --- multi-store struct initialisers ----------------------------------
    stores = [(s, ops) for s, _, ops in core if s in STORE]
    loads = [(s, ops) for s, _, ops in core if s in LOAD]
    if len(stores) >= 2 and not loads and all("[r0" in o for _, o in stores):
        offs = []
        for _, o in stores:
            m = re.search(r"#(0x[0-9a-f]+|\d+)\]", o)
            offs.append(m.group(1) if m else "0")
        return ("struct_init_fields",
                "Initialises several fields of the struct pointed to by r0 "
                f"(stores at offsets {', '.join(offs)}), zeroing some and "
                "storing the r1/r2 arguments into others.",
                "in: r0 = struct pointer, r1/r2 = field values; side effect: field writes")
    if len(stores) == 1 and len(core) <= 4 and "[r0" in stores[0][1]:
        s, ops = stores[0]
        m = re.search(r"#(0x[0-9a-f]+|\d+)\]", ops)
        off = m.group(1) if m else "0"
        return (f"field{STORE[s][1:]}_store_off{off}",
                f"Stores a value into the {STORE[s]} field at offset {off} "
                "of the struct pointed to by r0 (with minor value adjustment).",
                "in: r0 = struct pointer; side effect: one field write")
    if len(loads) == 1 and len(core) <= 4:
        s, ops = loads[0]
        ty, _ = LOAD.get(s, ("u32", 4))
        m = re.search(r"#(0x[0-9a-f]+|\d+)\]", ops)
        off = m.group(1) if m else "0"
        return (f"field{ty[1:]}_load_off{off}",
                f"Loads the {ty} field at offset {off} (via r0-based "
                "addressing, possibly through an intermediate register) and "
                "returns it in r0.",
                "in: r0 = base pointer; out: r0 = loaded value")
    if len(core) <= 6 and all(s in ("movs", "mov", "bx") or s in LOAD or s in STORE
                              for s in stems):
        return ("field_shuffle",
                "Short register/field shuffle: moves and/or field accesses "
                "with no calls and no loop.",
                "in/out: per the instruction sequence in the body")
    seq = "_".join(stems[:4])
    return (f"leaf_{seq}",
            "Small leaf function; behaviour is the instruction sequence "
            "in the body (no calls, no literal pool).",
            "in/out: per the instruction sequence in the body")


def header(addr, size, name, summary, regs, confidence, evidence_note):
    return [
        "/*",
        f" * {name} — flash 0x{addr:08X} (app+0x{addr - P.APP_BASE:X}), {size} bytes, leaf.",
        " *",
        f" * Behaviour: {summary}",
        f" * Registers: {regs}.",
        f" * Naming: {evidence_note} [confidence: {confidence}]",
        " *",
        " * Generated by tools/gen_asm.py from the verified plaintext image;",
        " * header and alias added by tools/readability_cleanup.py. The",
        " * maintainer's rule: this file counts only while the byte-compare",
        " * in tools/pipeline.py passes. See decomp/STYLE.md.",
        " */",
    ]


def assemble_bytes(text, stem):
    """Assemble source text, return the .text.<stem> section bytes."""
    BUILD = P.BUILD / "cleanup"
    BUILD.mkdir(parents=True, exist_ok=True)
    srcf = BUILD / f"{stem}.S"
    srcf.write_text(text)
    obj = BUILD / f"{stem}.o"
    out = BUILD / f"{stem}.bin"
    r = subprocess.run([P.CC, *P.CPU_FLAGS, "-c", str(srcf), "-o", str(obj)],
                       capture_output=True, text=True)
    if r.returncode != 0:
        raise RuntimeError(r.stderr.strip().splitlines()[-1] if r.stderr else "as failed")
    r = subprocess.run([P.OBJCOPY, "-O", "binary", f"--only-section=.text.{stem}",
                        str(obj), str(out)], capture_output=True, text=True)
    if r.returncode != 0:
        raise RuntimeError(r.stderr.strip())
    return out.read_bytes()


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--force", action="store_true",
                    help="re-clean files already cleaned (old header/alias "
                         "stripped first; bytes re-verified as usual)")
    ap.add_argument("--only", default="")
    args = ap.parse_args()

    census = {f["address"]: f for f in json.loads(P.CENSUS.read_text())["functions"]}
    tags = json.loads((P.DECOMP / "tags-high-interest.json").read_text())
    tagmap = {}
    for sub, items in tags["subsystems"].items():
        for it in items:
            tagmap[int(it["address"], 16)] = sub

    registry = {}
    if NAMES_JSON.exists():
        registry = json.loads(NAMES_JSON.read_text())

    changed = reverted = skipped = 0
    for srcf in sorted(SRC.glob("func_*.S")) + [SRC / "scatter_copy.S"]:
        if not srcf.exists():
            continue
        m = re.match(r"func_([0-9a-f]{8})", srcf.stem)
        addr = int(m.group(1), 16) if m else 0x081CA180
        if args.only and f"{addr:08x}" != args.only.lower():
            continue
        text = srcf.read_text()
        if "readability_cleanup" in text:
            if not args.force:
                skipped += 1
                continue
            # strip the previous cleanup: header block + alias lines
            old = registry.get(f"0x{addr:08x}", {}).get("name")
            ls = text.splitlines()
            if ls and ls[0].strip() == "/*":
                end = next(i for i, l in enumerate(ls) if l.strip() == "*/")
                ls = ls[end + 1:]
            if old and old != srcf.stem:
                ls = [l for l in ls
                      if l.strip() not in (f".global {old}", f"{old}:")]
            text = "\n".join(ls).lstrip("\n")
            if not text.endswith("\n"):
                text += "\n"
        cen = census.get(addr, {})
        size = cen.get("size", 0)
        insns = parse_insns(text)
        if addr in KNOWN:
            name, summary, conf = KNOWN[addr]
            stem_name = name
            regs = ("in: r1 = src, r2 = dst, r3 = end" if "copy" in name
                    else "in: r2 = dst, r3 = end")
            ev = "canonical name from the census 'known' evidence and the startup scatter table"
        else:
            stem, summary, regs = classify(addr, insns, size)
            stem_name = f"{stem}__{addr:08x}"
            conf = "pattern"
            ev = ("systematic pattern name derived from the function's own "
                  "instruction sequence (STYLE.md scheme); no string or "
                  "symbol evidence names this function")
        if addr in tagmap:
            ev += (f"; NOTE: tagged high-interest for the double-connection "
                   f"bug, subsystem '{tagmap[addr]}' (tags-high-interest.json)")
        # build new text: header + alias symbol at the entry label
        lines = text.splitlines()
        # drop the old /* ... */ header
        if lines and lines[0].strip() == "/*":
            end = next(i for i, l in enumerate(lines) if l.strip() == "*/")
            lines = lines[end + 1:]
        body = "\n".join(lines).lstrip("\n")
        sym = srcf.stem
        alias = (f"    .global {stem_name}\n"
                 f"{stem_name}:\n") if stem_name != sym else ""
        body = body.replace(f"{sym}:\n", f"{sym}:\n{alias}", 1)
        new_text = "\n".join(header(addr, size, stem_name, summary, regs, conf, ev)) \
            + "\n" + body
        if not new_text.endswith("\n"):
            new_text += "\n"
        # --- the gate: bytes must not change ------------------------------
        try:
            before = assemble_bytes(text, sym)
            after = assemble_bytes(new_text, sym)
        except RuntimeError as e:
            print(f"0x{addr:08X}: ASSEMBLY ERROR {e} — reverted")
            reverted += 1
            continue
        if before != after:
            print(f"0x{addr:08X}: BYTES WOULD CHANGE — reverted")
            reverted += 1
            continue
        registry[f"0x{addr:08x}"] = {
            "name": stem_name, "confidence": conf, "summary": summary,
            "source": srcf.name,
            "evidence": "census known" if addr in KNOWN else "instruction pattern",
        }
        if not args.dry_run:
            srcf.write_text(new_text)
        changed += 1
    if not args.dry_run:
        NAMES_JSON.write_text(json.dumps(registry, indent=1, sort_keys=True) + "\n")
    print(json.dumps({"cleaned": changed, "reverted": reverted, "already_clean": skipped}))
    return 0


if __name__ == "__main__":
    sys.exit(main())
