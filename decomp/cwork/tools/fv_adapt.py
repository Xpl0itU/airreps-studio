#!/usr/bin/env python3
"""Task FV: mechanical adapter — Ghidra decompiled C -> chain candidate.

Per RESULTS-FU's adapter spec, with the extensions the full-export
survey forced (all mechanical, all recorded per record):
  - entry FUN_<addr> renamed to the census symbol; a file whose
    entry definition is not exactly FUN_<addr> (Ghidra thunk
    deflections: the body belongs to another function) is REFUSED;
  - callee FUN_<addr> -> ext_<addr>, declared K&R-style
    (uint32_t ext_xxxxxxxx();) so Ghidra's varying call-site arity
    compiles; the harness abstracts callees by address;
  - undefinedN/uint/byte/... typedefs inlined (ghidra_types.h
    contents) so candidates are self-contained;
  - DAT_<addr> -> (*(uint32_t *)(uintptr_t)0x<addr>) (the pool/data
    word's contents); *DAT_<addr> rewritten to dereference through
    that word (Ghidra renders a pointer-typed data item);
  - PTR_<name>_<addr> -> the item's address as an integer;
  - CONCATmn / CARRY4 macros (Ghidra pcode intrinsics);
  - unaff_<reg> entry-state variables declared zero-initialised
    locals (genuinely unknown inputs; the differential decides).

Usage: fv_adapt.py --pop population-fv-band4.json
       --ghidra-dir ~/workspace/airreps/ghidra-pilot/fv-decomp
       --out-dir cwork/fv/ghidra --manifest cwork/fv/ghidra-manifest.json
Run with the decomp-tools venv python (any python3 works).
"""
import argparse
import json
import re
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"

TYPEDEFS = """\
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
typedef uint32_t uint;
typedef uint16_t ushort;
typedef uint8_t uchar;
typedef uint8_t byte;
typedef uint8_t undefined;
typedef uint8_t undefined1;
typedef uint16_t undefined2;
typedef uint32_t undefined4;
typedef uint64_t undefined8;
typedef uint8_t code;
#define CONCAT88(a, b) ((uint64_t)(uint64_t)(a) << 32 | (uint32_t)(b))
#define CONCAT44(a, b) ((uint64_t)(uint32_t)(a) << 32 | (uint32_t)(b))
#define CONCAT42(a, b) ((uint64_t)(uint32_t)(a) << 16 | (uint16_t)(b))
#define CONCAT24(a, b) ((uint32_t)(uint16_t)(a) << 32 | (uint32_t)(b))
#define CONCAT22(a, b) ((uint32_t)(uint16_t)(a) << 16 | (uint16_t)(b))
#define CONCAT21(a, b) ((uint32_t)(uint16_t)(a) << 8 | (uint8_t)(b))
#define CONCAT12(a, b) ((uint32_t)(uint8_t)(a) << 16 | (uint16_t)(b))
#define CONCAT11(a, b) ((uint16_t)(uint8_t)(a) << 8 | (uint8_t)(b))
#define CARRY4(a, b) ((uint32_t)(((uint64_t)(uint32_t)(a) + \\
    (uint32_t)(b)) >> 32))
"""

SIG = re.compile(r"^([A-Za-z_][\w *]*?)\s+(FUN_[0-9a-fA-F]+)\s*\(",
                 re.M)
FUN = re.compile(r"\bFUN_([0-9a-fA-F]{8})\b")
DAT = re.compile(r"\bDAT_([0-9a-fA-F]{8})\b")
STAR_DAT = re.compile(r"\*\s*DAT_([0-9a-fA-F]{8})\b")
PTR = re.compile(r"\bPTR_[A-Za-z0-9_]*?_([0-9a-fA-F]{8})\b")
UNAFF = re.compile(r"\b(unaff_[a-z0-9]+)\b")


def adapt(text, addr, symbol):
    """Return (candidate_text, None) or (None, refusal_reason)."""
    defs = SIG.findall(text)
    entry = [d for d in defs if d[1].lower() == f"fun_{addr:08x}"]
    if not entry:
        names = [d[1] for d in defs] or ["<none>"]
        return None, (f"ghidra entry definition is {names[0]}, not "
                      f"FUN_{addr:08x} (thunk deflection / no "
                      f"function at the census entry)")
    callees = sorted({int(m, 16) for m in FUN.findall(text)}
                     - {addr})
    # *DAT_x first (needs the DAT macro in place, applied below by
    # rewriting the deref to go through the word explicitly).
    text = STAR_DAT.sub(
        lambda m: f"*(uint32_t *)(*(uint32_t *)(uintptr_t)"
                  f"0x{m.group(1).upper()})", text)
    dats = sorted({m for m in DAT.findall(text)})
    ptrs = sorted({m for m in PTR.findall(text)})
    unaffs = sorted(set(UNAFF.findall(text)))
    # Renames.
    text = FUN.sub(
        lambda m: symbol if int(m.group(1), 16) == addr
        else f"ext_{int(m.group(1), 16):08x}", text)
    pre = [f"/*\n * {symbol} — S865 CM4 image, flash 0x{addr:08X}.\n"
           f" * GENERATED candidate (Ghidra 11.4.2 decompiler output,\n"
           f" * Task FV mechanical adapter fv_adapt.py) — FUN_ renamed\n"
           f" * to the census symbol / ext_ callees, DAT_ pool words\n"
           f" * as memory reads. Proof decides: this file converts\n"
           f" * nothing until the ae2_probe ladder records C-byte or\n"
           f" * C-semantic for it.\n */"]
    pre.append(TYPEDEFS.rstrip())
    for t in callees:
        pre.append(f"uint32_t ext_{t:08x}();")
    for d in dats:
        pre.append(f"#define DAT_{d} (*(uint32_t *)(uintptr_t)"
                   f"0x{d.upper()})")
    for p in ptrs:
        name = re.search(r"\bPTR_[A-Za-z0-9_]*?_" + p + r"\b",
                         text)
        if name:
            pre.append(f"#define {name.group(0)} "
                       f"((uint32_t)(uintptr_t)0x{p.upper()})")
    text = "\n".join(pre) + "\n\n" + text.lstrip("\n")
    if unaffs:
        decls = "".join(f"  uint32_t {u} = 0;\n" for u in unaffs)
        # insert just after the entry function's opening brace
        i = text.index(symbol + "(")
        j = text.index("{", i)
        text = text[:j + 1] + "\n" + decls + text[j + 1:]
    return text, None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--pop", required=True)
    ap.add_argument("--ghidra-dir", required=True)
    ap.add_argument("--out-dir", required=True)
    ap.add_argument("--manifest", required=True)
    args = ap.parse_args()
    pop = json.loads((CW / args.pop).read_text())
    gdir = Path(args.ghidra_dir)
    odir = DECOMP / args.out_dir
    odir.mkdir(parents=True, exist_ok=True)
    man = {"functions": {}}
    refused = {}
    for row in pop["functions"]:
        addr = int(row["address"], 16)
        src = gdir / f"{row['address']}.c"
        if not src.exists():
            refused[row["address"]] = "no ghidra export file"
            continue
        text, err = adapt(src.read_text(), addr, row["symbol"])
        if err:
            refused[row["address"]] = err
            continue
        fname = f"{row['symbol']}__{addr:08x}.c"
        (odir / fname).write_text(text)
        man["functions"][row["address"]] = {
            "address": row["address"], "symbol": row["symbol"],
            "size": row["size"], "leaf": True,
            "source": f"{args.out_dir}/{fname}",
            "group": "fv-ghidra"}
    (DECOMP / args.manifest).write_text(json.dumps(
        {"functions": man["functions"], "refused": refused},
        indent=1))
    print(f"adapted: {len(man['functions'])}  refused: {len(refused)}")
    from collections import Counter
    print(Counter(v.split('(')[0] for v in refused.values()))


if __name__ == "__main__":
    main()
