#!/usr/bin/env python3
"""Restructure the flat per-function decomp layout into a module
source tree (Task Q), without touching a single verified byte.

Before: decomp/src/func_<addr>.S — 440 generated leaves + the two
registered files (scatter_copy.S, nvdm_cksum.c), one function per
file; decomp/decompiled/<addr>.c — 24 flat Ghidra exports.

After:  decomp/src/<module>/... — per-module assembly files (each
function keeps its own .text.func_<addr> section, so the pipeline's
per-function byte-compare is unchanged), decomp/src/modules.json —
the manifest the pipeline resolves candidates through, and
decomp/decompiled/<module>/<addr>.c.

Module attribution is evidence-graded and computed HERE, from the
image, so the map is reproducible (see decomp/MODULES.md for the
rendered result and the grade definitions):
  known      — independent evidence outside the function body
               (census 'known', builder records, ground-truth test);
  evidence   — the function's own literal pool references an
               original source-file path string in the image;
  locality   — link-order locality: the address sits in a region
               bounded by anchor functions whose own literal pools
               reference one module family's source files
               (startup block: s865-app-map.md);
  unassigned — no module evidence; grouped in address-band cluster
               files and marked as such, never silently attributed.

This is a one-shot migration: it reads the flat layout and refuses
to run if that layout is gone. It never modifies a function body —
instruction lines are copied verbatim; only local (.L) labels are
namespaced per function (labels emit no bytes) and each function
keeps its own section, so the assembled bytes are unchanged by
construction. tools/pipeline.py remains the gate: after running
this tool, re-run the pipeline and require byte PASS 441 / FAIL 0
with ledger verdicts identical to the pre-restructure snapshot.

Usage: restructure.py [--dry-run]
"""
import bisect
import json
import re
import struct
import sys
from collections import Counter, defaultdict
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent
SRC = DECOMP / "src"
DECOMPILED = DECOMP / "src" / "reference" / "decompiled"
IMAGE = Path.home() / "workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw"
FLASH_OF_RAW0 = 0x08122000
APP_BASE = 0x081CA000
APP_LEN = 0x19D000

# ---------------------------------------------------------------- modules
# id -> (title, tree dir, module-file stem or None for single-file modules)
MODULES = {
    "startup": ("Startup and ARM runtime helpers",
                "startup", None),
    "nvdm": ("NVDM — non-volatile data management",
             "nvdm", None),
    "bt/dm2l/dm2l_command": ("DM2L command layer (src/DM2L/DM2L_Command)",
                             "bt/dm2l", "dm2l_command"),
    "bt/dm2l/dm2l_event": ("DM2L event layer (src/DM2L/DM2L_Event)",
                           "bt/dm2l", "dm2l_event"),
    "bt/dm2l/hci_cmd_evt": ("DM2L HCI command/event (src/DM2L/HCI_CMD_EVT)",
                            "bt/dm2l", "hci_cmd_evt"),
    "bt/dm2l/hci_vcmd_vevt": ("DM2L HCI vendor command/event (src/DM2L/HCI_VCMD_VEVT)",
                              "bt/dm2l", "hci_vcmd_vevt"),
    "bt/dm2l/ll": ("DM2L link layer (src/DM2L/LL)",
                   "bt/dm2l", "ll"),
    "bt/dm2l/lm": ("DM2L link manager (src/DM2L/LM)",
                   "bt/dm2l", "lm"),
    "bt/dm2l/dm2l_core": ("DM2L core (src/DM2L)",
                          "bt/dm2l", "dm2l_core"),
    "bt/lc": ("LC — link controller (src/LC)",
              "bt/lc", None),          # band files lc_<band>.S
    "unassigned": ("Unassigned — no module evidence yet",
                   "unassigned", None),  # band files cluster_<band>.S
}

# Anchor-bounded DM2L sub-family regions: (module id, first anchor
# address of the sub-family). Anchors are census functions whose own
# literal pools reference that sub-family's source-file strings; the
# region runs to the next sub-family's first anchor. Computed from
# the image by the analysis in MODULES.md; the first-anchor values
# below are the census anchor minima per family (see MODULES.md §3).
DM2L_SPANS = [
    ("bt/dm2l/dm2l_command", 0x0829B5FC),
    ("bt/dm2l/dm2l_event",   0x0829DC20),
    ("bt/dm2l/hci_cmd_evt",  0x082A386C),
    ("bt/dm2l/hci_vcmd_vevt", 0x082ACEF0),
    ("bt/dm2l/ll",           0x082AEB40),
    ("bt/dm2l/lm",           0x082BB550),
    ("bt/dm2l/dm2l_core",    0x082CFA3C),
]
DM2L_END = 0x082D4D8C          # first LC anchor (LC/bb)
LC_REGION = (0x082D4D8C, 0x08365400)   # LC anchor span (LC core last anchor 0x083653F0)
STARTUP_BLOCK = (0x081CA180, 0x081CA470)  # s865-app-map.md startup block


def family_of(path_str):
    parts = [x for x in path_str.replace("\\", "/").split("/")
             if x not in ("..", ".", "")]
    for root in ("src", "middleware", "kernel", "driver"):
        if root in parts:
            parts = parts[parts.index(root):]
            break
    if parts and parts[0] == "src":
        parts = parts[1:]
    return "/".join(parts[:-1]) if len(parts) > 1 else (parts[0] if parts else "?")


def direct_string_evidence(census, image):
    """addr -> set of original source files referenced from the
    function's own literal pool (word-scan for the string VAs)."""
    seg = image[APP_BASE - FLASH_OF_RAW0: APP_BASE - FLASH_OF_RAW0 + APP_LEN]
    entries = sorted(f["address"] for f in census)

    def containing(addr):
        i = bisect.bisect_right(entries, addr) - 1
        return entries[i] if i >= 0 else None

    strs = {}
    for m in re.finditer(rb"[\x20-\x7e]{4,}", seg):
        strs[APP_BASE + m.start()] = m.group().decode()
    paths = {}
    for va, s in strs.items():
        cp = re.sub(r"^[^A-Za-z./~]*", "", s.strip())
        if re.search(r"\.c$", cp) and ("src" in cp or "/" in cp):
            paths[va] = cp
    out = defaultdict(set)
    for va, p in paths.items():
        needle = struct.pack("<I", va)
        start = 0
        while True:
            i = seg.find(needle, start)
            if i < 0:
                break
            f = containing(APP_BASE + i)
            if f:
                out[f].add(p)
            start = i + 1
    return out


def attribute(addr, direct):
    """-> (module id, grade, basis)"""
    if addr in (0x081CA180, 0x081CA190):
        return ("startup", "known",
                "census 'known'; startup scatter table (s865-app-map.md)")
    if addr == 0x081E64C0:
        return ("nvdm", "known",
                "builder records cite this address; ground-truth test "
                "tools/test_checksum_semantics.py (320/320 records)")
    if addr in direct:
        files = sorted(direct[addr])
        fam = family_of(files[0])
        mod = {"DM2L/LL": "bt/dm2l/ll", "DM2L/LM": "bt/dm2l/lm",
               "DM2L": "bt/dm2l/dm2l_core"}.get(fam)
        if mod:
            return (mod, "evidence",
                    f"own literal pool references {files[0]}")
    if STARTUP_BLOCK[0] <= addr < STARTUP_BLOCK[1]:
        return ("startup", "locality",
                "segment-start startup block (s865-app-map.md: scatter "
                "helpers + __aeabi_dcmp* family)")
    for i, (mod, start) in enumerate(DM2L_SPANS):
        end = DM2L_SPANS[i + 1][1] if i + 1 < len(DM2L_SPANS) else DM2L_END
        if start <= addr < end:
            return (mod, "locality",
                    "link-order locality: inside the anchor-bounded "
                    f"{mod.rsplit('/', 1)[-1]} region (anchors are census "
                    "functions referencing that family's source files)")
    if LC_REGION[0] <= addr < LC_REGION[1]:
        return ("bt/lc", "locality",
                "link-order locality: inside the LC anchor span "
                "(LC sub-family anchors interleave, so no sub-family "
                "attribution is claimed)")
    return ("unassigned", "unassigned",
            "no direct, caller or locality evidence; address-band "
            "cluster file, explicitly unassigned")


def module_file(module, addr):
    """Relative (to src/) file that holds this function."""
    _title, d, stem = MODULES[module]
    if module == "startup":
        return "startup/startup.S" if addr != 0x081CA180 else "startup/scatter_copy.S"
    if module == "nvdm":
        return "nvdm/nvdm_cksum.c"
    if stem:
        return f"{d}/{stem}.S"
    if module == "bt/lc":
        return f"bt/lc/lc_{addr >> 16:04x}.S"
    return f"unassigned/cluster_{addr & ~0x7FFF:08x}.S"


# ---------------------------------------------------------------- parsing
def parse_leaf(path, addr):
    """Split a flat func_<addr>.S into (header fields, body lines)."""
    txt = path.read_text()
    hdr = {}
    for key in ("Behaviour", "Registers", "Naming"):
        m = re.search(rf"^ \* {key}: (.*)$", txt, re.M)
        if m:
            hdr[key.lower()] = m.group(1).strip()
    label = f"func_{addr:08x}"
    lines = txt.splitlines()
    li = next(i for i, ln in enumerate(lines) if ln.strip() == f"{label}:")
    body = []
    for ln in lines[li + 1:]:
        if ln.strip().startswith(".size"):
            break
        if ln.strip().startswith(".global") or ln.strip().startswith(".type"):
            continue                    # alias directives: re-emitted
        if re.match(rf"^[A-Za-z_][\w]*:$", ln.strip()) and ln.strip() != f"{label}:":
            continue                    # alias label line: re-emitted
        body.append(ln)
    # drop leading/trailing blank lines
    while body and not body[0].strip():
        body.pop(0)
    while body and not body[-1].strip():
        body.pop()
    return hdr, body


def namespace_labels(body, addr):
    suf = f"_{addr:08x}"
    out = []
    for ln in body:
        def rep(m):
            name = m.group(1)
            return f".L{name}{suf}" if not name.endswith(suf) else m.group(0)
        out.append(re.sub(r"\.L([A-Za-z0-9_]+)", rep, ln))
    return out


MODULE_PROVENANCE = {
    "startup": "The app segment begins with the reset/startup block "
               "(s865-app-map.md): the scatter-load helpers and the "
               "__aeabi runtime leaves. scatter_copy/scatter_zero are "
               "census-'known'; the remaining leaves sit in the same "
               "block, ahead of all subsystem code.",
    "nvdm": "NVDM record handling. Only the section checksum routine "
            "is in the verified set so far; its identity is proven by "
            "builder records and the 320-record ground-truth test. "
            "Format definitions: src/include/nvdm.h.",
    "bt/dm2l/dm2l_command": "Part of the DM2L Bluetooth controller "
               "block: 551 census functions in the image reference "
               "original source-file path strings from their literal "
               "pools, and those anchors are link-ordered. Members "
               "here sit between this sub-family's first anchor and "
               "the next sub-family's — attribution grade 'locality' "
               "(see decomp/MODULES.md).",
    "bt/dm2l/dm2l_event": "See dm2l_command's provenance note (same "
               "anchor-bounded DM2L block).",
    "bt/dm2l/hci_cmd_evt": "See dm2l_command's provenance note (same "
               "anchor-bounded DM2L block).",
    "bt/dm2l/hci_vcmd_vevt": "See dm2l_command's provenance note "
               "(same anchor-bounded DM2L block).",
    "bt/dm2l/ll": "See dm2l_command's provenance note (same "
               "anchor-bounded DM2L block). One member (0x082BA7FC) "
               "is grade 'evidence': its own literal pool references "
               "src/DM2L/LL/LL_ISO.c.",
    "bt/dm2l/lm": "See dm2l_command's provenance note (same "
               "anchor-bounded DM2L block). One member (0x082C5A2C) "
               "is grade 'evidence': its own literal pool references "
               "src/DM2L/LM/LM_Security.c.",
    "bt/dm2l/dm2l_core": "See dm2l_command's provenance note (same "
               "anchor-bounded DM2L block). One member (0x082D483C) "
               "is grade 'evidence': its own literal pool references "
               "src/DM2L/DM2L_Aws.c.",
    "bt/lc": "The LC (link controller) anchor span, 0x082D4D8C-"
               "0x08365400: LC sub-family anchors (bb/link/sched/"
               "tsvr) interleave across the span, so members are "
               "attributed to LC as a whole (grade 'locality'), in "
               "address-band files. See decomp/MODULES.md.",
    "unassigned": "Functions with no module evidence yet: no source-"
               "file string references of their own, and outside "
               "every anchor-bounded region. Grouped by address band "
               "purely for navigation; the grouping claims nothing "
               "about the original module. See decomp/MODULES.md.",
}


def render_module_file(module, members, names, census):
    title = MODULES[module][0]
    lines = ["/*",
             f" * {title} — restructured module file (decomp/src/{MODULES[module][1]}/).",
             " *",
             f" * {MODULE_PROVENANCE[module]}",
             " *",
             " * Each function keeps its own .text.func_<addr> section;",
             " * tools/pipeline.py byte-compares every section against",
             " * the original image — this file counts only while the",
             " * gate passes (byte PASS 441 / FAIL 0). Generated by",
             " * tools/restructure.py; see decomp/MODULES.md, STYLE.md.",
             " */",
             "    .thumb",
             "    .syntax unified",
             "    .fpu fpv4-sp-d16",
             ""]
    for addr, hdr, body in members:
        nm = names[f"0x{addr:08x}"]
        f = census[addr]
        alias = nm["name"]
        lines += ["/*",
                  f" * {alias} — flash 0x{addr:08X} (app+0x{addr - APP_BASE:X}), "
                  f"{f['size']} bytes, {'leaf' if f['leaf'] else 'non-leaf'}.",
                  " *"]
        if hdr.get("behaviour"):
            lines.append(f" * Behaviour: {hdr['behaviour']}")
        if hdr.get("registers"):
            lines.append(f" * Registers: {hdr['registers']}")
        lines.append(f" * Naming: [{nm['confidence']}] {nm['evidence']}")
        lines += [" */",
                  f"    .section .text.func_{addr:08x}, \"ax\", %progbits",
                  f"    .global {alias}",
                  f"    .type {alias}, %function",
                  f"{alias}:",
                  f"    .global func_{addr:08x}",
                  f"    .type func_{addr:08x}, %function",
                  f"func_{addr:08x}:"]
        lines += namespace_labels(body, addr)
        lines += [f"    .size {alias}, .-{alias}", ""]
    return "\n".join(lines) + "\n"


def main():
    dry = "--dry-run" in sys.argv
    census = {f["address"]: f
              for f in json.loads((DECOMP / "census-s865.json").read_text())["functions"]}
    names = json.loads((DECOMP / "names.json").read_text())
    ledger = json.loads((DECOMP / "ledger.json").read_text())["functions"]
    image = IMAGE.read_bytes()

    flat = sorted(SRC.glob("func_*.S"))
    if not flat:
        print("flat layout not found — already restructured? refusing to run")
        return 1
    byte_addrs = sorted(int(a, 16) for a, r in ledger.items()
                        if r.get("byte_compare") == "PASS")
    assert len(byte_addrs) == 441, len(byte_addrs)
    dec_addrs = sorted(int(p.stem, 16) for p in DECOMPILED.glob("*.c"))
    scope = sorted(set(byte_addrs) | set(dec_addrs) | {0x081E64C0})

    direct = direct_string_evidence(list(census.values()), image)
    attrib = {a: attribute(a, direct) for a in scope}

    manifest = {"version": 1,
                "generated_by": "tools/restructure.py",
                "note": "addr -> candidate file (relative to decomp/src/), "
                        "section symbol, module, attribution grade/basis. "
                        "tools/pipeline.py resolves candidates through "
                        "this manifest; verdicts are unchanged by layout.",
                "functions": {}}
    groups = defaultdict(list)
    for addr in byte_addrs:
        if addr == 0x081CA180:
            continue                    # registered file, moved verbatim
        hdr, body = parse_leaf(SRC / f"func_{addr:08x}.S", addr)
        module = attrib[addr][0]
        groups[module_file(module, addr)].append((addr, hdr, body))
    # "functions" holds CANDIDATES only (the byte-verified set + the
    # NVDM C candidate): an address whose only artefact is a Ghidra
    # readable-C view has nothing compilable to compare, and listing
    # it here would make the pipeline attempt it and record a
    # spurious byte FAIL. Those addresses go to "decompiled_views".
    for addr in scope:
        module, grade, basis = attrib[addr]
        rel = module_file(module, addr)
        symbol = ("nvdm_cksum_section" if addr == 0x081E64C0 else
                  "scatter_copy" if addr == 0x081CA180 else f"func_{addr:08x}")
        entry = {"file": rel, "symbol": symbol, "module": module,
                 "attribution": grade, "basis": basis}
        if addr in byte_addrs or addr == 0x081E64C0:
            manifest["functions"][f"0x{addr:08x}"] = entry
        else:
            entry.pop("symbol")
            entry["file"] = f"decompiled/{MODULES[module][1]}/{addr:08x}.c"
            manifest.setdefault("decompiled_views", {})[f"0x{addr:08x}"] = entry

    if dry:
        for rel, mem in sorted(groups.items()):
            print(rel, len(mem))
        print("manifest entries:", len(manifest["functions"]))
        print(Counter(a[1] for a in attrib.values()))
        return 0

    # write merged module files
    for rel, members in sorted(groups.items()):
        module = attrib[members[0][0]][0]
        out = SRC / rel
        out.parent.mkdir(parents=True, exist_ok=True)
        out.write_text(render_module_file(module, members, names, census))
    # move the registered / hand files verbatim
    (SRC / "startup").mkdir(exist_ok=True)
    (SRC / "nvdm").mkdir(exist_ok=True)
    for old, new in [("scatter_copy.S", "startup/scatter_copy.S"),
                     ("scatter_copy.c", "startup/scatter_copy.c"),
                     ("nvdm_cksum.c", "nvdm/nvdm_cksum.c")]:
        (SRC / old).rename(SRC / new)
    # remove the flat leaves
    for p in flat:
        p.unlink()
    # manifest
    (SRC / "modules.json").write_text(json.dumps(manifest, indent=1, sort_keys=True))
    # decompiled/ into module subdirs + index
    idx = []
    for addr in dec_addrs:
        module = attrib[addr][0]
        dest_dir = DECOMPILED / MODULES[module][1]
        dest_dir.mkdir(parents=True, exist_ok=True)
        (DECOMPILED / f"{addr:08x}.c").rename(dest_dir / f"{addr:08x}.c")
        nm = names.get(f"0x{addr:08x}", {}).get("name", f"fn_{addr:08x}")
        idx.append(f"0x{addr:08X} OK {nm} {MODULES[module][1]}/{addr:08x}.c")
    (DECOMPILED / "index.txt").write_text("\n".join(idx) + "\n")

    # update names.json: source -> merged file, add module/attribution
    for key, nm in names.items():
        addr = int(key, 16)
        if addr in attrib:
            nm["source"] = "src/" + module_file(attrib[addr][0], addr)
            nm["module"] = attrib[addr][0]
            nm["attribution"] = attrib[addr][1]
    (DECOMP / "names.json").write_text(json.dumps(names, indent=1, sort_keys=True))

    print("modules:", Counter(a[0] for a in attrib.values()))
    print("grades:", Counter(a[1] for a in attrib.values()))
    print("files written:", len(groups) + 3, "manifest entries:", len(manifest["functions"]))
    return 0


if __name__ == "__main__":
    sys.exit(main())
