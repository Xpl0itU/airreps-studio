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
                     source forms (src/ultra/<model>/native/) in
                     place of the stock forms == ULTRA segment.
                     Everything else ULTRA changed in CM4 (rodata
                     string, version) is still residue in this build;
                     the report says so. MagicPairing (v1.5.0) is not
                     in the v1.4.x baseline and is not claimed here.
  --baseline ultra150  Gate 2 (Task W), source build of record
                     (Task AD): residue + promoted forms from the
                     STOCK image, the three code patches as the native
                     source forms in src/ultra/<model>/native/, the
                     BT-name rodata as the tree source file
                     src/ultra/bt_name.S, and the MagicPairing module
                     compiled from its C sources (src/magicpairing/)
                     and placed at its slot BY THE LINK — the module
                     binary is a placed .incbin section, its symbols
                     are imported with --just-symbols, and the
                     branch/pointer sites are generated assembly
                     sections referencing those symbols by name
                     (placement data: src/magicpairing/targets.json).
                     No byte is written into a built image anywhere
                     in this build. The verdict is the oracle verify
                     discipline at whole-segment scale: every diff vs
                     the shipped ULTRA v1.5.0 segment must fall inside
                     the characterised MagicPairing envelope (module
                     slot + hook sites); diffs anywhere else fail the
                     gate. The report also carries a per-byte
                     provenance accounting (residue / source / native
                     source / module / placed sites) that must
                     partition the segment exactly — zero gaps, zero
                     overlaps.
  --baseline custom    The INDEPENDENT custom build (Task AK): the
                     same construction as ultra150 — stock residue,
                     native source forms, the compiled MagicPairing
                     module, the BT-name source file — but the
                     shipped ULTRA image is never opened: the stock
                     image is the only firmware input. The verdict
                     is stock-confinement, not oracle parity: every
                     byte that differs from stock must lie inside
                     the declared change set (the regions this build
                     itself placed from non-stock source: the native
                     forms, the module slot, the hook/pointer sites,
                     the name rodata, and the opt-in DID byte). The
                     report carries the change set and the
                     confinement verdict. This is the segment the
                     custom firmware (scripts/build_custom_
                     firmware.py) ships.
  --rust-ports   Opt-in, S865/custom only (Task JC2): also place
                     every record the ledger marks Rust-sourced
                     (c_conversion.source naming a .rs file),
                     compiled with the IR pipeline's rustc config
                     and audited per object before placement
                     (single defined text symbol, address-binding
                     undefined symbols only, no allocated section
                     besides the entry's .text). Refused records
                     are named in the report, never silently built
                     from another source. Their spans join the
                     declared change set as class "source-rust".
                     Off by default; off must reproduce the
                     standing segment byte-for-byte.
  --did-apple-vendor   Opt-in, ultra150 only: place the DID legacy
                     PnP record's corrected vendor byte from
                     src/ultra/did_legacy_vendor.S (data of record in
                     targets.json). Off by default (shipped parity);
                     with it on, Gate 2 is expected to report exactly
                     that one byte outside the envelope.
  --fast-pair    Opt-in, custom only (Task JZ): also place the
                     Fast Pair provider module (src/fastpair/) in
                     its measured ATCI carve slot and redirect the
                     carved handlers' ATCI table entries to
                     fp_atci_stub (placement data of record in
                     src/fastpair/targets.json). The anti-spoofing
                     identity is a build-time input read from a
                     gitignored identity file (plan 5.3); without
                     it the module builds WITHOUT an identity. Off
                     by default; off must reproduce the standing
                     segment byte-for-byte (the module is not
                     compiled, no sites are applied, no NVDM
                     default is emitted - the AFP1 record has none,
                     the FC20 precedent).

Models: 865 uses the full promoted corpus (the ledger's model);
705 currently has only the four ULTRA stock-form functions promoted, so
its build is the same machinery at 4-function coverage — the measured
gap is the point. 605 (Task BJ) builds in the 705 mould: the same
four feature functions as source (its census is landed, its
promotion tranche has not run), its MagicPairing module in the
cave placement form (targets.json carries the per-model slot size
and the tree linker script for it), and a two-string name port.
Per-model stock differences are never normalised:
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
import shutil
import struct
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent
SRC = DECOMP / "src"
OUT = DECOMP / "build" / "segment"
CORPUS = Path(os.environ.get(
    "AIRREPS_FIRMWARE_DIR",
    str(Path.home() / "workspace/airreps/firmware")))

sys.path.insert(0, str(HERE))
import pipeline as P  # noqa: E402

MODELS = {
    "865": {"seg_len": 0x19D000, "app_raw": 0xA8000,
            "stock": "unpacked_V310.1.865.10_fota.bin.raw",
            "ultra": "unpacked_V310.1.865.10_ultra_fota.bin.raw",
            "ultra150": "unpacked_V310.1.865.10_ultra_v150_fota.bin.raw"},
    "705": {"seg_len": 0x195000, "app_raw": 0xA8000,
            "stock": "unpacked_V310.1.705.59_fota.bin.raw",
            "ultra": "unpacked_V310.1.705.59_ultra_fota.bin.raw",
            "ultra150": "unpacked_V310.1.705.59_ultra_v150_fota.bin.raw"},
    # S605 (AirPods 4 V3 TB): same chip, longer DSP0 — the CM4
    # segment starts at raw offset 0xBE000 and runs 0x199000 bytes.
    # Only the stock image exists as a build baseline for it (no
    # v1.4.x generation, and the shipped v1.5.0 segment is a
    # verification reference for verify_ultra_native.py, never a
    # build input), so only "stock" and "custom" are available.
    "605": {"seg_len": 0x199000, "app_raw": 0xBE000,
            "stock": "unpacked_V310.1.605.27_fota.bin.raw"},
}
APP_BASE = 0x081CA000
APP_RAW = 0xA8000

# ULTRA native forms (src/ultra/<model>/native/): model -> list of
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
    "605": [
        (0x08261EE0, 88, "apple_mode_gate__08261ee0.S",
         ".text.apple_mode_gate__08261ee0", 4),
        (0x0825B864, 116, "popup_is_enabled__0825b864.S",
         ".text.popup_is_enabled__0825b864", None),
        (0x0825B8D8, 88, "popup_mode_is_conditional__0825b8d8.S",
         ".text.popup_mode_is_conditional__0825b8d8", None),
        (0x0824E2CC, 92, "volume_swipe_prompts__0824e2cc.S",
         ".text.volume_swipe_prompts__0824e2cc", None),
    ],
}
# S705 stock-form promoted set (src/ultra/705/stock/): addr -> span.
STOCK_705 = {0x0825FD84: 88, 0x082597C8: 124, 0x08259844: 88,
             0x0824C944: 92}
# S605 stock-form promoted set (src/ultra/605/stock/): addr -> span.
# Extents are code + literal pool from the census
# (decomp/census-s605.json), proven by verify_ultra_native.py.
STOCK_605 = {0x08261EE0: 88, 0x0825B864: 116, 0x0825B8D8: 88,
             0x0824E2CC: 92}
STOCK_BY_MODEL = {"705": STOCK_705, "605": STOCK_605}


def run(cmd):
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode != 0:
        raise SystemExit(f"FAILED: {' '.join(map(str, cmd))}\n{r.stderr}")
    return r.stdout


def build_mp_module_rust(model, tcfg, module_len, mpwork):
    """Task NT: build the MagicPairing module from its Rust
    port (src/rust/magicpairing.rs) instead of the C sources.
    Selected with MP_RUST=1; the default C path in
    build_mp_module is byte-identical when the variable is
    unset. The port is behaviour-gated, not byte-gated: the
    internal layout (section order) may differ from the C
    module's, so this path links with a wildcard script (the
    S605 cave script's shape) rather than targets.json's
    link_order. Recorded config: opt-level=z with the
    machine outliner disabled (the tree's RUST_Z_NO_OUTLINER
    form) — at opt-level=s the port measures 7,644 B of text
    and, with the 88 B trampoline, exceeds the S605 cave
    (7,036 B); at z it measures 6,814 B and fits every slot.
    The .ARM.exidx/.ARM.extab sections are stripped, as on
    the census Rust path: the C contract of this build has
    no unwind tables."""
    gcc15 = (Path.home() / "workspace/airreps/mp-build/toolchains"
             / "gcc15/bin/arm-none-eabi-gcc")
    gcc = os.environ.get("MP_GCC") or (str(gcc15) if gcc15.exists()
                                       else "arm-none-eabi-gcc")
    objcopy = str(Path(gcc).parent / "arm-none-eabi-objcopy")
    cargo_rustc = Path.home() / ".cargo" / "bin" / "rustc"
    rustc = os.environ.get("MP_RUSTC") or (
        str(cargo_rustc) if cargo_rustc.exists() else "rustc")
    mp_src = SRC / "magicpairing"
    obj = mpwork / "magicpairing_rust.o"
    run([rustc, "--edition", "2021", "--crate-type", "lib",
         "--emit", "obj", "--target", "thumbv7em-none-eabi",
         "-C", "opt-level=z", "-C", "target-cpu=cortex-m4",
         "-C", "codegen-units=1", "-C", "panic=abort",
         "-C", "overflow-checks=off", "-C", "debuginfo=0",
         "-C", "llvm-args=-enable-machine-outliner=never",
         "--cfg", tcfg["define"],
         str(SRC / "rust" / "magicpairing.rs"), "-o", str(obj)])
    objdump = str(Path(gcc).parent / "arm-none-eabi-objdump")
    for line in run([objdump, "-h", str(obj)]).splitlines():
        parts = line.split()
        if len(parts) >= 3 and (parts[1].startswith(".ARM.exidx")
                                or parts[1].startswith(".ARM.extab")):
            run([objcopy, f"--remove-section={parts[1]}", str(obj)])
    elf = mpwork / "module.elf"
    raw = mpwork / "module.raw"
    if tcfg.get("ld_script"):
        # S605 cave form: the tree's own slot script (it
        # already wildcards .text*/.rodata* and discards
        # the unwind sections), --gc-sections rooted at the
        # hook/pointer site symbols, as in the C path.
        roots = []
        for _site, sym, _is_bl in tcfg["branches"]:
            if sym not in roots:
                roots.append(sym)
        for _site, sym in tcfg["pointers"]:
            if sym not in roots:
                roots.append(sym)
        cflags = ["-mcpu=cortex-m4", "-mthumb", "-Os", "-Wall",
                  "-Wextra", "-Werror", "-ffreestanding",
                  "-fno-builtin", "-fno-common", "-fdata-sections",
                  "-ffunction-sections", f"-D{tcfg['define']}",
                  f"-I{mp_src}"]
        cmd = [gcc, *cflags, "-T", str(mp_src / tcfg["ld_script"]),
               "-nostdlib", "-Wl,--gc-sections", "-Wl,--build-id=none"]
        for sym in roots:
            cmd.append(f"-Wl,-u,{sym}")
        cmd += [str(obj), str(mp_src / "trampoline.S"),
                "-o", str(elf)]
        run(cmd)
    else:
        cflags = ["-mcpu=cortex-m4", "-mthumb", "-Os", "-fno-builtin",
                  "-ffreestanding", "-ffunction-sections",
                  "-fdata-sections", "-Wall", f"-D{tcfg['define']}",
                  f"-I{mp_src}"]
        tramp = mpwork / "trampoline_rust.o"
        run([gcc, *cflags, "-c", str(mp_src / "trampoline.S"),
             "-o", str(tramp)])
        base = tcfg["module_base"]
        script = (f"MEMORY {{ MP_FLASH (rx) : ORIGIN = {base:#x}, "
                  f"LENGTH = {module_len:#x} }}\nSECTIONS {{\n"
                  f"    .text {base:#x} : {{\n"
                  "        *(.text*)\n"
                  "        *(.rodata*)\n"
                  "        . = ALIGN(4);\n"
                  "    } > MP_FLASH\n"
                  "    /DISCARD/ : { *(.ARM.exidx*) *(.ARM.extab*) "
                  "*(.ARM.attributes*) *(.comment*) *(.note*) }\n}\n")
        ldfile = mpwork / "module_rust.ld"
        ldfile.write_text(script)
        run([gcc, "-T", str(ldfile), str(obj), str(tramp),
             "-nostdlib", "-Wl,--build-id=none", "-o", str(elf)])
    run([objcopy, "-O", "binary", str(elf), str(raw)])
    content = raw.read_bytes()
    if len(content) > module_len:
        raise SystemExit("MagicPairing Rust module exceeds its slot")
    return content + b"\xff" * (module_len - len(content)), elf


def build_mp_module(model, tcfg, link_order, module_len, mpwork):
    """Compile the MagicPairing module from its C sources
    (src/magicpairing/) and link it standalone at its slot.
    Returns (padded module bytes, module ELF path). The layout
    (section order, slot size, base) is data of record in
    src/magicpairing/targets.json — the layout the shipped module
    was recovered with; the shipped-form oracle
    (tools/verify_magicpairing_oracle.py) is the reference this
    build is diffed against, never a build input. MP_RUST=1
    swaps the module's implementation to the Task NT Rust
    port (src/rust/magicpairing.rs); the C sources are not
    compiled in that case (swap, don't mix)."""
    if os.environ.get("MP_RUST"):
        return build_mp_module_rust(model, tcfg, module_len, mpwork)
    gcc15 = (Path.home() / "workspace/airreps/mp-build/toolchains"
             / "gcc15/bin/arm-none-eabi-gcc")
    gcc = os.environ.get("MP_GCC") or (str(gcc15) if gcc15.exists()
                                       else "arm-none-eabi-gcc")
    mp_src = SRC / "magicpairing"
    if tcfg.get("ld_script"):
        # Cave-form placement (S605): the module occupies the stock
        # AT+EAUDIO handler's cave and is linked with the tree's own
        # linker script for that slot (src/magicpairing/airoha_605.ld)
        # in a single invocation with --gc-sections, rooted at the
        # hook/pointer site symbols from targets.json — the shape
        # the shipped 605 module was recovered with (catalogue §12;
        # the shipped-form oracle is the reference, never an input).
        # The 865/705 slot build below is a different, separately
        # characterised layout and is not touched by this path.
        roots = []
        for _site, sym, _is_bl in tcfg["branches"]:
            if sym not in roots:
                roots.append(sym)
        for _site, sym in tcfg["pointers"]:
            if sym not in roots:
                roots.append(sym)
        cflags = ["-mcpu=cortex-m4", "-mthumb", "-Os", "-Wall",
                  "-Wextra", "-Werror", "-ffreestanding",
                  "-fno-builtin", "-fno-common", "-fdata-sections",
                  "-ffunction-sections", f"-D{tcfg['define']}",
                  f"-I{mp_src}"]
        elf = mpwork / "module.elf"
        cmd = [gcc, *cflags, "-T", str(mp_src / tcfg["ld_script"]),
               "-nostdlib", "-Wl,--gc-sections", "-Wl,--build-id=none"]
        for sym in roots:
            cmd.append(f"-Wl,-u,{sym}")
        cmd += [str(mp_src / name) for name in
                ("magicpairing.c", "siv_crypto.c", "trampoline.S")]
        cmd += ["-o", str(elf)]
        run(cmd)
        raw = mpwork / "module.raw"
        objcopy = str(Path(gcc).parent / "arm-none-eabi-objcopy")
        run([objcopy, "-O", "binary", str(elf), str(raw)])
        content = raw.read_bytes()
        if len(content) > module_len:
            raise SystemExit("MagicPairing module exceeds its slot")
        return content + b"\xff" * (module_len - len(content)), elf
    cflags = ["-mcpu=cortex-m4", "-mthumb", "-Os", "-fno-builtin",
              "-ffreestanding", "-ffunction-sections",
              "-fdata-sections", "-Wall", f"-D{tcfg['define']}",
              f"-I{mp_src}"]
    objs = []
    for name in ("magicpairing.c", "siv_crypto.c", "trampoline.S"):
        obj = mpwork / (name + ".o")
        run([gcc, *cflags, "-c", str(mp_src / name), "-o", str(obj)])
        objs.append(obj)
    order = "\n        ".join(f"*({s})" for s in link_order)
    base = tcfg["module_base"]
    script = (f"MEMORY {{ MP_FLASH (rx) : ORIGIN = {base:#x}, "
              f"LENGTH = {module_len:#x} }}\nSECTIONS {{\n"
              f"    .text {base:#x} : {{\n        {order}\n"
              "        *(.rodata*)\n        . = ALIGN(4);\n"
              "    } > MP_FLASH\n"
              "    /DISCARD/ : { *(.ARM.exidx*) *(.ARM.attributes*) "
              "*(.comment*) *(.note*) }\n}\n")
    ldfile = mpwork / "module.ld"
    ldfile.write_text(script)
    elf = mpwork / "module.elf"
    # siv_crypto.o first, as in the recovered shipped layout
    # (the section order in the script pins it regardless).
    run([gcc, "-T", str(ldfile), str(objs[1]), str(objs[0]),
         str(objs[2]), "-nostdlib", "-Wl,--build-id=none",
         "-o", str(elf)])
    raw = mpwork / "module.raw"
    objcopy = str(Path(gcc).parent / "arm-none-eabi-objcopy")
    run([objcopy, "-O", "binary", str(elf), str(raw)])
    content = raw.read_bytes()
    if len(content) > module_len:
        raise SystemExit("MagicPairing module exceeds its slot")
    return content + b"\xff" * (module_len - len(content)), elf


def _section_size(objdump, obj, section):
    for line in run([objdump, "-h", str(obj)]).splitlines():
        parts = line.split()
        if len(parts) >= 3 and parts[1] == section:
            return int(parts[2], 16)
    return 0


def _section_bytes(objcopy, obj, section, tmp):
    run([objcopy, "-O", "binary", f"--only-section={section}",
         str(obj), str(tmp)])
    return tmp.read_bytes()


def _locate_insn_line(src_path, section, off, span, work, tag):
    """Source line (1-based) of the instruction at section offset
    `off` in `section` of the assembly source `src_path`, located
    exactly: the file is compiled once with -g and the assembler's
    own debug line info (objdump -dl) maps each instruction back to
    its source line. The instruction must start exactly at `off`
    and the next instruction (or the section end) must sit exactly
    at off+span — anything else means the site does not fall on an
    instruction boundary of the host source and the build stops
    rather than guessing."""
    objdump = str(P.TC_BIN / "arm-none-eabi-objdump")
    obj = work / f"probe_{tag}.o"
    run([P.CC, *P.CPU_FLAGS, "-g", "-c", str(src_path), "-o", str(obj)])
    size = _section_size(objdump, obj, section)
    entries = []  # (offset, source line) per instruction in section
    in_sec, pending = False, None
    marker = re.compile(r"^(.*):(\d+)$")
    insn = re.compile(r"^\s+([0-9a-f]+):")
    for line in run([objdump, "-dl", str(obj)]).splitlines():
        if line.startswith("Disassembly of section "):
            in_sec = line.split("section ", 1)[1].rstrip(":") == section
            continue
        if not in_sec:
            continue
        m = marker.match(line)
        if m and m.group(1).endswith(src_path.name):
            pending = int(m.group(2))
            continue
        m = insn.match(line)
        if m and pending is not None:
            entries.append((int(m.group(1), 16), pending))
            pending = None
    entries.sort()
    for i, (o, ln) in enumerate(entries):
        if o == off:
            nxt = entries[i + 1][0] if i + 1 < len(entries) else size
            if nxt != off + span:
                raise SystemExit(
                    f"in-span site at {off:#x} in {section} spans "
                    f"{nxt - off} bytes in the host source, not "
                    f"{span}; cannot realise it as a source variant")
            return ln
    raise SystemExit(f"no instruction at offset {off:#x} in "
                     f"{section} of {src_path}")


def realise_in_span_sites(promoted, carve, work):
    """Realise branch/pointer sites that fall inside a promoted span.

    Most MagicPairing sites sit in residue and are placed as their
    own generated sections. A site can also fall inside a promoted
    function — the shipped v1.5.0 layout is ground truth here: in
    bt_l2cap_signal_handle (promoted, byte-PASS) the stock
    `bl ext_08281b3c` at 0x0827B5F0 is exactly the bytes ULTRA
    replaced with `bl mp_write_info_rsp_hi`, and that is the ONLY
    stock->ULTRA diff inside the function's span. A standalone
    section cannot overlap the host span in one link, so for such a
    site the build generates a hooked variant of the host source
    file: the same source with the site instruction replaced by the
    branch/pointer to the module symbol (a call-site edit in the
    containing function, produced mechanically from the stock
    source + targets.json). The variant is verified at build time:
    assembled, its hosted sections must be byte-identical to the
    stock source's sections outside the site ranges. Every other
    promoted entry from the same file is remapped to the variant
    (identical bytes for their sections, proven by the same check
    over the whole segment gate). Returns the realised carve
    entries; raises SystemExit on any shape it cannot express."""
    sites = [c for c in carve
             if c["cls"] in ("source-hook", "source-pointer")]
    if not sites:
        return []
    carve_ids = {id(c) for c in carve}
    hosts = [p for p in promoted if id(p) not in carve_ids]
    by_host = {}
    realised = []
    for c in sites:
        cs, ce = c["addr"], c["addr"] + c["span"]
        containing = [p for p in hosts
                      if p["addr"] <= cs and ce <= p["addr"] + p["span"]]
        partial = [p for p in hosts
                   if p["addr"] < ce and cs < p["addr"] + p["span"]
                   and all(p is not q for q in containing)]
        if partial:
            raise SystemExit(
                f"site {cs:#x} partially overlaps promoted span "
                f"{partial[0]['addr']:#x}+{partial[0]['span']}; the "
                "source build cannot express a split placement")
        if not containing:
            continue
        host = min(containing, key=lambda p: p["span"])
        by_host.setdefault(host["file"], []).append((host, c))
        realised.append(c)
    if not realised:
        return []
    objdump = str(P.TC_BIN / "arm-none-eabi-objdump")
    by_file = {}
    for rel, pairs in by_host.items():
        by_file.setdefault(rel, []).extend(pairs)
    for rel, pairs in by_file.items():
        src_path = (SRC / rel).resolve()
        if src_path.suffix != ".S":
            raise SystemExit(
                f"in-span site host {rel} is not an assembly "
                "source; the hooked-variant mechanism does not "
                "apply (promote/edit the C source instead)")
        lines = src_path.read_text().splitlines()
        tag = re.sub(r"[^A-Za-z0-9]+", "_", rel)
        # Verify every hosted section against the stock source
        # BEFORE editing: record stock section bytes per host.
        stock_obj = work / f"hooked_{tag}.stock.o"
        run([P.CC, *P.CPU_FLAGS, "-I", str(work), "-c",
             str(src_path), "-o", str(stock_obj)])
        stock_secs = {}
        for host, _c in pairs:
            stock_secs[host["section"]] = _section_bytes(
                P.OBJCOPY, stock_obj, host["section"],
                work / f"hooked_{tag}.stock.bin")
        for host, c in sorted(pairs, key=lambda hc: hc[1]["addr"]):
            ln = _locate_insn_line(src_path, host["section"],
                                   c["addr"] - host["addr"], c["span"],
                                   work, tag)
            orig = lines[ln - 1]
            indent = orig[:len(orig) - len(orig.lstrip())]
            if c["cls"] == "source-hook":
                insn = f"{'bl' if c['is_bl'] else 'b.w'} {c['sym']}"
            else:
                insn = f".word {c['sym']}"
            lines[ln - 1] = (
                f"{indent}{insn}    @ in-span site {c['addr']:#x}: "
                f"stock instruction replaced in the ultra150 "
                f"variant (targets.json); stock form: "
                f"{orig.strip()}")
            c["host_section"] = host["section"]
            c["host_addr"] = host["addr"]
        variant = work / f"hooked_{tag}.S"
        variant.write_text("\n".join(lines) + "\n")
        var_obj = work / f"hooked_{tag}.var.o"
        run([P.CC, *P.CPU_FLAGS, "-I", str(work), "-c",
             str(variant), "-o", str(var_obj)])
        for host, _c in pairs:
            vb = _section_bytes(P.OBJCOPY, var_obj, host["section"],
                                work / f"hooked_{tag}.var.bin")
            ob = stock_secs[host["section"]]
            if len(vb) != len(ob):
                raise SystemExit(
                    f"hooked variant of {rel} changed the size of "
                    f"{host['section']} ({len(ob)} -> {len(vb)})")
            allowed = set()
            for h2, c2 in pairs:
                if h2["section"] == host["section"]:
                    o = c2["addr"] - h2["addr"]
                    allowed.update(range(o, o + c2["span"]))
            bad = [i for i in range(len(ob))
                   if ob[i] != vb[i] and i not in allowed]
            if bad:
                raise SystemExit(
                    f"hooked variant of {rel} differs from the "
                    f"stock source outside the site ranges in "
                    f"{host['section']} (first at +{bad[0]:#x})")
        for p in promoted:
            if p["file"] == rel:
                p["file"] = str(variant)
    return realised


def promoted_865():
    """(addr, span, source_rel, section) for ledger byte-PASS rows."""
    manifest = json.loads((SRC / "modules.json").read_text())["functions"]
    # The ledger is an address-keyed mapping at top level (the DP-era
    # shape); its rows carry byte_compare/tier under the manifest keys.
    ledger = json.loads(P.LEDGER.read_text())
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


def build_fp_module(model, tcfg, link_order, module_len, fpwork):
    """Compile the Fast Pair module from its C sources
    (src/fastpair/) and link it standalone at its carve slot.
    Returns (padded module bytes, module ELF path, identity mode).
    Placement data is src/fastpair/targets.json (Task JZ gate 4).
    The identity (plan 5.3) comes from a gitignored identity file
    - FASTPAIR_IDENTITY_FILE, else
    ~/workspace/airreps/work/fastpair-identity.env - with
    FP_MODEL_ID=0x...... and FP_ANTISPOOF_PRIVKEY_HEX=<64 hex>;
    when it is absent or invalid the module builds WITHOUT an
    identity (identity mode "none") and no key material is
    generated. The mode is reported, never the values."""
    gcc15 = (Path.home() / "workspace/airreps/mp-build/toolchains"
             / "gcc15/bin/arm-none-eabi-gcc")
    gcc = os.environ.get("MP_GCC") or (str(gcc15) if gcc15.exists()
                                       else "arm-none-eabi-gcc")
    fp_src = SRC / "fastpair"
    cflags = ["-mcpu=cortex-m4", "-mthumb", "-Os", "-fno-builtin",
              "-ffreestanding", "-ffunction-sections",
              "-fdata-sections", "-Wall", f"-D{tcfg['define']}",
              f"-I{SRC / 'include'}", f"-I{fp_src}"]
    identity_mode = "none"
    idfile = Path(os.environ.get(
        "FASTPAIR_IDENTITY_FILE",
        str(Path.home() / "workspace/airreps/work"
            / "fastpair-identity.env")))
    if idfile.exists():
        kv = {}
        for line in idfile.read_text().splitlines():
            line = line.strip()
            if line and not line.startswith("#") and "=" in line:
                k, v = line.split("=", 1)
                kv[k.strip()] = v.strip()
        try:
            model_id = int(kv["FP_MODEL_ID"], 0)
            key = bytes.fromhex(kv["FP_ANTISPOOF_PRIVKEY_HEX"])
            if not (0 <= model_id <= 0xFFFFFF) or len(key) != 32 \
                    or not any(key):
                raise ValueError("identity values out of range")
        except (KeyError, ValueError):
            raise SystemExit(
                "fastpair identity file is present but invalid; "
                "refusing to build an identity from it (delete it "
                "to build without an identity)")
        gen = fpwork / "fastpair_identity_generated.h"
        gen.write_text(
            "/* generated by build_segment.py --fast-pair from a "
            "gitignored identity file; never commit */\n"
            "#include <stdint.h>\n"
            "#define FP_IDENTITY_PROVISIONED 1\n"
            f"#define FP_MODEL_ID_VALUE {model_id:#x}u\n"
            "static const uint8_t fp_antispoof_privkey[32] = {"
            + ", ".join(str(b) for b in key) + "};\n")
        cflags += ["-include", str(gen)]
        identity_mode = "provisioned"
    objs = []
    for name in ("fastpair.c", "fastpair_crypto.c"):
        obj = fpwork / (name + ".o")
        run([gcc, *cflags, "-c", str(fp_src / name), "-o", str(obj)])
        objs.append(obj)
    order = "\n        ".join(f"*({s})" for s in link_order)
    base = tcfg["module_base"]
    script = (f"MEMORY {{ FP_FLASH (rx) : ORIGIN = {base:#x}, "
              f"LENGTH = {module_len:#x} }}\nSECTIONS {{\n"
              f"    .text {base:#x} : {{\n        {order}\n"
              "        *(.rodata*)\n        . = ALIGN(4);\n"
              "    } > FP_FLASH\n"
              # Module state (.bss) is linked inside the slot for
              # the Phase 1 harness. Phase 2 disposition
              # (RESULTS-KX item 4): this is NOT a production
              # home - the slot is flash (XIP), so .bss at a flash
              # VMA is not writable RAM on hardware; the harness
              # masks the defect because it maps the slot
              # writable. The decided production home is a
              # fw_malloc block allocated by fp_init and
              # re-discovered through a stock node, the
              # MagicPairing pattern; the wiring is blocked on
              # one named proof (the adv-set context's write
              # footprint across the GAP message handlers, which
              # is where the rediscovery anchor would live).
              # P3 must not ship a package until the home lands.
              "    .bss (NOLOAD) : { *(.bss) *(.bss.*) *(.data) "
              "*(.data.*) } > FP_FLASH\n"
              "    /DISCARD/ : { *(.ARM.exidx*) *(.ARM.attributes*) "
              "*(.comment*) *(.note*) }\n}\n")
    ldfile = fpwork / "module.ld"
    ldfile.write_text(script)
    elf = fpwork / "module.elf"
    run([gcc, "-T", str(ldfile), str(objs[0]), str(objs[1]),
         "-nostdlib", "-Wl,--build-id=none", "-o", str(elf)])
    raw = fpwork / "module.raw"
    objcopy = str(Path(gcc).parent / "arm-none-eabi-objcopy")
    run([objcopy, "-O", "binary", str(elf), str(raw)])
    content = raw.read_bytes()
    if len(content) > module_len:
        raise SystemExit("Fast Pair module exceeds its slot")
    return content + b"\xff" * (module_len - len(content)), elf, \
        identity_mode, len(content)


# ---- Rust ports (Task JC2, opt-in --rust-ports) -----------------------
# A ported record enters this build only through the ledger: its
# c_conversion.source names a .rs file. The object is compiled with
# the IR pipeline's recorded rustc config (RESULTS-IR §1) and audited
# before placement; nothing here runs unless --rust-ports is passed.
RUSTC = str(Path.home() / ".cargo" / "bin" / "rustc")
CARGO = str(Path.home() / ".cargo" / "bin" / "cargo")
RUST_OPT_MAP = {"-Os": "s", "-O2": "2", "-O1": "1", "-O0": "0", "-Oz": "z"}
# z only: LLVM's machine outliner emits OUTLINED_FUNCTION_* symbols the build audit refuses; inert where nothing was outlined (MT-C byte-identity proof, RESULTS-MT2).
RUST_Z_NO_OUTLINER = ["-C", "llvm-args=-enable-machine-outliner=never"]

# ---- Task JV4 per-record recipes (--jv4-recipes, default OFF) -------
# recipes.json: {"0xADDR": {"rs": "json"|"o3"|"standing", ...}}.
# Absent flag = JV4_RECIPES None = every record standing, byte-for-
# byte the pre-JV4 build. "o3" replaces the record's standing
# opt-level with 3. "json" is NY's custom-target route: the
# committed target JSON (decomp/tools/jv4/jv4-eabi[hf].json,
# "frame-pointer": "may-omit", otherwise the built-in thumbv7em
# spec) with core/compiler_builtins from a -Z build-std sysroot
# built once per build work dir (see _jv4_json_sysroot), invoked
# exactly as NY's driver hook did: RUSTC_BOOTSTRAP=1, -Z
# unstable-options, --extern core/compiler_builtins, -L dependency.
JV4_RECIPES = None


def _jv4_rs_recipe(addr):
    if not JV4_RECIPES:
        return "standing"
    row = JV4_RECIPES.get(f"{addr:#010x}") or {}
    return row.get("rs") or "standing"


def _jv4_json_sysroot(work, kind):
    """Build-std sysroot for one target kind ("jv4-eabi" /
    "jv4-eabihf") under the build work dir; core compiles once
    per kind per work dir and is shared by every json record."""
    import glob as _glob
    root = work / "jv4-json-sysroot"
    deps = root / f"{kind}-deps"
    if _glob.glob(str(deps / "libcore-*.rlib")):
        return root
    root.mkdir(parents=True, exist_ok=True)
    deps.mkdir(parents=True, exist_ok=True)
    shutil.copy(HERE / "jv4" / f"{kind}.json", root / f"{kind}.json")
    proj = root / "proj"
    (proj / "src").mkdir(parents=True, exist_ok=True)
    (proj / "Cargo.toml").write_text(
        '[package]\nname = "nycore"\nversion = "0.1.0"\n'
        'edition = "2021"\n\n[lib]\nname = "nycore"\n'
        'path = "src/lib.rs"\n\n[profile.release]\n'
        'opt-level = "s"\npanic = "abort"\ncodegen-units = 1\n'
        'debug = false\nlto = false\noverflow-checks = false\n')
    (proj / "src" / "lib.rs").write_text(
        "#![no_std]\npub fn dummy(x: u32) -> u32 "
        "{ x.wrapping_add(1) }\n")
    env = dict(os.environ)
    env["RUSTC_BOOTSTRAP"] = "1"
    env["RUSTFLAGS"] = "-C target-cpu=cortex-m4"
    r = subprocess.run(
        [CARGO, "build", "--release", "-Z",
         "build-std=core,compiler_builtins", "-Z",
         "json-target-spec", "--target", str(root / f"{kind}.json"),
         "--target-dir", str(proj / "target")],
        capture_output=True, text=True, cwd=proj, env=env)
    if r.returncode != 0:
        raise SystemExit(
            f"JV4 json sysroot build failed for {kind}: "
            f"{(r.stderr or '')[-400:]}")
    for crate in ("core", "compiler_builtins"):
        hits = _glob.glob(str(
            proj / "target" / kind / "release" / "build" / crate
            / "*" / "out" / f"lib{crate}-*.rlib"))
        if not hits:
            raise SystemExit(
                f"JV4 json sysroot: lib{crate} rlib missing "
                f"for {kind}")
        shutil.copy(hits[0], deps / Path(hits[0]).name)
    return root


def _jv4_env(addr):
    """RUSTC_BOOTSTRAP=1 only for json-recipe compiles (the
    -Z flags need it); None = inherit the ambient env exactly."""
    if _jv4_rs_recipe(addr) == "json":
        return dict(os.environ, RUSTC_BOOTSTRAP="1")
    return None


def _jv4_rs_cmd(cmd, addr, target, src_text, work):
    """Apply the record's JV4 rs recipe to a standing rustc
    command (which must not yet carry the source/-o tail).
    standing = cmd untouched. o3 is applied by the caller via
    the effective opt (see rust_port_entries). json rewrites
    the target to the committed JSON + build-std externs, NY's
    exact invocation shape."""
    if _jv4_rs_recipe(addr) != "json":
        return cmd
    import glob as _glob
    kind = ("jv4-eabihf" if re.search(r"\bf32\b|\bf64\b", src_text)
            else "jv4-eabi")
    root = _jv4_json_sysroot(work, kind)
    deps = root / f"{kind}-deps"
    core = _glob.glob(str(deps / "libcore-*.rlib"))
    builtins = _glob.glob(str(deps / "libcompiler_builtins-*.rlib"))
    if not core or not builtins:
        raise SystemExit(f"JV4 json sysroot incomplete for {kind}")
    cmd = [cmd[0], "-Z", "unstable-options"] + cmd[1:]
    cmd[cmd.index("--target") + 1] = str(root / f"{kind}.json")
    cmd += ["--extern", f"core={core[0]}",
            "--extern", f"compiler_builtins={builtins[0]}",
            "-L", f"dependency={deps}"]
    return cmd


# ---- contained-entry guard helpers (Task LW) ------------------------
# LO convicted five placed Rust records of a placement-mechanics
# defect guard A cannot see: the port's audited span straddles an
# independent census function (a residue entry with its own ledger
# conversion), and placement overwrites the contained function's
# head bytes. The contained-entry guard refuses such a port BY
# NAME unless the contained entry is provably reachable only from
# inside the span. Reference sites are found in the STOCK segment
# image two ways: 4-byte-aligned literal/pointer words equal to
# the entry address or its Thumb form, and direct-branch sites
# from a linear Thumb decode (hand-rolled — no capstone in this
# environment). Fail-closed: a contained entry is admissible only
# on positive evidence (at least one site, every site inside the
# span); no findable sites refuses, as does any outside site.
#
# Task MS-F extension: the victim set is EVERY census entry
# strictly inside the audited span, of any form — converted,
# asm/STAY, or no ledger row at all. MS-D singleton-convicted
# 0x081d6a90, whose span overwrites two independent UNCONVERTED
# stock functions (0x081d6b08, 0x081d6b70) the converted-only
# victim set could not see. The discriminator stays entry
# independence (reference sites), never span size: alternate
# entries whose sites are all internal remain admissible.
# Task OZ-P30 extension (Task PH Item 2): Rust candidates are
# victims too. Guard A covers only Rust entries ATTEMPTED in
# this build (rentries); a Rust candidate refused by name
# upstream (allowlist/subset) never enters rentries, so the
# old exclusion left it protected by neither guard — JV4 v7
# shipped three such corruptions (0x0828f5bc, 0x08263814,
# 0x082aeb40). Attempted candidates are already refused by
# guard A before this guard runs on the accepted set, so
# including all Rust candidates here only adds the
# non-attempted ones: the two guards' victim sets now union
# to every census entry.

def _sext(v, bits):
    return v - (1 << bits) if v & (1 << (bits - 1)) else v


def thumb_branch_target(hws, i, base):
    """Target address of the direct branch at halfword index i of
    the segment image hws (little-endian halfwords; base is the
    image's load address), else None. Forms: B T1/T2, CBZ/CBNZ,
    BL, B.W T3/T4, BLX (immediate forms only). Validated against
    arm-none-eabi-objdump over the whole S865 stock image:
    120,173 decoded branch sites, 0 disagreements (RESULTS-LW).
    """
    hw = hws[i]
    pc = base + 2 * i
    if hw >> 12 == 0xD:  # B T1 (cond<0xE); 0xE UDF, 0xF SVC
        if (hw >> 8) & 0xF < 0xE:
            return pc + 4 + (_sext(hw & 0xFF, 8) << 1)
        return None
    if hw & 0xF800 == 0xE000:  # B T2
        return pc + 4 + (_sext(hw & 0x7FF, 11) << 1)
    if hw & 0xF500 == 0xB100:  # CBZ / CBNZ
        imm6 = (((hw >> 9) & 1) << 5) | ((hw >> 3) & 0x1F)
        return pc + 4 + (imm6 << 1)
    if (hw >> 11) >= 0x1D and i + 1 < len(hws):  # 32-bit forms
        hw2 = hws[i + 1]
        if hw & 0xF800 != 0xF000:
            return None
        s = (hw >> 10) & 1
        j1 = (hw2 >> 13) & 1
        j2 = (hw2 >> 11) & 1
        i1 = 1 - (j1 ^ s)
        i2 = 1 - (j2 ^ s)
        if hw2 & 0xD000 == 0xD000:  # BL
            imm = (s << 24) | (i1 << 23) | (i2 << 22) \
                | ((hw & 0x3FF) << 12) | ((hw2 & 0x7FF) << 1)
            return pc + 4 + _sext(imm, 25)
        if hw2 & 0xD000 == 0xC000:  # BLX (immediate)
            imm = (s << 24) | (i1 << 23) | (i2 << 22) \
                | ((hw & 0x3FF) << 12) | ((hw2 & 0x7FE) << 1)
            return ((pc + 4) & ~3) + _sext(imm, 25)
        if hw2 & 0xC000 == 0x8000:  # B.W: hw2 bit12 splits T4/T3
            if hw2 & 0x1000:  # T4 (imm10 form, inverted J bits)
                imm = (s << 24) | (i1 << 23) | (i2 << 22) \
                    | ((hw & 0x3FF) << 12) | ((hw2 & 0x7FF) << 1)
                return pc + 4 + _sext(imm, 25)
            if (hw >> 6) & 0xF < 0xE:  # T3 (imm6 form, raw J2:J1)
                imm = (s << 20) | (j2 << 19) | (j1 << 18) \
                    | ((hw & 0x3F) << 12) | ((hw2 & 0x7FF) << 1)
                return pc + 4 + _sext(imm, 21)
    return None


def reference_site_index(seg, base):
    """(word_sites, branch_sites) over the stock segment image:
    dicts mapping a target address to the sorted list of site
    addresses that reference it. Word sites are 4-byte-aligned
    words equal to the target or its Thumb form (target | 1);
    branch sites come from the linear Thumb decode."""
    words = {}
    for off in range(0, len(seg) - 3, 4):
        v = int.from_bytes(seg[off:off + 4], "little")
        words.setdefault(v, []).append(base + off)
    hws = struct.unpack(f"<{len(seg) // 2}H",
                        seg[:len(seg) // 2 * 2])
    branches = {}
    i, n = 0, len(hws)
    while i < n:
        t = thumb_branch_target(hws, i, base)
        if t is not None:
            branches.setdefault(t, []).append(base + 2 * i)
        i += 2 if (hws[i] >> 11) >= 0x1D else 1
    return words, branches


def contained_entry_violations(entries, census, ledger, seg, base):
    """Inadmissible (entry, victim) pairs for the contained-entry
    guard. A victim is ANY census entry strictly inside an
    accepted Rust entry's audited span (Task MS-F: any form —
    converted, asm/STAY, or no ledger row; the converted-only
    set missed MS-D's unconverted victims; Task OZ-P30: Rust
    candidates included — guard A covers only the attempted
    ones, so excluding all Rust candidates left the
    non-attempted ones unprotected, Task PH Item 2). A victim is
    admissible only if at least one reference site exists in the
    stock image and every site lies inside the span. Returns a
    list of {"addr", "victim", "sites", "outside"} dicts (int
    addresses; sites/outside are sorted site-address lists)."""
    census_addrs = sorted(census)
    pairs = []
    for e in entries:
        espan = e.get("audited_span") or e["span"]
        lo, hi = e["addr"], e["addr"] + espan
        for v in census_addrs:
            if not lo < v < hi:
                continue
            pairs.append((e, v, lo, hi))
    if not pairs:
        return []
    words, branches = reference_site_index(seg, base)
    out = []
    for e, v, lo, hi in pairs:
        sites = sorted(words.get(v, []) + words.get(v | 1, [])
                       + branches.get(v, []))
        outside = [s for s in sites if not lo <= s < hi]
        if not sites or outside:
            out.append({"addr": e["addr"], "victim": v,
                        "sites": sites, "outside": outside})
    return out


def standing_placement_refusal(row):
    """True iff a ledger row carries a standing placement refusal
    block (Task MS-F). Every recovery route (TRUNCATE today; any
    future route must pass through this check) refuses such a
    record outright: MS-A's TRUNCATE recovery re-placed the
    LO-convicted 0x08339684 and MS-D convicted it again by
    singleton — a standing refusal is a placement fact no
    recovery may silently override."""
    return ((row or {}).get("placement") or {}).get("status") \
        == "refused"


def truncate_proof(obj, entry, addr, G, work):
    """Task MS-A TRUNCATE proof for a contained-entry-refused port.

    Placing only [entry, entry+G) and leaving stock bytes from G on
    is sound only if the port's tail past G is provably dead: G is
    an instruction boundary, no fallthrough reaches G, no branch
    from the head targets [G, S), no head literal-load targets
    >= G, no head literal word holds an address inside (G, S),
    and no relocation site sits at >= G. Task MS-F: the compiled
    section must also contain no TBB/TBH — computed dispatch into
    the tail cannot be enumerated by the branch-target analysis
    (0x08339684's tail is TBB-reachable; MS-D convicted its
    truncated placement by singleton). Fail-closed: any doubt
    returns None. On success returns the proof dict recorded in
    the build report."""
    objdump = str(P.TC_BIN / "arm-none-eabi-objdump")
    objcopy = str(P.TC_BIN / "arm-none-eabi-objcopy")
    tmp = Path(work) / f"trunc_{addr:08x}.bin"
    r = subprocess.run([objcopy, f"--dump-section=.text.{entry}={tmp}",
                        str(obj)], capture_output=True, text=True)
    if r.returncode != 0 or not tmp.exists():
        return None
    data = tmp.read_bytes()
    S = len(data)
    if not 0 < G < S:
        return None
    d = run([objdump, "-d", str(obj)])
    insns = []
    for line in d.splitlines():
        m = re.match(r"\s*([0-9a-f]+):\t((?:[0-9a-f]{4,8} )+)\t"
                     r"(\S+)\s*(.*?)\s*$", line)
        if not m:
            continue
        off = int(m.group(1), 16)
        size = len(m.group(2).replace(" ", "")) // 2
        mn, ops = m.group(3).lower(), m.group(4)
        tgt = None
        tm = re.match(r"([0-9a-f]+)\s*<", ops)
        if tm and mn[0] in "bc" and not ops.startswith("0 <"):
            tgt = int(tm.group(1), 16)
        lit = None
        if "[pc," in ops:
            cm = re.search(r";\s*\(?([0-9a-f]+)", line)
            if cm:
                lit = int(cm.group(1), 16)
            else:
                im = re.search(r"\[pc, #(-?\d+)\]", ops)
                if im:
                    lit = ((off + 4) & ~3) + int(im.group(1))
        insns.append((off, size, mn, ops, tgt, lit))

    def uncond(mn, ops):
        return (mn in ("b", "b.w", "bx", "tbb", "tbh")
                or (mn == "pop" and "pc" in ops)
                or (mn.startswith("ldmia") and "pc" in ops)
                or (mn == "mov" and ops.strip().startswith("pc"))
                or (mn == "ldr" and ops.strip().startswith("pc")))

    if any(mn in ("tbb", "tbh") for _, _, mn, _, _, _ in insns):
        return None  # computed dispatch: tail reachability unprovable
    boundary = any(o == G for o, *_ in insns)
    if not boundary:
        return None
    for o, s, mn, ops, tgt, lit in insns:
        if o + s == G and not uncond(mn, ops):
            return None  # fallthrough into G: tail is live head code
        if o < G and tgt is not None and G <= tgt < S:
            return None
        if o < G and lit is not None and lit >= G:
            return None
    for off in range(0, G - 3, 2):
        v = int.from_bytes(data[off:off + 4], "little")
        if addr + G < v < addr + S:
            return None
    rel = run([objdump, "-r", str(obj)])
    cur = None
    for line in rel.splitlines():
        mm = re.match(r"RELOCATION RECORDS FOR \[(.+)\]:", line)
        if mm:
            cur = mm.group(1)
            continue
        mm = re.match(r"([0-9a-f]{8}) ", line)
        if mm and cur == f".text.{entry}" and int(mm.group(1), 16) >= G:
            return None
    return {"addr": hex(addr), "audited_span": S, "placed_span": G,
            "victim": hex(addr + G),
            "proof": "objdump-verified: G is an instruction "
                     "boundary; no fallthrough into G; no head "
                     "branch target in [G,S); no head literal-load "
                     "target >= G; no head literal word into "
                     "(G,S); no relocation site >= G; no TBB/TBH "
                     "in the compiled section"}


def rust_port_entries(work, subset=None, allowlist=None):
    """(entries, placed, refused) for ledger Rust-sourced records.

    Task MS-D (additive, LO precedent): when subset is not None,
    only the named addresses are attempted; every other
    Rust-sourced record is refused BY NAME with the subset
    reason, before any compile. Default (None) is unchanged.

    Task JV4 (additive): when allowlist is not None, the same
    by-name refusal applies with the JV4 reason — the v7
    generation places exactly its cleared in-span set, and a
    record outside it is not attempted even if a guard would
    admit it. Default (None) is unchanged.

    Audit, per candidate object: exactly one defined text symbol;
    every undefined symbol in an address-binding shape the segment
    link resolves (ext_<addr> / fn_<addr> / *__<addr>); and no
    allocated section besides .text.<entry> — a .bss static or a
    .rodata constant has no home in a flash segment image. A record
    that fails any leg is refused BY NAME in the report, never
    silently built from another source.
    """
    ledger = json.loads(P.LEDGER.read_text())
    census = {f["address"]: f
              for f in json.loads(P.CENSUS.read_text())["functions"]}
    module_keys = set(json.loads(
        (SRC / "modules.json").read_text())["functions"].keys())
    objdump = str(P.TC_BIN / "arm-none-eabi-objdump")
    entries, placed, refused = [], [], []
    for key, row in sorted(ledger.items()):
        cc = row.get("c_conversion") or {}
        rel = cc.get("source") or ""
        if not rel.endswith(".rs"):
            continue
        addr = int(key, 16)
        if subset is not None and addr not in subset:
            refused.append({"addr": key, "reason":
                            "excluded by --rust-subset selection "
                            "(Task MS-D bisection)"})
            continue
        if allowlist is not None and addr not in allowlist:
            refused.append({"addr": key, "reason":
                            "not in the Task JV4 cleared in-span "
                            "set (--rust-allowlist): no validated "
                            "in-span placement for this generation"})
            continue
        # Task JV3: boot-convicted placements are refused BY NAME
        # here — no build guard catches them (their overshoot
        # region holds no census entry), so the boot evidence is
        # the refusal. The ledger row carries the standing
        # placement refusal with the full record.
        if addr == 0x081CBF6C:
            refused.append({"addr": key, "reason":
                            "standing placement refusal (Task JV3 "
                            "boot conviction: audited span 80 B vs "
                            "30 B census span overshoots into "
                            "unguarded residue; placed set faults "
                            "the boot at 4,736,827 instructions, "
                            "singleton revert boots clean)"})
            continue
        src = DECOMP / rel
        if not src.exists():
            refused.append({"addr": key,
                            "reason": "source missing on disk"})
            continue
        if addr not in census:
            refused.append({"addr": key, "reason": "not in census"})
            continue
        if cc.get("byte_compare") == "PASS" and key in module_keys:
            # Already placed from its C form by the standing rule;
            # per-record source selection is future work, and the
            # displacement guards assume a refused Rust entry drops
            # out entirely rather than reverting to a C entry.
            refused.append({"addr": key, "reason":
                            "byte-PASS placed from C; Rust form not "
                            "selected (per-record source selection "
                            "is future work)"})
            continue
        text = src.read_text(errors="ignore")
        target = ("thumbv7em-none-eabihf"
                  if re.search(r"\bf32\b|\bf64\b", text)
                  else "thumbv7em-none-eabi")
        cfg = cc.get("probe_semantic_build") or "gcc13@-Os"
        opt = RUST_OPT_MAP[cfg.split("@")[-1]] if "@" in cfg else "s"
        if _jv4_rs_recipe(addr) == "o3":
            opt = "3"
        obj = work / "obj" / (re.sub(r"[^A-Za-z0-9]+", "_", rel) + ".o")
        cmd = [RUSTC, "--edition", "2021", "--crate-type", "lib",
               "--emit", "obj", "--target", target,
               "-C", f"opt-level={opt}", "-C", "codegen-units=1",
               "-C", "panic=abort", "-C", "overflow-checks=off",
               "-C", "debuginfo=0", "-C", "target-cpu=cortex-m4"]
        if opt == "z":
            cmd += RUST_Z_NO_OUTLINER
        cmd = _jv4_rs_cmd(cmd, addr, target, text, work)
        cmd += [str(src), "-o", str(obj)]
        r = subprocess.run(cmd, capture_output=True, text=True,
                           env=_jv4_env(addr))
        if r.returncode != 0:
            refused.append({"addr": key, "reason": "rustc failed: " +
                            (r.stderr.strip().splitlines() or [""])[-1][:160]})
            continue
        # rustc/LLVM emits ARM EHABI unwind tables (.ARM.exidx /
        # .ARM.extab) for every function; the C contract of this
        # build has none (GCC emits none under the tree's flags, and
        # nothing in the image unwinds). Strip them, as embedded
        # Rust linker scripts discard them, so the audit below sees
        # the object's true flash content.
        for line in run([objdump, "-h", str(obj)]).splitlines():
            p = line.split()
            if len(p) >= 3 and (p[1].startswith(".ARM.exidx")
                                or p[1].startswith(".ARM.extab")):
                run([P.OBJCOPY, f"--remove-section={p[1]}", str(obj)])
        defined, undef = [], set()
        for line in run([P.NM, str(obj)]).splitlines():
            parts = line.split()
            if len(parts) == 2 and parts[0] == "U":
                undef.add(parts[1])
            elif len(parts) == 3 and parts[1] in "Tt":
                defined.append(parts[2])
        if len(defined) != 1:
            refused.append({"addr": key, "reason":
                            f"{len(defined)} defined text symbols"})
            continue
        entry = defined[0]
        # rustc gives the entry section 4-byte alignment; the C
        # contract is 2 (GCC Thumb sections), and ld grows a
        # 4-aligned section placed at a 2-mod-4 VMA into the
        # following residue chunk. Force alignment 2, the same
        # normalisation the IR adapter applies (fw_opt_driver_rs).
        run([P.OBJCOPY, "--set-section-alignment",
             f".text.{entry}=2", str(obj)])
        bad = sorted(s for s in undef
                     if not re.fullmatch(r"(?:ext|fn)_[0-9a-f]{8}", s)
                     and not re.fullmatch(r".*__[0-9a-f]{8}", s))
        if bad:
            refused.append({"addr": key, "reason":
                            f"undefined not address bindings: {bad}"})
            continue
        extra = []
        text_size = None
        for line in run([objdump, "-h", str(obj)]).splitlines():
            p = line.split()
            if len(p) >= 3 and p[1].startswith("."):
                try:
                    size = int(p[2], 16)
                except ValueError:
                    continue
                if p[1] == f".text.{entry}":
                    text_size = size
                if size and p[1] != f".text.{entry}" \
                        and p[1] not in (".comment", ".ARM.attributes",
                                         ".symtab", ".strtab",
                                         ".shstrtab") \
                        and not p[1].startswith((".debug", ".note")):
                    extra.append(p[1])
        if extra:
            refused.append({"addr": key, "reason":
                            f"allocated sections besides "
                            f".text.{entry}: {extra}"})
            continue
        entries.append({"addr": addr, "span": census[addr]["size"],
                        "census_span": census[addr]["size"],
                        "audited_span": text_size,
                        "file": rel, "section": f".text.{entry}",
                        "cls": "source-rust", "rust": True,
                        "obj": str(obj), "entry": entry})
        placed.append({"addr": key, "entry": entry, "source": rel,
                       "config": cfg})
    return entries, placed, refused


def oa_rescue_entries(work, records):
    """Task OA: compile entry-thunk rescue ports and lay them
    out at their cave addresses. records: [{"entry", "cave",
    "cave_len"}] (hex strings + int). Per record the audit is
    rust_port_entries' own, widened by exactly the OA route's
    one new allowance: allocated sections are the entry's
    .text plus any .rodata* (constants have a flash home —
    the cave; .bss/.data have none and still refuse). A
    standing placement refusal (Task MS-F) refuses outright,
    as on every route. Layout: .text at the cave, each
    .rodata section immediately after at its own alignment;
    the whole layout must fit cave_len. Returns (entries,
    placed, refused): entries are promoted-set rows — the
    text/rodata rows at the cave (cls source-rust) and a
    4-byte thunk row at the stock entry (cls source-oa-thunk,
    an assembler section holding a B.W to the port's entry
    symbol, the MagicPairing hook precedent)."""
    ledger = json.loads(P.LEDGER.read_text())
    census = {f["address"]: f
              for f in json.loads(P.CENSUS.read_text())["functions"]}
    objdump = str(P.TC_BIN / "arm-none-eabi-objdump")
    entries, placed, refused = [], [], []
    for rec in records:
        addr = int(rec["entry"], 16)
        cave = int(rec["cave"], 16)
        cave_len = int(rec["cave_len"])
        key = f"{addr:#010x}"
        row = ledger.get(key) or {}
        if standing_placement_refusal(row):
            refused.append({"addr": key, "reason":
                            "standing placement refusal on the "
                            "ledger row (Task MS-F)"})
            continue
        cc = row.get("c_conversion") or {}
        rel = cc.get("source") or ""
        if not rel.endswith(".rs"):
            refused.append({"addr": key, "reason":
                            "not a Rust-sourced record"})
            continue
        src = DECOMP / rel
        if not src.exists():
            refused.append({"addr": key,
                            "reason": "source missing on disk"})
            continue
        if addr not in census:
            refused.append({"addr": key, "reason": "not in census"})
            continue
        text_src = src.read_text(errors="ignore")
        target = ("thumbv7em-none-eabihf"
                  if re.search(r"\bf32\b|\bf64\b", text_src)
                  else "thumbv7em-none-eabi")
        cfg = cc.get("probe_semantic_build") or "gcc13@-Os"
        opt = RUST_OPT_MAP[cfg.split("@")[-1]] if "@" in cfg else "s"
        if _jv4_rs_recipe(addr) == "o3":
            opt = "3"
        obj = work / "obj" / (re.sub(r"[^A-Za-z0-9]+", "_", rel)
                              + ".oa.o")
        cmd = [RUSTC, "--edition", "2021", "--crate-type", "lib",
               "--emit", "obj", "--target", target,
               "-C", f"opt-level={opt}", "-C", "codegen-units=1",
               "-C", "panic=abort", "-C", "overflow-checks=off",
               "-C", "debuginfo=0", "-C", "target-cpu=cortex-m4"]
        if opt == "z":
            cmd += RUST_Z_NO_OUTLINER
        cmd = _jv4_rs_cmd(cmd, addr, target, text_src, work)
        cmd += [str(src), "-o", str(obj)]
        r = subprocess.run(cmd, capture_output=True, text=True,
                           env=_jv4_env(addr))
        if r.returncode != 0:
            refused.append({"addr": key, "reason": "rustc failed: " +
                            (r.stderr.strip().splitlines()
                             or [""])[-1][:160]})
            continue
        for line in run([objdump, "-h", str(obj)]).splitlines():
            p = line.split()
            if len(p) >= 3 and (p[1].startswith(".ARM.exidx")
                                or p[1].startswith(".ARM.extab")):
                run([P.OBJCOPY, f"--remove-section={p[1]}", str(obj)])
        defined, undef = [], set()
        for line in run([P.NM, str(obj)]).splitlines():
            parts = line.split()
            if len(parts) == 2 and parts[0] == "U":
                undef.add(parts[1])
            elif len(parts) == 3 and parts[1] in "Tt":
                defined.append(parts[2])
        if len(defined) != 1:
            refused.append({"addr": key, "reason":
                            f"{len(defined)} defined text symbols"})
            continue
        entry = defined[0]
        run([P.OBJCOPY, "--set-section-alignment",
             f".text.{entry}=2", str(obj)])
        bad = sorted(s for s in undef
                     if not re.fullmatch(r"(?:ext|fn)_[0-9a-f]{8}", s)
                     and not re.fullmatch(r".*__[0-9a-f]{8}", s))
        if bad:
            refused.append({"addr": key, "reason":
                            f"undefined not address bindings: {bad}"})
            continue
        text_size = None
        rodata = []
        extra = []
        for line in run([objdump, "-h", str(obj)]).splitlines():
            p = line.split()
            if len(p) >= 7 and p[1].startswith("."):
                try:
                    size = int(p[2], 16)
                    algn = int(p[6].split("**")[1])
                except (ValueError, IndexError):
                    continue
                if not size:
                    continue
                if p[1] == f".text.{entry}":
                    text_size = size
                elif p[1].startswith(".rodata"):
                    rodata.append((p[1], size, algn))
                elif p[1] in (".comment", ".ARM.attributes",
                              ".symtab", ".strtab", ".shstrtab") \
                        or p[1].startswith((".debug", ".note")):
                    continue
                else:
                    extra.append(p[1])
        if extra:
            refused.append({"addr": key, "reason":
                            f"allocated sections besides "
                            f".text.{entry}/.rodata: {extra}"})
            continue
        if text_size is None:
            refused.append({"addr": key, "reason":
                            f"no .text.{entry} section"})
            continue
        cur = cave
        layout = [(f".text.{entry}", cur, text_size)]
        cur += text_size
        for name, size, algn in rodata:
            cur = (cur + (1 << algn) - 1) & ~((1 << algn) - 1)
            layout.append((name, cur, size))
            cur += size
        if cur - cave > cave_len:
            refused.append({"addr": key, "reason":
                            f"layout needs {cur - cave} B > cave "
                            f"{cave_len} B at {cave:#x}"})
            continue
        for name, at, size in layout:
            entries.append({
                "addr": at, "span": size,
                "census_span": census[addr]["size"]
                if name == f".text.{entry}" else size,
                "audited_span": size,
                "file": rel, "section": name,
                "cls": "source-rust", "rust": True,
                "obj": str(obj), "entry": entry,
                "oa_entry": addr})
        sec = f".oa_thunk_{addr:08x}"
        entries.append({
            "addr": addr, "span": 4, "file": str(work / "oa_sites.S"),
            "section": sec, "cls": "source-oa-thunk",
            "sym": entry,
            "asm": [f'    .section {sec}, "ax", %progbits',
                    f"    b.w {entry}"]})
        placed.append({"addr": key, "entry": entry, "source": rel,
                       "config": cfg, "cave": hex(cave),
                       "cave_span": cur - cave,
                       "layout": [[n, hex(a), s]
                                  for n, a, s in layout]})
    return entries, placed, refused


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--model", choices=["865", "705", "605"], required=True)
    ap.add_argument("--baseline",
                    choices=["stock", "ultra", "ultra150", "custom"],
                    default="stock")
    ap.add_argument("--rust-ports", action="store_true",
                    help="S865/custom only: place ledger Rust-sourced "
                         "records from their .rs sources (Task JC2)")
    ap.add_argument("--rust-subset", default=None,
                    help="Task MS-D: JSON file listing hex addresses; "
                         "with --rust-ports, attempt only these "
                         "Rust-sourced records (bisection subsets)")
    ap.add_argument("--rust-allowlist", default=None,
                    help="Task JV4: JSON file listing hex addresses; "
                         "with --rust-ports, attempt only these "
                         "Rust-sourced records and refuse every "
                         "other by name (the generation's cleared "
                         "in-span set)")
    ap.add_argument("--did-apple-vendor", action="store_true",
                    help="ultra150/custom only: place the DID legacy "
                         "vendor byte from "
                         "src/ultra/did_legacy_vendor.S")
    ap.add_argument("--fast-pair", action="store_true",
                    help="custom only: place the Fast Pair provider "
                         "module in its ATCI carve slot and redirect "
                         "the carved handlers' table entries to "
                         "fp_atci_stub (Task JZ)")
    ap.add_argument("--jv4-recipes", default=None,
                    help="Task JV4 Phase 3a: JSON file of per-"
                         "record recipes ({addr: {rs: json|o3|"
                         "standing, c: ...}}); rust_port_entries "
                         "and oa_rescue_entries compile each "
                         "record at its rs recipe. Default OFF: "
                         "absent = standing behaviour byte-for-"
                         "byte. Never changes which records are "
                         "attempted (allowlist/rescue govern).")
    ap.add_argument("--oa-rescue", default=None,
                    help="Task OA: JSON file of {entry, cave, "
                         "cave_len} records to rescue by entry "
                         "thunk: each port is compiled at natural "
                         "size and placed at its cave, the stock "
                         "entry's first 4 bytes become a B.W thunk "
                         "to it, every other span byte stays stock. "
                         "S865/custom only. Off by default; off "
                         "must reproduce the standing segment "
                         "byte-for-byte")
    args = ap.parse_args()
    if args.jv4_recipes:
        global JV4_RECIPES
        JV4_RECIPES = json.loads(Path(args.jv4_recipes).read_text())
    if args.oa_rescue and (args.model != "865"
                           or args.baseline != "custom"):
        raise SystemExit("--oa-rescue is S865/custom only (the "
                         "cave inventory and eligibility census "
                         "are S865 stock facts)")
    if args.rust_ports and (args.model != "865"
                            or args.baseline != "custom"):
        raise SystemExit("--rust-ports is S865/custom only: the stock "
                         "baseline's byte-identity verdict and Gate "
                         "2's envelope have no room for Rust-placed "
                         "diffs")
    if args.rust_ports and os.environ.get("MP_RUST") is None:
        # Task JV3: a --rust-ports build is the Rust-bearing
        # generation, so the MagicPairing module is built from
        # its Rust port too (Task NT's MP_RUST switch). Selected
        # here, from the flag, rather than left to the ambient
        # environment, so a pinned generation tree reproduces
        # the shipped segment under --check with no ambient
        # state. The C-module control is the same tree built
        # without --rust-ports.
        os.environ["MP_RUST"] = "1"
    if args.fast_pair and args.baseline != "custom":
        raise SystemExit("--fast-pair requires the custom baseline: "
                         "its confinement verdict is the stock-"
                         "confinement change set, and the other "
                         "baselines' byte-identity verdicts have no "
                         "room for module diffs")
    cfg = MODELS[args.model]
    seg_len = cfg["seg_len"]
    app_raw = cfg.get("app_raw", APP_RAW)
    if args.baseline != "custom" and args.baseline not in cfg:
        raise SystemExit(
            f"baseline {args.baseline} is not available for "
            f"S{args.model} (this model has no such image; see the "
            "MODELS table)")
    # The custom baseline never opens a ULTRA image: its comparison
    # baseline IS the stock segment (stock-confinement verdict).
    if args.baseline == "custom":
        image = (CORPUS / cfg["stock"]).read_bytes()
    else:
        image = (CORPUS / cfg[args.baseline]).read_bytes()
    baseline = image[app_raw:app_raw + seg_len]
    assert len(baseline) == seg_len
    # Gate 2 (ultra150) is assembled from the STOCK image (residue and
    # promoted forms are stock bytes; the ULTRA difference enters only
    # as placed source/data sections, below) and compared against the
    # shipped v1.5.0 segment. The custom baseline is the same
    # construction with the stock image as its only input.
    if args.baseline in ("ultra150", "custom"):
        stock_image = (CORPUS / cfg["stock"]).read_bytes()
        residue_seg = stock_image[app_raw:app_raw + seg_len]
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
                     "file": f"ultra/{args.model}/stock/"
                             f"func_{a:08x}.S",
                     "section": f".text.func_{a:08x}"}
                    for a, s in sorted(
                        STOCK_BY_MODEL[args.model].items())]

    # ULTRA-behaviour baselines and the custom build: swap the §2.5
    # code patches to native forms.
    native_files = []
    if args.baseline in ("ultra", "ultra150", "custom"):
        by_addr = {p["addr"]: p for p in promoted}
        for addr, stock_span, fname, section, nlen in NATIVE[args.model]:
            span = nlen if nlen is not None else stock_span
            entry = {"addr": addr, "span": span,
                     "file": f"ultra/{args.model}/native/{fname}",
                     "section": section, "cls": "source-native"}
            if addr in by_addr:
                by_addr[addr].update(entry)
            else:
                promoted.append(entry)
            native_files.append(fname)
        promoted.sort(key=lambda p: p["addr"])

    # Rust ports (opt-in): ledger Rust-sourced records join the
    # promoted set before the module-slot supersede and the overlap
    # audit, so every existing placement rule applies to them
    # unchanged. A byte-PASS record that is also Rust-sourced (none
    # exists today — see the JC2 census) is built from its .rs.
    rust_report = None
    rust_twins = {}
    if args.rust_ports:
        subset = None
        if args.rust_subset:
            subset = {int(a, 16) for a in
                      json.loads(Path(args.rust_subset).read_text())}
        allowlist = None
        if args.rust_allowlist:
            allowlist = {int(a, 16) for a in
                         json.loads(Path(args.rust_allowlist)
                                    .read_text())}
        rentries, rplaced, rrefused = rust_port_entries(
            work, subset, allowlist)
        by_addr = {p["addr"]: p for p in promoted}
        # Task JV3: remember the byte-PASS entry each Rust entry
        # replaces. A replaced entry whose C form lives in a
        # shared cluster source (the app/bt cluster .S files hold
        # many functions in one compilation unit) leaves its twin
        # section in the compiled cluster object — the unit stays
        # in the link for its unported siblings — and the link
        # then sees the symbol twice. The compile stage strips
        # exactly the replaced sections from their objects
        # (search "JV3 twin strip" below).
        rust_twins = {}
        for e in rentries:
            if e["addr"] in by_addr:
                old = by_addr[e["addr"]]
                if not old.get("rust"):
                    rust_twins[e["addr"]] = (old["file"],
                                             old["section"])
                by_addr[e["addr"]].update(
                    {k: e[k] for k in ("file", "section", "cls",
                                       "rust", "obj", "entry",
                                       "census_span", "audited_span")})
            else:
                promoted.append(e)
        promoted.sort(key=lambda p: p["addr"])
        rust_report = {"placed": rplaced, "refused": rrefused}
        # Displacement guard A (fail-closed): a Rust entry must
        # not cover the start of an entry the C-only build would
        # place — the overlap audit would drop that entry and its
        # proven bytes would be silently replaced by the Rust
        # section's tail (convicted in the first ON prototype: 15
        # of 31 newly contained entries changed bytes). Victims
        # are the entries a census-span sweep over the non-Rust
        # set keeps, plus every other Rust candidate (a container
        # port is refused, never the port inside it). Guard B
        # re-checks below.
        # Task JU: the Rust side of the interval is the entry's
        # AUDITED span (its compiled section size, measured in
        # rust_port_entries), not its census span. The census
        # span is a stock-extent figure; a port whose compiled
        # section never reaches the neighbour displaces nothing,
        # and the post-audit guard always measured the audited
        # span — the two guards are now the same check at two
        # points (evidence in RESULTS-JU.md).
        placed_addrs = set()
        covered_end = 0
        for p in sorted((p for p in promoted if not p.get("rust")),
                        key=lambda p: (p["addr"], -p["span"])):
            if p["addr"] >= covered_end:
                placed_addrs.add(p["addr"])
                covered_end = p["addr"] + p["span"]
        accepted = []
        for e in sorted(rentries, key=lambda p: (p["addr"],
                                                 -p["span"])):
            espan = e.get("audited_span") or e["span"]
            hit = [a for a in placed_addrs
                   if e["addr"] <= a < e["addr"] + espan]
            hit += [a["addr"] for a in rentries
                    if a is not e
                    and e["addr"] <= a["addr"]
                    < e["addr"] + espan]
            if hit:
                rust_report["refused"].append(
                    {"addr": hex(e["addr"]),
                     "reason": f"audited span would displace promoted "
                               f"entry {hex(min(hit))}"})
                rust_report["placed"] = [
                    x for x in rust_report["placed"]
                    if int(x["addr"], 16) != e["addr"]]
                promoted = [p for p in promoted
                            if not (p.get("rust")
                                    and p["addr"] == e["addr"])]
            else:
                accepted.append(e)
        # Contained-entry guard (Task LW, fail-closed): guard A
        # protects promoted entries and other Rust candidates,
        # but not residue census entries contained in a Rust
        # entry's audited span — placement overwrites the
        # contained function's head bytes, and LO boot-convicted
        # five records of exactly that (RESULTS-LO §4.1–§4.5).
        # A contained census entry of any form (Task MS-F:
        # converted, asm/STAY, or no ledger row — MS-D convicted
        # an overshoot into unconverted entries) is admissible
        # only on positive evidence that every reference site in
        # the stock image lies inside the span; no findable
        # sites, or any site outside, refuses the container
        # BY NAME.
        cg_census = {f["address"]: f for f in
                     json.loads(P.CENSUS.read_text())["functions"]}
        cg_ledger = json.loads(P.LEDGER.read_text())
        violations = contained_entry_violations(
            accepted, cg_census, cg_ledger, residue_seg, APP_BASE)
        if violations:
            by_entry = {}
            for vio in violations:
                by_entry.setdefault(vio["addr"], []).append(vio)
            kept = []
            for e in accepted:
                vios = by_entry.get(e["addr"])
                if not vios:
                    kept.append(e)
                    continue
                # Task MS-A TRUNCATE recovery: if the port's tail
                # past the first contained victim is provably dead
                # (truncate_proof, fail-closed), place only
                # [entry, entry+G) and leave stock bytes from G
                # on. The guard's criteria are unchanged — the
                # record's effective placed span changes, and the
                # guard as-is then admits it (no victim strictly
                # inside the truncated span).
                espan0 = e.get("audited_span") or e["span"]
                # Task MS-F: G is set by the first victim of ANY
                # form (the extended victim set), not the first
                # converted victim — a truncated placement must
                # leave stock bytes from the first contained
                # census entry on, whatever its form.
                # Task OZ-P30: Rust candidates count too — G must
                # be set by the first contained census entry of
                # ANY form, or a truncated placement would still
                # overwrite a non-attempted Rust candidate past G.
                all_victims = [
                    v for v in sorted(cg_census)
                    if e["addr"] < v < e["addr"] + espan0]
                proof = None
                # Task MS-F recovery gate: a standing placement
                # refusal on the ledger row blocks every recovery
                # route, TRUNCATE included (MS-D §2).
                recovery_blocked = standing_placement_refusal(
                    cg_ledger.get(f"{e['addr']:#010x}"))
                if all_victims and not recovery_blocked:
                    G = all_victims[0] - e["addr"]
                    proof = truncate_proof(e["obj"], e["entry"],
                                           e["addr"], G, work)
                if proof is not None:
                    objcopy = str(P.TC_BIN / "arm-none-eabi-objcopy")
                    objdump = str(P.TC_BIN / "arm-none-eabi-objdump")
                    full = (work / f"trunc_{e['addr']:08x}.bin")
                    head = (work / f"trunc_{e['addr']:08x}_head.bin")
                    head.write_bytes(full.read_bytes()[:G])
                    run([objcopy,
                         f"--update-section=.text.{e['entry']}="
                         f"{head}", e["obj"]])
                    run([objcopy, "--set-section-alignment",
                         f".text.{e['entry']}=2", e["obj"]])
                    newsize = None
                    for line in run([objdump, "-h",
                                     e["obj"]]).splitlines():
                        p = line.split()
                        if len(p) >= 3 and \
                                p[1] == f".text.{e['entry']}":
                            newsize = int(p[2], 16)
                    if newsize == G:
                        e["audited_span"] = G
                        rust_report.setdefault(
                            "truncated_placements", []).append(proof)
                        kept.append(e)
                        continue
                    proof = None  # truncation did not take; refuse
                parts = []
                for vio in vios:
                    if not vio["sites"]:
                        parts.append(
                            f"{hex(vio['victim'])} (no findable "
                            f"reference sites, fail-closed)")
                    else:
                        extra = (f" (+{len(vio['outside']) - 1} "
                                 f"more)"
                                 if len(vio["outside"]) > 1
                                 else "")
                        parts.append(
                            f"{hex(vio['victim'])} (referenced "
                            f"from outside the span at "
                            f"{hex(vio['outside'][0])}{extra})")
                if recovery_blocked:
                    parts.insert(0, "recovery blocked by standing "
                                    "placement refusal on the "
                                    "ledger row (Task MS-F)")
                rust_report["refused"].append(
                    {"addr": hex(e["addr"]),
                     "reason": "contained-entry guard: audited "
                               "span contains census "
                               "entry " + "; ".join(parts)})
                rust_report["placed"] = [
                    x for x in rust_report["placed"]
                    if int(x["addr"], 16) != e["addr"]]
                promoted = [p for p in promoted
                            if not (p.get("rust")
                                    and p["addr"] == e["addr"])]
            accepted = kept

    # ULTRA v1.5.0 profile: the MagicPairing module and its sites are
    # placed by the segment link, from source — nothing is written
    # into the built image. The module is compiled from its C sources
    # (src/magicpairing/) and linked standalone at its slot; the
    # resulting binary enters the segment link as a placed .incbin
    # section and its symbol table is imported with --just-symbols,
    # so the branch/pointer sites — generated assembly sections that
    # reference the module's symbols by name — are resolved by the
    # linker like every other placed section. The BT-name rodata and
    # the opt-in DID vendor byte are tree source files placed the
    # same way. Placement data is src/magicpairing/targets.json.
    # Named exceptions (segment-build.md, Task AD): hook sites in
    # residue are placed sections, not call-site edits in their
    # containing functions — those functions are still unpromoted
    # residue, so there is no source file to edit yet. A site that
    # falls inside a promoted span (Task AG: 0x0827B5F0, inside
    # bt_l2cap_signal_handle) is instead realised as a hooked
    # variant of the host source — the call-site edit, generated
    # mechanically and byte-verified at build time (see
    # realise_in_span_sites). The two ATCI pointer entries still
    # name mp_atci_stub, because restoring the stock handlers
    # requires the module to vacate their slot (placement
    # freedom), which is a separate, gated step.
    mp_link, mp_sites, superseded = [], [], []
    module_elf = None
    carve_all = []
    if args.baseline in ("ultra150", "custom"):
        targets = json.loads(
            (SRC / "magicpairing" / "targets.json").read_text())
        tcfg = targets["models"][args.model]
        module_base = tcfg["module_base"]
        module_len = tcfg.get("module_len", targets["module_len"])
        mod_start, mod_end = module_base, module_base + module_len
        kept2 = []
        for p in promoted:
            if mod_start <= p["addr"] \
                    and p["addr"] + p["span"] <= mod_end:
                superseded.append(hex(p["addr"]))
                continue
            if p["addr"] < mod_end and mod_start < p["addr"] + p["span"]:
                raise SystemExit("promoted span partially overlaps "
                                 "the MagicPairing module slot")
            kept2.append(p)
        promoted = kept2
        mpwork = work / "mp-module"
        mpwork.mkdir(parents=True, exist_ok=True)
        module_bin, module_elf = build_mp_module(
            args.model, tcfg, targets["link_order"], module_len, mpwork)
        (work / "module.bin").write_bytes(module_bin)
        (work / "module.S").write_text(
            '    .section .mp_module, "a", %progbits\n'
            '    .incbin "module.bin"\n')
        mp_link = [f"--just-symbols={module_elf}"]
        carve = [{"addr": module_base, "span": module_len,
                  "file": str(work / "module.S"),
                  "section": ".mp_module", "cls": "module-c-source"}]
        for site, sym, is_bl in tcfg["branches"]:
            sec = f".mp_hook_{site:08x}"
            carve.append({"addr": site, "span": 4,
                          "file": str(work / "mp_sites.S"),
                          "section": sec, "cls": "source-hook",
                          "sym": sym, "is_bl": is_bl,
                          "asm": [f'    .section {sec}, "ax", '
                                  f'%progbits',
                                  f"    {'bl' if is_bl else 'b.w'} "
                                  f"{sym}"]})
        for site, sym in tcfg["pointers"]:
            sec = f".mp_ptr_{site:08x}"
            carve.append({"addr": site, "span": 4,
                          "file": str(work / "mp_sites.S"),
                          "section": sec, "cls": "source-pointer",
                          "sym": sym,
                          "asm": [f'    .section {sec}, "a", '
                                  f'%progbits',
                                  f"    .word {sym}"]})
        # BT-name rodata (tree source file; per-model flash address
        # from the catalogue §6: 865 0x0831788C, 705 0x0830F7A0).
        if args.model in ("865", "705"):
            name_addr = {"865": 0x0831788C, "705": 0x0830F7A0}[args.model]
            if residue_seg[name_addr - APP_BASE:
                           name_addr - APP_BASE + 12] != b"cc ultimate\0":
                raise SystemExit("BT-name rodata pre-image is not the "
                                 "stock name")
            carve.append({"addr": name_addr, "span": 12,
                          "file": "ultra/bt_name.S",
                          "section": ".rodata.bt_name", "cls": "source-data"})
        else:
            # S605 name port (catalogue §12): TWO rodata defaults —
            # mode 1 "AirPods \0" at 0x083136A4, mode 0 "cc ultimate\0"
            # at 0x083136AD — plus the four NAME_RESET write-length
            # immediates, all as sections of one tree source file
            # (src/ultra/605/bt_name_605.S), each span pre-image
            # checked against the stock segment before placement.
            name_605 = [
                (0x083136A4, 9, b"AirPods \0",
                 ".rodata.bt_name_605_mode1"),
                (0x083136AD, 12, b"cc ultimate\0",
                 ".rodata.bt_name_605_mode0"),
                (0x0825A872, 2, b"\x08\x22",
                 ".text.name_reset_len_a872"),
                (0x0825A87E, 2, b"\x08\x22",
                 ".text.name_reset_len_a87e"),
                (0x0825A8A8, 2, b"\x0b\x22",
                 ".text.name_reset_len_a8a8"),
                (0x0825A8B2, 2, b"\x0b\x22",
                 ".text.name_reset_len_a8b2"),
            ]
            for naddr, nspan, pre, section in name_605:
                if residue_seg[naddr - APP_BASE:
                               naddr - APP_BASE + nspan] != pre:
                    raise SystemExit(
                        f"BT-name port pre-image at {naddr:#x} is "
                        "not the stock bytes")
                carve.append({"addr": naddr, "span": nspan,
                              "file": "ultra/605/bt_name_605.S",
                              "section": section, "cls": "source-data"})
        if args.did_apple_vendor:
            if "did_vendor" not in tcfg:
                raise SystemExit(
                    f"no DID legacy-record byte is catalogued for "
                    f"S{args.model}; --did-apple-vendor is not "
                    "available for this model")
            daddr, dstock, _dnew = tcfg["did_vendor"]
            if residue_seg[daddr - APP_BASE] != dstock:
                raise SystemExit("DID vendor pre-image is not the "
                                 "stock byte")
            carve.append({"addr": daddr, "span": 1,
                          "file": "ultra/did_legacy_vendor.S",
                          "section": ".rodata.did_vendor",
                          "cls": "source-data"})
        # Sites that fall inside a promoted span cannot be placed
        # as standalone sections (one link places each byte once);
        # they are realised as hooked variants of the host source
        # (see realise_in_span_sites). The remaining sites are
        # generated into mp_sites.S here.
        realised = realise_in_span_sites(promoted, carve, work)
        carve_all = list(carve)
        realised_ids = {id(c) for c in realised}
        site_lines = ["    .thumb", "    .syntax unified"]
        for c in carve:
            if id(c) not in realised_ids and "asm" in c:
                site_lines += c["asm"]
        (work / "mp_sites.S").write_text("\n".join(site_lines) + "\n")
        promoted += [c for c in carve if id(c) not in realised_ids]
        promoted.sort(key=lambda p: p["addr"])
        mp_sites = [{"addr": hex(c["addr"]), "span": c["span"],
                     "section": c["section"], "class": c["cls"],
                     "realised": ("in-span-variant"
                                  if id(c) in realised_ids
                                  else "placed-section"),
                     **({"host_section": c["host_section"]}
                        if "host_section" in c else {})}
                    for c in carve]

    # Fast Pair module (opt-in --fast-pair, custom only): compiled
    # from src/fastpair/ and placed in the ATCI carve slot measured
    # in Task JZ gate 4; the carved handlers' ATCI table entries
    # are redirected to fp_atci_stub as placed pointer sections.
    # Promoted spans fully inside the slot are superseded (their
    # stock bytes are what the carve replaces); a partial overlap
    # stops the build. With the flag off none of this runs and the
    # segment is byte-identical to the standing build.
    fp_report = None
    fp_module_elf = None
    fp_sites = []
    if args.fast_pair:
        ftargets = json.loads(
            (SRC / "fastpair" / "targets.json").read_text())
        ftcfg = ftargets["models"][args.model]
        fp_base = ftcfg["module_base"]
        fp_len = ftcfg.get("module_len", ftargets["module_len"])
        fp_start, fp_end = fp_base, fp_base + fp_len
        kept3, fp_superseded = [], []
        for p in promoted:
            if fp_start <= p["addr"] \
                    and p["addr"] + p["span"] <= fp_end:
                fp_superseded.append(hex(p["addr"]))
                continue
            if p["addr"] < fp_end and fp_start < p["addr"] + p["span"]:
                raise SystemExit("promoted span partially overlaps "
                                 "the Fast Pair module slot")
            kept3.append(p)
        promoted = kept3
        fpwork = work / "fp-module"
        fpwork.mkdir(parents=True, exist_ok=True)
        fp_bin, fp_module_elf, fp_identity_mode, fp_content_len = \
            build_fp_module(args.model, ftcfg,
                            ftargets["link_order"], fp_len, fpwork)
        (work / "fp_module.bin").write_bytes(fp_bin)
        (work / "fp_module.S").write_text(
            '    .section .fp_module, "a", %progbits\n'
            '    .incbin "fp_module.bin"\n')
        mp_link = mp_link + [f"--just-symbols={fp_module_elf}"]
        fp_carve = [{"addr": fp_base, "span": fp_len,
                     "file": str(work / "fp_module.S"),
                     "section": ".fp_module",
                     "cls": "module-fp-source"}]
        for site, sym in ftcfg["pointers"]:
            sec = f".fp_ptr_{site:08x}"
            fp_carve.append({"addr": site, "span": 4,
                             "file": str(work / "fp_sites.S"),
                             "section": sec,
                             "cls": "source-fp-pointer",
                             "sym": sym,
                             "asm": [f'    .section {sec}, "a", '
                                     f'%progbits',
                                     f"    .word {sym}"]})
        fp_lines = ["    .thumb", "    .syntax unified"]
        for c in fp_carve:
            if "asm" in c:
                fp_lines += c["asm"]
        (work / "fp_sites.S").write_text("\n".join(fp_lines) + "\n")
        promoted += fp_carve
        promoted.sort(key=lambda p: p["addr"])
        carve_all = carve_all + fp_carve
        fp_sites = [{"addr": hex(c["addr"]), "span": c["span"],
                     "section": c["section"], "class": c["cls"]}
                    for c in fp_carve]
        fp_report = {
            "slot": hex(fp_base), "slot_len": fp_len,
            "identity_mode": fp_identity_mode,
            "module_content_bytes": fp_content_len,
            "promoted_superseded_by_fp_module": fp_superseded,
            "atci_redirect_sites": len(ftcfg["pointers"]),
        }

    # OA entry-thunk rescue (opt-in --oa-rescue, Task OA): the
    # rescued ports join the promoted set as cave placements +
    # thunk sections, AFTER every standing placement guard has
    # run (the guards govern in-place placement; the OA route's
    # own eligibility — oa-eligibility.json, fail-closed in
    # Phase 0 — plus the per-record audit in oa_rescue_entries
    # govern this one). The overlap audit below still applies:
    # a cave or thunk span colliding with a live span is
    # dropped there and the post-audit check fails the build.
    oa_report = None
    oa_twins = {}
    if args.oa_rescue:
        records = json.loads(Path(args.oa_rescue).read_text())
        oentries, oplaced, orefused = oa_rescue_entries(
            work, records)
        # Task JV4 Phase 3d: OA entries get the same twin-strip
        # treatment as rust_port_entries (JV3 twin strip). A
        # rescued record whose byte-PASS C form lives in a shared
        # cluster source leaves its twin section in the compiled
        # cluster object — the unit stays in the link for its
        # unported siblings — and the link then sees the symbol
        # twice (convicted on 0x0828be94, RESULTS-RELOCATION-JV4
        # §3). Record the twin (file, section) of each placed OA
        # entry exactly as rust_twins does for in-span entries:
        # only where a byte-PASS promoted entry exists for the
        # record's stock address.
        if oplaced:
            c_twins = {p["addr"]: (p["file"], p["section"])
                       for p in promoted_865()[0]}
            for pl in oplaced:
                addr = int(pl["addr"], 16)
                if addr in c_twins:
                    oa_twins[addr] = c_twins[addr]
            # Same supersede as the in-span route: the twin's
            # promoted entry drops out (the OA thunk row below
            # takes its place at the stock entry; the rest of
            # its span falls to residue, byte-identical since
            # the twin is byte-PASS). Only an exact (file,
            # section) match drops — a live Rust entry at the
            # same address is not the twin.
            if oa_twins:
                promoted = [p for p in promoted
                            if not (p["addr"] in oa_twins
                                    and not p.get("rust")
                                    and (p["file"], p["section"])
                                    == oa_twins[p["addr"]])]
        site_lines = ["    .thumb", "    .syntax unified"]
        for e in oentries:
            if "asm" in e:
                site_lines += e["asm"]
        (work / "oa_sites.S").write_text(
            "\n".join(site_lines) + "\n")
        promoted += oentries
        promoted.sort(key=lambda p: p["addr"])
        oa_report = {"placed": oplaced, "refused": orefused}

    # Overlap audit: the leaf tranche contains overlapping alternate
    # entries (individually byte-verified, e.g. 0x082184F8 contains
    # 0x08218500). A whole-segment link places each byte once, so
    # contained/overlapping spans are dropped from placement (their
    # bytes are emitted by the containing span or by residue) and
    # reported; coverage below is the union, never double-counted.
    promoted.sort(key=lambda p: (p["addr"], -p["span"]))
    kept, contained = [], []
    covered_end = 0
    coverer = None
    for p in promoted:
        if p["addr"] < covered_end:
            # Task JV4 Phase 3d: an OA thunk whose stock entry
            # lies inside a Rust entry's CENSUS span but outside
            # its AUDITED span is not contained by it — the
            # census span overstates the port's placed extent
            # (Task JU's audited-span rule, as in guard A), and
            # the container's bytes never reach the thunk.
            # Dropping the thunk would lose the rescue silently
            # (its section would orphan-place at link). Keep it;
            # covered_end is the container's and stays as-is.
            if p.get("cls") == "source-oa-thunk" \
                    and coverer is not None \
                    and coverer.get("rust") \
                    and coverer["addr"] + (coverer.get(
                        "audited_span") or coverer["span"]) \
                    <= p["addr"]:
                kept.append(p)
                continue
            contained.append(p)
            continue
        kept.append(p)
        covered_end = p["addr"] + p["span"]
        coverer = p
    promoted = kept
    spans = [(p["addr"], p["addr"] + p["span"]) for p in promoted]
    if spans and (spans[0][0] < APP_BASE
                  or spans[-1][1] > APP_BASE + seg_len):
        raise SystemExit("promoted span outside segment")

    # ---- compile promoted sources first (section-size audit) ---------
    sources = sorted({p["file"] for p in promoted if not p.get("rust")})
    # dict.fromkeys dedupes preserving order: an OA record's
    # text and rodata rows share one object file.
    objects = list(dict.fromkeys(
        Path(p["obj"]) for p in promoted if p.get("rust")))
    # Task JV3 twin strip: sections of byte-PASS entries that a
    # live Rust entry replaced, grouped by the C source file that
    # still compiles them (shared cluster units). Stripping is
    # byte-safe even if a later guard refuses the Rust entry:
    # a byte-PASS form is byte-identical to stock, so the span
    # then falls to residue with identical bytes.
    twin_strip = {}
    for p in promoted:
        if p.get("rust") and p["addr"] in rust_twins:
            tfile, tsec = rust_twins[p["addr"]]
            twin_strip.setdefault(tfile, []).append(tsec)
        # Task JV4 Phase 3d: same strip for OA rescue entries —
        # the OA text row sits at its cave, so it keys on the
        # row's oa_entry (the record's stock address), not its
        # own address.
        if p.get("rust") and p.get("oa_entry") in oa_twins \
                and p["section"] == f".text.{p['entry']}":
            tfile, tsec = oa_twins[p["oa_entry"]]
            if tsec not in twin_strip.get(tfile, []):
                twin_strip.setdefault(tfile, []).append(tsec)
    for rel in sources:
        src = (SRC / rel).resolve()
        obj = work / "obj" / (re.sub(r"[^A-Za-z0-9]+", "_", rel) + ".o")
        run([P.CC, *P.CPU_FLAGS, "-I", str(work), "-c", str(src),
             "-o", str(obj)])
        if rel in twin_strip:
            strip_cmd = [P.OBJCOPY]
            for tsec in twin_strip[rel]:
                strip_cmd += [f"--remove-section={tsec}",
                              f"--strip-symbol={tsec[len('.text.'):]}"]
            strip_cmd.append(str(obj))
            run(strip_cmd)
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
            # Only .text.* sizes are audited from objdump here; the
            # placed data/module sections (.mp_*, .rodata.*) have
            # assembler-fixed sizes, and the byte-compare gate below
            # is the verdict for them.
            if p["section"].startswith(".text."):
                raise SystemExit(f"section {p['section']} not in objects")
            continue
        if actual != p["span"]:
            span_adjustments.append([hex(p["addr"]), p["span"], actual])
            p["span"] = actual
    # Displacement guard B (audited spans): guard A's rule
    # re-checked with true section sizes — a Rust section must
    # not cover the start of any entry still live.
    # Task JU: the former shorter-than-census refusal is
    # removed, on evidence (RESULTS-JU.md): a short section's
    # tail stays stock bytes, which is exactly the image the
    # formed chain adjudicated the port in — the candidate
    # blob overlays the original image and everything past
    # the blob is the original's bytes (ft_formed
    # ._link_extract; the Task HE note convicted a case on
    # precisely that read), with full block coverage of the
    # original standing behind each port. The generic
    # machinery above already treats the audited section
    # size as an entry's span for C and Rust alike
    # (span_adjustments). Short sections are recorded in the
    # report (short_sections), never silent.
    if rust_report is not None:
        live = list(promoted)
        for r in sorted((p for p in promoted if p.get("rust")),
                        key=lambda p: p["addr"]):
            reason = None
            if r["span"] < r["census_span"]:
                rust_report.setdefault("short_sections", []).append(
                    {"addr": hex(r["addr"]), "audited_span": r["span"],
                     "census_span": r["census_span"]})
            hit = [p["addr"] for p in live
                   if p is not r
                   and r["addr"] <= p["addr"] < r["addr"] + r["span"]]
            if hit:
                reason = (f"audited span {r['span']} B would "
                          f"displace promoted entry "
                          f"{hex(min(hit))}")
            if reason:
                live.remove(r)
                rust_report["refused"].append(
                    {"addr": hex(r["addr"]), "reason": reason})
                rust_report["placed"] = [
                    x for x in rust_report["placed"]
                    if int(x["addr"], 16) != r["addr"]]
        promoted = live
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
    if args.baseline in ("ultra150", "custom"):
        placed_secs = {p["section"] for p in promoted}
        missing = [s["section"] for s in mp_sites
                   if s["realised"] == "placed-section"
                   and s["section"] not in placed_secs]
        if missing:
            raise SystemExit(f"placed ULTRA sections were dropped by "
                             f"the overlap audit: {missing}")
        fp_missing = [s["section"] for s in fp_sites
                      if s["section"] not in placed_secs]
        if fp_missing:
            raise SystemExit(f"placed Fast Pair sections were "
                             f"dropped by the overlap audit: "
                             f"{fp_missing}")
        if oa_report is not None:
            oa_missing = [pl["addr"] for pl in oa_report["placed"]
                          if not any(
                              p.get("oa_entry") == int(pl["addr"], 16)
                              or (p["section"] ==
                                  f".oa_thunk_"
                                  f"{int(pl['addr'], 16):08x}")
                              for p in promoted)]
            if oa_missing:
                raise SystemExit(f"OA rescue sections were "
                                 f"dropped by the overlap audit: "
                                 f"{oa_missing}")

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
    if module_elf is not None:
        # The MagicPairing module's symbols are definitions for
        # this link: the ld line below imports them with
        # --just-symbols=<module ELF>, and the hook/pointer sites
        # reference them by name. They must count as defined here,
        # or the binding audit rejects every module symbol
        # (mp_aacp_hook_trampoline was the first, alphabetically).
        for line in run([P.NM, str(module_elf)]).splitlines():
            parts = line.split()
            if len(parts) == 3:
                defined.add(parts[2])
    if fp_module_elf is not None:
        # Same for the Fast Pair module (fp_atci_stub).
        for line in run([P.NM, str(fp_module_elf)]).splitlines():
            parts = line.split()
            if len(parts) == 3:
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
         "-o", str(elf)] + mp_link + [str(o) for o in objects])
    out_bin = work / "segment.bin"
    run([P.OBJCOPY, "-O", "binary", str(elf), str(out_bin)])
    built = out_bin.read_bytes()

    # There is no post-link step. The segment binary above is the
    # whole build: every non-residue byte in it was placed by the
    # linker from a compiled source file or a tree data definition
    # (Task AD — the former post-link "delta layer", which wrote the
    # module, hook branches, pointers and name bytes into the built
    # image, is deleted; the oracles in this directory reproduce that
    # patch form for verification only).

    # ---- provenance accounting -----------------------------------------
    # Every byte of the segment is accounted exactly once: residue,
    # promoted source, native-form source, or a placed ULTRA class
    # (module C source / hook / pointer / data section).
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
        cls = p.get("cls") or ("source-native"
                               if "/native/" in p["file"] else "source")
        intervals = overlay(intervals, p["addr"], p["addr"] + p["span"],
                            cls)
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
    # module slot, or a branch/pointer hook site (the oracle's
    # verify criterion). Anything outside fails the gate.
    gate2 = None
    if args.baseline == "ultra150":
        targets = json.loads(
            (SRC / "magicpairing" / "targets.json").read_text())
        tcfg = targets["models"][args.model]
        mod = (tcfg["module_base"],
               tcfg["module_base"] + targets["module_len"])
        site_offs = [s - APP_BASE for s, _, _ in tcfg["branches"]] \
            + [a - APP_BASE for a, _ in tcfg["pointers"]]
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
    # Stock-confinement (custom): the declared change set is every
    # region this build placed from non-stock source — the native
    # forms, the module slot, the hook/pointer sites (placed sections
    # and in-span variants alike), the BT-name rodata and the opt-in
    # DID byte. Promoted plain-source spans are byte-identical to
    # stock by the ledger gate and residue IS stock, so any diff vs
    # stock outside the declared set is a build defect by
    # construction. The verdict is mechanical: merge the declared
    # intervals and require every diff range to be covered.
    change_set = None
    confinement = None
    if args.baseline == "custom":
        declared = []
        for p in promoted:
            cls = p.get("cls")
            if cls in ("source-native", "module-c-source",
                       "source-hook", "source-pointer", "source-data",
                       "source-rust", "module-fp-source",
                       "source-fp-pointer", "source-oa-thunk"):
                declared.append((p["addr"], p["addr"] + p["span"], cls))
        for c in carve_all:
            if any(c["addr"] == a and c["cls"] == cl
                   for a, _, cl in declared):
                continue
            declared.append((c["addr"], c["addr"] + c["span"],
                             c["cls"]))
        # Task JV4: the NR role-adoption fix deliberately diverges
        # inside two promoted cluster sections (byte-form .S
        # realisation, RESULTS-NR-JV4). Their spans are declared
        # from the generation's own config so confinement accounts
        # them as the deliberate divergence they are. Trees
        # without the config file are unaffected.
        nr_decl = DECOMP / "tools" / "jv4" / "nr-divergent-spans.json"
        if args.model == "865" and nr_decl.exists():
            for row in json.loads(nr_decl.read_text()):
                a = int(row["addr"], 16)
                declared.append((a, a + int(row["span"]),
                                 "source-nr-divergent"))
        declared.sort()
        change_set = [{"addr": hex(a), "span": e - a, "class": cl}
                      for a, e, cl in declared]
        merged = []
        for a, e, _cl in declared:
            if merged and a <= merged[-1][1]:
                merged[-1][1] = max(merged[-1][1], e)
            else:
                merged.append([a, e])
        outside = []
        declared_bytes = 0
        for hx, ln in diff_ranges:
            st = int(hx, 16)
            en = st + ln
            if any(a <= st and en <= e for a, e in merged):
                declared_bytes += ln
            else:
                outside.append([hx, ln])
        confinement = {
            "declared_regions": len(declared),
            "diff_bytes_total": sum(ln for _, ln in diff_ranges),
            "diff_bytes_inside_change_set": declared_bytes,
            "diff_ranges_outside_change_set": outside,
            "confinement_pass": not outside,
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
        "placed_ultra_sites": mp_sites,
        "promoted_superseded_by_module": superseded,
        "did_apple_vendor": bool(args.did_apple_vendor),
        "fast_pair": bool(args.fast_pair),
        "span_adjustments_census_to_section": span_adjustments,
        "built_len": len(built),
        "built_sha256": hashlib.sha256(built).hexdigest(),
        "baseline_sha256": hashlib.sha256(baseline).hexdigest(),
        "byte_identical_to_baseline": built == baseline,
        "diff_ranges": diff_ranges[:50],
        "diff_range_count": len(diff_ranges),
        "diff_bytes_total": sum(ln for _, ln in diff_ranges),
        "gate2": gate2,
        "change_set": change_set,
        "stock_confinement": confinement,
    }
    if fp_report is not None:
        report["fast_pair_detail"] = fp_report
    if oa_report is not None:
        report["oa_rescue"] = oa_report
    if JV4_RECIPES is not None:
        from collections import Counter
        report["jv4_recipes"] = {
            "file": str(args.jv4_recipes),
            "rs_counts": dict(Counter(
                _jv4_rs_recipe(int(a, 16)) for a in JV4_RECIPES))}
    if rust_report is not None:
        live = {p["addr"] for p in promoted
                if p.get("cls") == "source-rust"}
        for r in rust_report["placed"]:
            if int(r["addr"], 16) not in live:
                r["not_placed"] = ("contained alternate entry or "
                                   "superseded by the module slot")
        report["rust_ports"] = rust_report
    (work / "report.json").write_text(json.dumps(report, indent=1))
    print(json.dumps(report, indent=1))
    if args.baseline == "ultra150":
        return 0 if gate2 and gate2["gate2_pass"] else 1
    if args.baseline == "custom":
        return 0 if confinement and confinement["confinement_pass"] else 1
    return 0 if built == baseline else 1


if __name__ == "__main__":
    raise SystemExit(main())
