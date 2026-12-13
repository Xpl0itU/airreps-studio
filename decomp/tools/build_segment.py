#!/usr/bin/env python3
"""M3 whole-segment CM4 build: census-generated link map + residue
assembly (Task Y).

The build the firmware-dev-loop plan §4/M3 calls for, at the fidelity
current tranche coverage allows:

  * every promoted function (ledger byte-identical, resolved through
    src/modules.json) is compiled from its module source file and
    placed by a generated linker script at its stock flash VMA —
    placement is part of byte-identity for pc-relative code;
  * every byte not covered by a promoted span is carried as residue:
    gap chunks extracted from the baseline image, emitted as .incbin
    sections, placed at their VMAs by the same script. Residue is
    byte-exact by construction and shrinks as tranches promote;
  * external branch/call targets (ext_<addr> symbols) are bound by
    address in the script, exactly as in the per-function VMA gate.

Gate B check (plan §1.2): the no-op build must reproduce the baseline
segment byte-for-byte.
  --baseline stock   residue + promoted stock forms  == stock segment
  --baseline ultra   residue from the shipped ULTRA (v1.4.x) image,
                     with the three §2.5 code patches in their native
                     source forms (ultra-native/native/<model>/) in
                     place of the stock forms == ULTRA segment.
                     Everything else ULTRA changed in CM4 (rodata
                     string, version) is still residue in this build;
                     the report says so. MagicPairing (v1.5.0) is not
                     in the v1.4.x baseline and is not claimed here.
  --baseline ultra150  Gate 2 (Task W): residue + promoted forms from
                     the STOCK image, the three code patches in native
                     form, the BT-name rodata port, and the MagicPairing
                     module compiled from source and placed at its slot
                     with its branch/pointer sites applied by the proven
                     encoder (build_magicpairing.apply_patches). The
                     verdict is the build_ultra.py verify discipline at
                     whole-segment scale: every diff vs the shipped
                     ULTRA v1.5.0 segment must fall inside the
                     characterised MagicPairing envelope (module slot +
                     hook sites); diffs anywhere else fail the gate.
                     The report also carries a per-byte provenance
                     accounting (residue / source / native source /
                     module / delta sites) that must partition the
                     segment exactly — zero gaps, zero overlaps.

Models: 865 uses the full promoted corpus (the ledger's model);
705 currently has only the four ultra-native functions promoted, so
its build is the same machinery at 4-function coverage — the measured
gap is the point. Per-model stock differences are never normalised:
each model builds from its own image, spans and native forms.

Outputs (all under build/segment/, gitignored): generated linker
script, residue blobs + residue.S, objects, ELF, segment .bin,
link-map.txt and report-<model>-<baseline>.json with coverage
(promoted source bytes vs residue bytes) and the byte-compare verdict.

Usage:
  build_segment.py --model 865 --baseline stock
  build_segment.py --model 865 --baseline ultra
  build_segment.py --model 705 --baseline stock|ultra
"""
import argparse
import hashlib
import json
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent
SRC = DECOMP / "src"
OUT = DECOMP / "build" / "segment"
CORPUS = Path.home() / "workspace/airreps/firmware"

sys.path.insert(0, str(HERE))
import pipeline as P  # noqa: E402

MODELS = {
    "865": {"seg_len": 0x19D000,
            "stock": "unpacked_V310.1.865.10_fota.bin.raw",
            "ultra": "unpacked_V310.1.865.10_ultra_fota.bin.raw",
            "ultra150": "unpacked_V310.1.865.10_ultra_v150_fota.bin.raw"},
    "705": {"seg_len": 0x195000,
            "stock": "unpacked_V310.1.705.59_fota.bin.raw",
            "ultra": "unpacked_V310.1.705.59_ultra_fota.bin.raw",
            "ultra150": "unpacked_V310.1.705.59_ultra_v150_fota.bin.raw"},
}
APP_BASE = 0x081CA000
APP_RAW = 0xA8000

# ultra-native native forms: model -> list of
# (addr, stock_span, native_file, native_section, native_len or None
#  for whole-span). The gate form is a 4-byte stub at the entry; the
# rest of its stock span stays residue (verify_ultra_native.py).
NATIVE = {
    "865": [
        (0x08263B0C, 88, "apple_mode_gate__08263b0c.S",
         ".text.apple_mode_gate__08263b0c", 4),
        (0x0825CDB4, 116, "popup_is_enabled__0825cdb4.S",
         ".text.popup_is_enabled__0825cdb4", None),
        (0x0825CE28, 88, "popup_mode_is_conditional__0825ce28.S",
         ".text.popup_mode_is_conditional__0825ce28", None),
        (0x0824FE24, 92, "volume_swipe_prompts__0824fe24.S",
         ".text.volume_swipe_prompts__0824fe24", None),
    ],
    "705": [
        (0x0825FD84, 88, "apple_mode_gate__0825fd84.S",
         ".text.apple_mode_gate__0825fd84", 4),
        (0x082597C8, 124, "popup_is_enabled__082597c8.S",
         ".text.popup_is_enabled__082597c8", None),
        (0x08259844, 88, "popup_mode_is_conditional__08259844.S",
         ".text.popup_mode_is_conditional__08259844", None),
        (0x0824C944, 92, "volume_swipe_prompts__0824c944.S",
         ".text.volume_swipe_prompts__0824c944", None),
    ],
}
# S705 stock-form promoted set (ultra-native/src/705/): addr -> span.
STOCK_705 = {0x0825FD84: 88, 0x082597C8: 124, 0x08259844: 88,
             0x0824C944: 92}


def run(cmd):
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode != 0:
        raise SystemExit(f"FAILED: {' '.join(map(str, cmd))}\n{r.stderr}")
    return r.stdout


def promoted_865():
    """(addr, span, source_rel, section) for ledger byte-PASS rows."""
    manifest = json.loads((SRC / "modules.json").read_text())["functions"]
    ledger = json.loads(P.LEDGER.read_text())["functions"]
    census = {f["address"]: f
              for f in json.loads(P.CENSUS.read_text())["functions"]}
    out, skipped = [], []
    for key, ent in sorted(manifest.items()):
        a = int(key, 16)
        row = ledger.get(key, {})
        if row.get("byte_compare") != "PASS":
            skipped.append((a, row.get("tier", "no ledger row")))
            continue
        span = ent.get("vma_span") or census[a]["size"]
        out.append({"addr": a, "span": span, "file": ent["file"],
                    "section": f".text.{ent['symbol']}"})
    return out, skipped


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--model", choices=["865", "705"], required=True)
    ap.add_argument("--baseline", choices=["stock", "ultra", "ultra150"],
                    default="stock")
    args = ap.parse_args()
    cfg = MODELS[args.model]
    seg_len = cfg["seg_len"]
    image = (CORPUS / cfg[args.baseline]).read_bytes()
    baseline = image[APP_RAW:APP_RAW + seg_len]
    assert len(baseline) == seg_len
    # Gate 2 (ultra150) is assembled from the STOCK image (residue and
    # promoted forms are stock bytes; the ULTRA delta is applied as a
    # declared layer) and compared against the shipped v1.5.0 segment.
    if args.baseline == "ultra150":
        stock_image = (CORPUS / cfg["stock"]).read_bytes()
        residue_seg = stock_image[APP_RAW:APP_RAW + seg_len]
    else:
        residue_seg = baseline

    work = OUT / f"{args.model}-{args.baseline}"
    (work / "residue").mkdir(parents=True, exist_ok=True)
    (work / "obj").mkdir(parents=True, exist_ok=True)

    # ---- promoted set ------------------------------------------------
    skipped = []
    if args.model == "865":
        promoted, skipped = promoted_865()
    else:
        promoted = [{"addr": a, "span": s,
                     "file": f"../ultra-native/src/705/func_{a:08x}.S",
                     "section": f".text.func_{a:08x}"}
                    for a, s in sorted(STOCK_705.items())]

    # ULTRA baselines: swap the §2.5 code patches to native forms.
    native_files = []
    if args.baseline in ("ultra", "ultra150"):
        by_addr = {p["addr"]: p for p in promoted}
        for addr, stock_span, fname, section, nlen in NATIVE[args.model]:
            span = nlen if nlen is not None else stock_span
            entry = {"addr": addr, "span": span,
                     "file": f"../ultra-native/native/{args.model}/{fname}",
                     "section": section}
            if addr in by_addr:
                by_addr[addr].update(entry)
            else:
                promoted.append(entry)
            native_files.append(fname)
        promoted.sort(key=lambda p: p["addr"])

    # Overlap audit: the leaf tranche contains overlapping alternate
    # entries (individually byte-verified, e.g. 0x082184F8 contains
    # 0x08218500). A whole-segment link places each byte once, so
    # contained/overlapping spans are dropped from placement (their
    # bytes are emitted by the containing span or by residue) and
    # reported; coverage below is the union, never double-counted.
    promoted.sort(key=lambda p: (p["addr"], -p["span"]))
    kept, contained = [], []
    covered_end = 0
    for p in promoted:
        if p["addr"] < covered_end:
            contained.append(p)
            continue
        kept.append(p)
        covered_end = p["addr"] + p["span"]
    promoted = kept
    spans = [(p["addr"], p["addr"] + p["span"]) for p in promoted]
    if spans and (spans[0][0] < APP_BASE
                  or spans[-1][1] > APP_BASE + seg_len):
        raise SystemExit("promoted span outside segment")

    # ---- compile promoted sources first (section-size audit) ---------
    sources = sorted({p["file"] for p in promoted})
    objects = []
    for rel in sources:
        src = (SRC / rel).resolve()
        obj = work / "obj" / (re.sub(r"[^A-Za-z0-9]+", "_", rel) + ".o")
        run([P.CC, *P.CPU_FLAGS, "-c", str(src), "-o", str(obj)])
        objects.append(obj)
    # Actual section sizes win over census spans where they differ
    # (scatter_copy: census 14 B, registered/section 16 B). A larger
    # section extends the placed span; the byte-compare is the gate.
    sec_size = {}
    objdump = str(P.TC_BIN / "arm-none-eabi-objdump")
    for obj in objects:
        for line in run([objdump, "-h", str(obj)]).splitlines():
            parts = line.split()
            if len(parts) >= 3 and parts[1].startswith(".text."):
                sec_size[parts[1]] = int(parts[2], 16)
    span_adjustments = []
    for p in promoted:
        actual = sec_size.get(p["section"])
        if actual is None:
            raise SystemExit(f"section {p['section']} not in objects")
        if actual != p["span"]:
            span_adjustments.append([hex(p["addr"]), p["span"], actual])
            p["span"] = actual
    # re-run containment with audited spans
    promoted.sort(key=lambda p: (p["addr"], -p["span"]))
    kept, covered_end = [], 0
    for p in promoted:
        if p["addr"] < covered_end:
            contained.append(p)
            continue
        kept.append(p)
        covered_end = p["addr"] + p["span"]
    promoted = kept
    spans = [(p["addr"], p["addr"] + p["span"]) for p in promoted]

    # ---- residue chunks ----------------------------------------------
    chunks = []
    cur = APP_BASE
    for s, e in spans:
        if s > cur:
            chunks.append((cur, s))
        cur = max(cur, e)
    if cur < APP_BASE + seg_len:
        chunks.append((cur, APP_BASE + seg_len))
    residue_lines = ["    .thumb", "    .syntax unified"]
    for s, e in chunks:
        blob = residue_seg[s - APP_BASE:e - APP_BASE]
        name = f"res_{s:08x}.bin"
        (work / "residue" / name).write_bytes(blob)
        residue_lines += [
            f'    .section .residue.{s:08x}, "a", %progbits',
            f'    .incbin "residue/{name}"']
    (work / "residue.S").write_text("\n".join(residue_lines) + "\n")

    res_obj = work / "obj" / "residue.o"
    run([P.CC, *P.CPU_FLAGS, "-c", str(work / "residue.S"),
         "-I", str(work), "-o", str(res_obj)])
    objects.append(res_obj)

    # undefined ext_<addr> symbols -> address bindings
    undef, defined = set(), set()
    for obj in objects:
        for line in run([P.NM, str(obj)]).splitlines():
            parts = line.split()
            if len(parts) == 2 and parts[0] == "U":
                undef.add(parts[1])
            elif len(parts) == 3:
                defined.add(parts[2])
    assigns = []
    for sym in sorted(undef - defined):
        m = re.fullmatch(r"(?:ext|fn)_([0-9a-f]{8})", sym) or re.fullmatch(r".*__([0-9a-f]{8})", sym)
        if not m:
            raise SystemExit(f"undefined symbol {sym} is not an "
                             "ext_<addr>/fn_<addr> binding")
        assigns.append(f"{sym} = 0x{m.group(1)};")

    # ---- generated link map -------------------------------------------
    placed = [(p["addr"], p["section"]) for p in promoted]
    placed += [(s, f".residue.{s:08x}") for s, _ in chunks]
    placed.sort()
    script = ["/* Generated by tools/build_segment.py — do not edit.",
              f" * Model S{args.model}, baseline {args.baseline}: "
              f"{len(promoted)} promoted sections + {len(chunks)} "
              "residue chunks,",
              " * each placed at its stock flash VMA. */"]
    script += assigns
    script.append("SECTIONS {")
    for addr, section in placed:
        script.append(f"  {section} {addr:#x} : {{ *({section}) }}")
    # Unplaced .text.* sections are the contained alternate entries
    # and any other module-file sections outside the promoted set:
    # discard, never orphan-place.
    script.append("  /DISCARD/ : { *(.ARM.attributes) *(.comment) "
                  "*(.note*) *(.text) *(.text.*) *(.data) *(.bss) }")
    script.append("}")
    (work / "segment.ld").write_text("\n".join(script) + "\n")

    elf = work / "segment.elf"
    run([str(P.TC_BIN / "arm-none-eabi-ld"), "-T",
         str(work / "segment.ld"), "-Map", str(work / "link-map.txt"),
         "-o", str(elf)] + [str(o) for o in objects])
    out_bin = work / "segment.bin"
    run([P.OBJCOPY, "-O", "binary", str(elf), str(out_bin)])
    built = out_bin.read_bytes()

    # ---- Gate 2 delta layer (ultra150 only) ----------------------------
    # The pre-delta segment is the stock segment with the three code
    # patches in native form. The MagicPairing module is compiled from
    # its C source and placed at its slot, its branch/pointer sites are
    # written by the proven encoder, and the BT-name rodata port is
    # applied — the same delta build_ultra.py applies, here as a
    # declared layer of the segment build. Before any site is written,
    # the bytes under it must still be the stock bytes: the delta layer
    # never masks a build error underneath it.
    delta_sites = []  # (flash_addr, len, provenance class)
    if args.baseline == "ultra150":
        scripts = DECOMP.parent / "scripts"
        sys.path.insert(0, str(scripts / "magicpairing"))
        sys.path.insert(0, str(scripts / "ultra"))
        gcc15 = (Path.home() / "workspace/airreps/mp-build/toolchains"
                 / "gcc15/bin/arm-none-eabi-gcc")
        if gcc15.exists():
            os.environ["MP_GCC"] = str(gcc15)
        import build_magicpairing as bmp
        import build_ultra as bu
        mcfg = bmp.MODELS[args.model]
        moff = mcfg["module_base"] - APP_BASE
        sites = [(s, 4) for s, _, _ in mcfg["branches"]] \
            + [(a, 4) for a, _ in mcfg["pointers"]] \
            + [(mcfg["module_base"], bmp.MODULE_LEN)]
        for addr, ln in sites:
            off = addr - APP_BASE
            if built[off:off + ln] != residue_seg[off:off + ln]:
                raise SystemExit(
                    f"delta pre-image mismatch at {addr:#x}: segment "
                    "build does not hold stock bytes under the "
                    "MagicPairing delta site")
        with tempfile.TemporaryDirectory() as td:
            module, symbols = bmp.build_module(args.model, td)
        built = bmp.apply_patches(built, args.model, module, symbols)
        delta_sites += [(mcfg["module_base"], bmp.MODULE_LEN,
                         "module-c-source")]
        delta_sites += [(s, 4, "delta-branch-hooks")
                        for s, _, _ in mcfg["branches"]]
        delta_sites += [(a, 4, "delta-pointers")
                        for a, _ in mcfg["pointers"]]
        # BT-name rodata port (build_ultra.patch_bt_name_rodata,
        # applied to the segment slice).
        name_off = bu.MODELS[args.model]["name_rodata_raw"] - APP_RAW
        if built[name_off:name_off + 12] != bu.OLD_NAME + b"\0":
            raise SystemExit("delta pre-image mismatch at the BT-name "
                             "rodata slot")
        seg = bytearray(built)
        seg[name_off:name_off + 11] = b"AirPods Pro"
        seg[name_off + 11] = 0
        built = bytes(seg)
        delta_sites.append((APP_BASE + name_off, 12, "delta-name-rodata"))
        out_bin.write_bytes(built)

    # ---- provenance accounting -----------------------------------------
    # Every byte of the segment is accounted exactly once: residue,
    # promoted source, native-form source, or a declared delta class.
    intervals = [(APP_BASE, APP_BASE + seg_len, "residue")]

    def overlay(intervals, s, e, cls):
        out = []
        for a, b, c in intervals:
            if e <= a or s >= b:
                out.append((a, b, c))
                continue
            if a < s:
                out.append((a, s, c))
            out.append((max(a, s), min(b, e), cls))
            if b > e:
                out.append((e, b, c))
        return out

    for p in promoted:
        cls = "source-native" if "ultra-native/native" in p["file"] \
            else "source"
        intervals = overlay(intervals, p["addr"], p["addr"] + p["span"],
                            cls)
    for addr, ln, cls in delta_sites:
        intervals = overlay(intervals, addr, addr + ln, cls)
    intervals.sort()
    assert intervals[0][0] == APP_BASE \
        and intervals[-1][1] == APP_BASE + seg_len \
        and all(intervals[i][1] == intervals[i + 1][0]
                for i in range(len(intervals) - 1)), \
        "provenance does not partition the segment"
    provenance = {}
    for a, b, c in intervals:
        provenance[c] = provenance.get(c, 0) + (b - a)
    assert sum(provenance.values()) == seg_len

    # ---- verdict + coverage -------------------------------------------
    promoted_bytes = sum(p["span"] for p in promoted)
    residue_bytes = seg_len - promoted_bytes
    diff_ranges = []
    if built != baseline:
        i, n = 0, max(len(built), len(baseline))
        while i < n:
            b = built[i] if i < len(built) else None
            t = baseline[i] if i < len(baseline) else None
            if b != t:
                j = i
                while j < n and (built[j] if j < len(built) else None) \
                        != (baseline[j] if j < len(baseline) else None):
                    j += 1
                diff_ranges.append([hex(APP_BASE + i), j - i])
                i = j
            else:
                i += 1
    # Gate 2 classification (ultra150): every diff range vs the shipped
    # v1.5.0 segment must fall inside the MagicPairing envelope — the
    # module slot, or a branch/pointer hook site (build_ultra.py's
    # verify criterion). Anything outside fails the gate.
    gate2 = None
    if args.baseline == "ultra150":
        mod = next((a, a + ln) for a, ln, c in delta_sites
                   if c == "module-c-source")
        site_offs = [a - APP_BASE for a, ln, c in delta_sites
                     if c in ("delta-branch-hooks", "delta-pointers")]
        env_mod_b = env_hook_b = 0
        env_hook_r = 0
        outside = []
        for hx, ln in diff_ranges:
            st = int(hx, 16) - APP_BASE
            en = st + ln
            if mod[0] - APP_BASE <= st and en <= mod[1] - APP_BASE:
                env_mod_b += ln
            elif any(abs(st - x) <= 4 and en <= x + 4
                     for x in site_offs):
                env_hook_b += ln
                env_hook_r += 1
            else:
                outside.append([hx, ln])
        gate2 = {
            "diff_bytes_inside_module_envelope": env_mod_b,
            "diff_ranges_at_hook_sites": env_hook_r,
            "diff_bytes_at_hook_sites": env_hook_b,
            "diff_ranges_outside_envelope": outside,
            "gate2_pass": not outside,
        }
    report = {
        "model": f"S{args.model}", "baseline": args.baseline,
        "segment_base": hex(APP_BASE), "segment_len": seg_len,
        "promoted_functions": len(promoted),
        "promoted_source_bytes": promoted_bytes,
        "promoted_pct": round(100 * promoted_bytes / seg_len, 3),
        "residue_chunks": len(chunks),
        "residue_bytes": residue_bytes,
        "residue_pct": round(100 * residue_bytes / seg_len, 3),
        "provenance_bytes": provenance,
        "provenance_pct": {k: round(100 * v / seg_len, 3)
                           for k, v in sorted(provenance.items())},
        "skipped_manifest_entries": [
            [hex(a), why] for a, why in skipped],
        "contained_alternate_entries_not_placed": [
            hex(p["addr"]) for p in contained],
        "native_forms_swapped_in": native_files,
        "span_adjustments_census_to_section": span_adjustments,
        "built_len": len(built),
        "built_sha256": hashlib.sha256(built).hexdigest(),
        "baseline_sha256": hashlib.sha256(baseline).hexdigest(),
        "byte_identical_to_baseline": built == baseline,
        "diff_ranges": diff_ranges[:50],
        "diff_range_count": len(diff_ranges),
        "diff_bytes_total": sum(ln for _, ln in diff_ranges),
        "gate2": gate2,
    }
    (work / "report.json").write_text(json.dumps(report, indent=1))
    print(json.dumps(report, indent=1))
    if args.baseline == "ultra150":
        return 0 if gate2 and gate2["gate2_pass"] else 1
    return 0 if built == baseline else 1


if __name__ == "__main__":
    raise SystemExit(main())
