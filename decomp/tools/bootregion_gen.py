#!/usr/bin/env python3
"""Boot-region source generator (evidence side — writes the
checked-in source tree from the recovered reconstruction).

Consumes decomp/build/bootregion/{reconstruction.bin, holes.json,
registry.json} and decomp/census-bootregion.json, and emits:

  * decomp/src/data/bootregion-registry.json — the registry as a
    source-defined data asset (records as {id, base, size}; all
    other record fields are zero in the capture and the asset
    says so);
  * decomp/src/boot/extents.json — the region's declared layout:
    registry extent (from the asset), code extent (from the .S
    files), erased extents (fill 0xFF);
  * decomp/src/boot/boot_XXXX.S — the code extent, one file per
    0x1000 band. Each function is a .text.func_<vma> section in
    the pipeline's format; its body is the function's bytes as
    .byte rows, one decoded instruction per line with the
    disassembly as the comment, literal-pool words as .word
    lines. Data extents inside the code span (string table,
    trailing data) are .rodata.boot_<start> sections of .byte
    rows with an ASCII rendering.
  * decomp/ledger-bootregion.json — per-function ledger entries
    (tier "asm-bytes": the body is source bytes, not yet
    instruction-level assembly; byte_compare "exact" against
    the reconstruction). Functions containing a byte the
    capture could not decide carry "uncertain_bytes" with the
    candidate sets from holes.json.

Why .byte bodies: 109 of the region's bytes were not uniquely
determined by the first capture (the dumper lost one byte per
page; see bootregion_parse.py). Emitting instruction-level
assembly for functions whose bytes are partly undecided would
bake guesses into code, so the tree entered at the .byte
residue tier. The corrected re-capture (2026-12-13, folded in
by bootregion_retire.py) retired all 109 bytes — every byte of
the region is now capture-exact, and the ledger records each
retired byte per function. The .byte form stays until the
promotion tranche (instruction-level .S, then C — the same
ladder as the CM4 build) runs; that tranche's re-capture gate
is satisfied and it is queued, not done.

Usage: bootregion_gen.py [--dir decomp/build/bootregion]
"""
import argparse
import json
import struct
import sys
from pathlib import Path

from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS, CS_OP_MEM

HERE = Path(__file__).resolve().parent
SRC = HERE.parent / "src"
XIP = 0x08000000
CODE_LO, CODE_HI = 0x3000, 0xC4F0

md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
md.detail = True

HEADER = """/*
 * Boot region code extent, band [0x{lo:05x}, 0x{hi:05x}) of flash
 * phys [0, 0x14000) — the AB1571AM first-stage bootloader
 * (Airoha IoT_SDK_for_BT_Audio_V3.10.0, board ab157x_evb).
 *
 * RECONSTRUCTION-ONLY: this region is rebuilt from source so the
 * emulator and the builds no longer depend on the capture; it is
 * never a flash target (the bootloader segment is untouchable).
 *
 * Provenance: the maintainer's Studio dumps of a real S865 bud.
 * The first capture was frame-corrected and hole-recovered by
 * tools/bootregion_parse.py + tools/bootregion_recover.py (the
 * dumper lost one byte per 256-byte page; 211 of the 320 lost
 * bytes were proven from that capture alone and 109 stayed
 * ambiguous with enumerated candidate sets). The corrected
 * re-capture (2026-12-13, tools/bootregion_retire.py) agreed
 * with all 211 proven bytes and retired the 109 — every byte
 * below is now the true byte, read directly from hardware;
 * the ledger (decomp/ledger-bootregion.json) records each
 * retired byte per function.
 *
 * Each function body below is its recovered bytes (.byte rows,
 * one decoded instruction per line, disassembly in the comment;
 * literal-pool words as .word). Tier "asm-bytes": byte-exact by
 * construction; promotion to instruction-level assembly and C
 * follows the pipeline ladder once a re-capture retires the
 * uncertain bytes. Census: decomp/census-bootregion.json.
 * Gate: tools/bootregion_build.py --verify.
 */
    .thumb
    .syntax unified
    .fpu fpv4-sp-d16
"""


def byte_rows(region, lo, hi, width=16):
    lines = []
    for o in range(lo, hi, width):
        chunk = region[o:min(o + width, hi)]
        lines.append("    .byte " + ", ".join(f"0x{b:02x}" for b in chunk))
    return lines


def ascii_preview(region, lo, hi):
    s = bytes(region[lo:hi])
    return "".join(chr(b) if 0x20 <= b <= 0x7E else "." for b in s)


def gen_band(region, holes_by_off, census, lo, hi):
    """Emit the .S text for one band [lo, hi) of the code extent."""
    out = [HEADER.format(lo=lo, hi=hi)]
    funcs = [f for f in census["functions"]
             if lo <= f["address"] - XIP < hi]
    datas = [d for d in census["layout"]["data_extents_in_code"]
             if lo <= d["start"] < hi]
    items = sorted([(f["address"] - XIP, "func", f) for f in funcs] +
                   [(d["start"], "data", d) for d in datas])
    for start, kind, obj in items:
        if kind == "data":
            end = obj["end"]
            out.append(f"/*\n * data extent {obj['kind']} — phys "
                       f"0x{start:05x}..0x{end:05x} ({end - start} bytes).\n */")
            out.append(f"    .section .rodata.boot_{start:05x}, \"a\", %progbits")
            out.append(f"    .global boot_data_{start:05x}")
            for o in range(start, end, 32):
                chunk = region[o:min(o + 32, end)]
                out.append("    .byte " + ", ".join(f"0x{b:02x}" for b in chunk)
                           + f"  /* 0x{o:05x} {ascii_preview(region, o, min(o + 32, end))} */")
            out.append("")
            continue
        f = obj
        start = f["address"] - XIP
        end = start + f["size"]
        vma = f["address"]
        unc = [u for u in f.get("uncertain_bytes", [])]
        still = [u for u in unc
                 if holes_by_off.get(u, {}).get("status") == "ambiguous"]
        retired = [u for u in unc
                   if holes_by_off.get(u, {}).get("method") == "recapture"]
        out.append(f"/*\n * {f['name']} — flash 0x{vma:08x} (phys 0x{start:05x}), "
                   f"{f['size']} bytes, {'leaf' if f['leaf'] else 'non-leaf'}"
                   + (f", calls {len(f['calls'])}" if f['calls'] else "")
                   + ".\n * Tier asm-bytes (see file header)."
                   + (f"\n * UNCERTAIN bytes in this function: "
                      + ", ".join(f"phys 0x{u:05x}" for u in still)
                      if still else "")
                   + (f"\n * Bytes settled by the corrected re-capture: "
                      + ", ".join(
                          f"phys 0x{u:05x} = 0x{holes_by_off[u]['value']:02x} "
                          f"(first-capture choice "
                          f"0x{holes_by_off[u].get('chosen', 0):02x} "
                          + ("was right)" if holes_by_off[u]['value']
                             == holes_by_off[u].get('chosen')
                             else "was wrong)")
                          for u in retired)
                      if retired else "")
                   + "\n */")
        out.append(f"    .section .text.func_{vma:08x}, \"ax\", %progbits")
        out.append(f"    .global {f['name']}")
        out.append(f"    .type {f['name']}, %function")
        out.append(f"{f['name']}:")
        # literal pool words referenced from inside this span
        pool = set()
        o = start
        decoded = {}
        while o < end:
            insns = list(md.disasm(region[o:o + 4], XIP + o))
            if not insns:
                o += 2
                continue
            ins = insns[0]
            decoded[o] = ins
            if ins.mnemonic.startswith("ldr") and "[pc" in ins.op_str:
                for op in ins.operands:
                    if op.type == CS_OP_MEM:
                        ea = ((ins.address + 4) & ~3) + op.mem.disp - XIP
                        if start <= ea < end:
                            pool.add(ea)
            o += ins.size
        o = start
        while o < end:
            if o in pool:
                val = struct.unpack_from("<I", region, o)[0]
                note = "  /* literal pool */"
                for u in range(o, o + 4):
                    hb = holes_by_off.get(u)
                    if hb is None:
                        continue
                    if hb.get("status") == "ambiguous":
                        note += (f" /* UNCERTAIN byte {u - o}: candidates "
                                 + str(hb.get("candidates")) + " */")
                    elif hb.get("method") == "recapture":
                        note += (f" /* byte {u - o} settled by the "
                                 f"corrected re-capture: 0x{hb['value']:02x} */")
                out.append(f"    .word 0x{val:08x}{note}")
                o += 4
                continue
            ins = decoded.get(o)
            if ins is None:
                out.append("    .byte " + ", ".join(
                    f"0x{b:02x}" for b in region[o:o + 2])
                    + f"  /* 0x{XIP + o:08x}: <undecoded> */")
                o += 2
                continue
            bs = region[o:o + ins.size]
            note = f"  /* 0x{ins.address:08x}: {ins.mnemonic} {ins.op_str} */"
            hit = [u for u in unc if o <= u < o + ins.size]
            for u in hit:
                hb = holes_by_off[u]
                if hb.get("status") == "ambiguous":
                    note += (" /* UNCERTAIN byte: candidates "
                             + str(hb.get("candidates")) + " */")
                elif hb.get("method") == "recapture":
                    note += (" /* byte settled by the corrected "
                             f"re-capture: 0x{hb['value']:02x} */")
            out.append("    .byte " + ", ".join(f"0x{b:02x}" for b in bs) + note)
            o += ins.size
        out.append(f"    .size {f['name']}, . - {f['name']}")
        out.append("")
    return "\n".join(out) + "\n"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--dir", type=Path, default=HERE.parent / "build" / "bootregion")
    args = ap.parse_args()

    region = (args.dir / "reconstruction.bin").read_bytes()
    holes_doc = json.loads((args.dir / "holes.json").read_text())
    holes = holes_doc["holes"]
    holes_by_off = {h["offset"]: h for h in holes}
    registry = json.loads((args.dir / "registry.json").read_text())
    census = json.loads((HERE.parent / "census-bootregion.json").read_text())

    # Registry asset.
    asset = {
        "comment": ("The AB1571AM resource registry, flash phys [0, 0x240): "
                    "11 records of 0x30 bytes + the DUMMYEND terminator slot. "
                    "Record format (from the app's registry code — build_index "
                    "0x081E5AC8, search 0x081E5A68, get_base 0x081E5BF8, "
                    "get_size 0x081E5C20 in the stock S865 image): +0x00 u32 id "
                    "(the sort/search key), +0x0C u32 base (XIP form), +0x14 "
                    "u32 size; every other field is zero in the capture "
                    "(asserted by tools/bootregion_parse.py at intake). The "
                    "record spans tile flash [0x1000, 0x800000) exactly; the "
                    "registry page itself is the one span no record covers. "
                    "Source asset for the source-built boot region "
                    "(tools/bootregion_build.py); the capture it was parsed "
                    "from is evidence only and is not a build input."),
        "record_size": 0x30,
        "terminator": {"slot": registry["terminator"]["slot"],
                       "magic": "DUMMYEND"},
        "registered_keys": [0, 1, 3, 4, 8, 9],
        "records": [{"id": r["id"], "base": f"0x{r['base']:08x}",
                     "size": f"0x{r['size']:08x}"} for r in registry["records"]],
    }
    (SRC / "data/bootregion-registry.json").write_text(
        json.dumps(asset, indent=1) + "\n")

    # Extents declaration.
    extents = {
        "comment": ("Declared layout of flash phys [0, 0x14000) for the "
                    "source-built boot region (tools/bootregion_build.py). "
                    "Every byte of the region comes from exactly one entry: "
                    "the registry data asset, the assembled code extent, or "
                    "a declared erased extent (erased flash reads 0xFF; the "
                    "capture shows these extents erased — runs of 0xFF "
                    "measured at intake, not assumed)."),
        "region_length": 0x14000,
        "extents": [
            {"kind": "registry", "start": 0, "end": 0x240,
             "source": "src/data/bootregion-registry.json"},
            {"kind": "erased", "start": 0x240, "end": CODE_LO, "fill": 255},
            {"kind": "code", "start": CODE_LO, "end": CODE_HI,
             "source": "src/boot/boot_*.S"},
            {"kind": "erased", "start": CODE_HI, "end": 0x14000, "fill": 255},
        ],
    }
    boot_dir = SRC / "boot"
    boot_dir.mkdir(parents=True, exist_ok=True)
    (boot_dir / "extents.json").write_text(json.dumps(extents, indent=1) + "\n")

    # .S bands.
    bands = []
    for lo in range(CODE_LO, CODE_HI, 0x1000):
        hi = min(lo + 0x1000, CODE_HI)
        name = f"boot_{lo:05x}.S"
        (boot_dir / name).write_text(gen_band(region, holes_by_off, census, lo, hi))
        bands.append(name)

    # Ledger.
    ledger_fns = {}
    for f in census["functions"]:
        e = dict(f)
        e["tier"] = "asm-bytes"
        e["byte_compare"] = ("exact (source bytes vs the corrected "
                             "re-capture; every byte capture-exact)")
        if e.get("uncertain_bytes"):
            detail = []
            for u in e["uncertain_bytes"]:
                hb = holes_by_off[u]
                d = {"offset": u,
                     "candidates": hb.get("candidates"),
                     "chosen": hb.get("chosen", hb.get("value"))}
                if hb.get("method") == "recapture":
                    d["retired_by"] = "corrected re-capture (2026-12-13)"
                    d["value"] = hb["value"]
                    d["candidate_set_contained"] = \
                        hb.get("candidate_set_contained")
                detail.append(d)
            if all(holes_by_off[u].get("method") == "recapture"
                   for u in e["uncertain_bytes"]):
                e["retired_detail"] = detail
            else:
                e["uncertain_detail"] = detail
        ledger_fns[f"0x{f['address']:08x}"] = e
    ledger = {
        "functions": ledger_fns,
        "generated_by": "tools/bootregion_gen.py",
        "image": "bootregion (S865 Studio captures: frame-defect "
                 "capture, frame-corrected + hole-recovered, then "
                 "retired byte-exact by the corrected re-capture)",
        "segment_base": XIP,
        "version": 1,
    }
    if "recapture" in holes_doc:
        ledger["recapture"] = holes_doc["recapture"]
        ledger["promotion_gate"] = (
            "SATISFIED (2026-12-13): the corrected re-capture "
            "retired all 109 first-capture-uncertain bytes — "
            "211/211 proven bytes confirmed, 83/109 candidate "
            "sets contained the true byte, 26 outside for the "
            "two generator flaws recorded in the recapture "
            "analysis (no proven recovery was wrong). Every byte "
            "of the region is now capture-exact, so the "
            "instruction-level promotion tranche (asm-bytes -> "
            "instruction-level .S -> C) is unblocked. The "
            "tranche itself is QUEUED, not done: tier remains "
            "asm-bytes until it runs.")
    (HERE.parent / "ledger-bootregion.json").write_text(
        json.dumps(ledger, indent=1) + "\n")

    print(f"registry asset: {len(asset['records'])} records")
    print(f"bands written: {bands}")
    print(f"ledger functions: {len(ledger_fns)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
