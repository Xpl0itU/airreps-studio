#!/usr/bin/env python3
"""Build the seed sets for the full DSP instruction census.

Seed sources
------------
Main image (S865 primary; S705/S605 deltas reuse the ENTRY scan):
  * decomp-track function list (dsp-emu/ghidra_out/main_funcs.txt)
  * ANC-path function list (dsp-emu/ghidra_out/anc_funcs.txt)
  * raw ENTRY (a1) byte-pattern scan of the code region
  * static pointer scan: aligned words whose value, under each proven
    runtime-view delta, lands inside the code region (address-taken
    functions: vtables, callback tables, registration structs)
  * the region start itself (reset/window code at 0x120, vectors at 0)

DSOs (per ELF, vaddr space):
  * ELF entry point, DT_INIT / DT_INIT_ARRAY / DT_FINI_ARRAY targets
  * prior Ghidra function lists (dsp-emu/ghidra_out/dso/*.txt)
  * .ctors/.dtors contents, RELA addends and stored relocation words
    pointing into .text
  * static pointer scan of every PROGBITS section for words that
    point into .text (function-pointer tables in .data/.got)

Outputs JSON files into census/tables/seeds/.
"""
import json
import re
import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DSP = HERE.parent.parent                      # dsp-emu/
WORK = DSP.parent
FIRMWARE = WORK.parent / "firmware"
OUT = HERE.parent / "tables" / "seeds"
OUT.mkdir(parents=True, exist_ok=True)
sys.path.insert(0, str(HERE))
from xtensa_elf import parse_elf, section_bytes, words, DT_INIT, \
    DT_INIT_ARRAY, DT_FINI_ARRAY

MAIN_REGION = (0x120, 0x5A80C)
VIEW_DELTAS = (0x08014000, 0x08010000, 0x841F0000)
GHIDRA_DSO_BASE = 0x10000


def entry_scan(data, lo, hi):
    """Xtensa ENTRY a1 encodings: byte0=0x36, byte1 low nibble = 1."""
    out = []
    for off in range(lo, hi - 2):
        if data[off] == 0x36 and (data[off + 1] & 0x0F) == 0x01:
            out.append(off)
    return out


def main_seeds(binpath, funcs_txt=None, anc_txt=None):
    data = Path(binpath).read_bytes()
    lo, hi = MAIN_REGION
    funcs, extras = set(), set()
    if funcs_txt and Path(funcs_txt).exists():
        for line in Path(funcs_txt).read_text().splitlines():
            m = re.match(r"FUNC ([0-9a-fA-F]+)", line.strip())
            if m:
                funcs.add(int(m.group(1), 16))
    if anc_txt and Path(anc_txt).exists():
        for line in Path(anc_txt).read_text().splitlines():
            line = line.strip()
            if line:
                funcs.add(int(line, 16))
    entries = set(entry_scan(data, lo, hi))
    extras |= entries
    # static pointer scan over the whole segment-0 image (incl. the
    # header/vector area and the DSO area is excluded by the region test)
    ptr_seeds = set()
    for off in range(0, len(data) - 3, 4):
        w = struct.unpack_from("<I", data, off)[0]
        for d in VIEW_DELTAS:
            t = w - d
            if lo <= t < hi:
                ptr_seeds.add(t)
    extras |= ptr_seeds
    extras.add(0x0)
    extras.add(lo)
    return data, sorted(funcs), sorted(extras - funcs), \
        {"entry_scan": len(entries), "pointer_scan": len(ptr_seeds)}


def dso_seeds(so_path, prior_txt=None):
    data = Path(so_path).read_bytes()
    elf = parse_elf(data)
    secs = {s["name"]: s for s in elf["sections"]}
    text = secs[".text"]
    tlo, thi = text["addr"], text["addr"] + text["size"]

    def in_text(v):
        return tlo <= v < thi

    funcs, extras = set(), set()
    if elf["entry"] and in_text(elf["entry"]):
        funcs.add(elf["entry"])
    if prior_txt and Path(prior_txt).exists():
        for line in Path(prior_txt).read_text().splitlines():
            m = re.match(r"FUNC ([0-9a-fA-F]+)", line.strip())
            if m:
                v = int(m.group(1), 16) - GHIDRA_DSO_BASE
                if in_text(v):
                    funcs.add(v)
    # ENTRY (a1) pattern scan of .text: catches functions reachable
    # only through registration/indirect calls that no static pointer
    # in this ELF names.
    text_bytes = section_bytes(data, text)
    ent = set()
    for i in range(len(text_bytes) - 2):
        if text_bytes[i] == 0x36 and (text_bytes[i + 1] & 0x0F) == 0x01:
            ent.add(text["addr"] + i)
    extras |= ent
    dyn = elf["dynamic"]
    for tag in (DT_INIT,):
        for v in dyn.get(tag, []):
            if in_text(v):
                funcs.add(v)
    for tag in (DT_INIT_ARRAY, DT_FINI_ARRAY):
        for arr in dyn.get(tag, []):
            # value is the vaddr of an array; its size tag follows in
            # DT_INIT_ARRAYSZ (27) / FINI_ARRAYSZ (28); scan the section
            # that contains it instead (simpler and complete).
            pass
    for name in (".ctors", ".dtors", ".init_array", ".fini_array"):
        if name in secs:
            for w in words(data, secs[name]):
                if in_text(w):
                    funcs.add(w)
    rela_hits = 0
    for r in elf["relas"]:
        if in_text(r["addend"]):
            extras.add(r["addend"])
            rela_hits += 1
    # pointer scan: every word of every PROGBITS section + stored words
    # at relocation offsets
    ptr_hits = set()
    for s in elf["sections"]:
        if s["type"] == 1 and s["size"]:  # SHT_PROGBITS
            for w in words(data, s):
                if in_text(w):
                    ptr_hits.add(w)
    extras |= ptr_hits
    counts = {"rela_addend_seeds": rela_hits,
              "pointer_scan_seeds": len(ptr_hits),
              "entry_scan_seeds": len(ent),
              "elf_entry": elf["entry"]}
    return elf, sorted(funcs), sorted(extras - funcs), counts


def main():
    jobs = []
    s865 = FIRMWARE / "dsp0_s865_V310.1.865.10.CC.bin"
    data, funcs, extras, counts = main_seeds(
        s865, DSP / "ghidra_out/main_funcs.txt",
        DSP / "ghidra_out/anc_funcs.txt")
    (OUT / "main_s865.json").write_text(json.dumps({
        "image": "main_s865", "kind": "raw",
        "file": str(s865), "region": [0x0, MAIN_REGION[1]],
        "census_region": list(MAIN_REGION),
        "func_seeds": funcs, "extra_seeds": extras,
        "seed_counts": counts}, indent=1))
    jobs.append(("main_s865", len(funcs), len(extras), counts))

    for tag, fname in (("main_s705", "dsp0_s705_V310.1.705.59.CC.bin"),
                       ("main_s605", "dsp0_s605_V310.1.605.27.CC.bin")):
        p = FIRMWARE / fname
        if p.exists():
            _, f2, e2, c2 = main_seeds(p)
            (OUT / f"{tag}.json").write_text(json.dumps({
                "image": tag, "kind": "raw", "file": str(p),
                "region": [0x0, MAIN_REGION[1]],
                "census_region": list(MAIN_REGION),
                "func_seeds": f2, "extra_seeds": e2,
                "seed_counts": c2}, indent=1))
            jobs.append((tag, len(f2), len(e2), c2))

    inv = json.loads((FIRMWARE / "dsp_elf_inventory.json").read_text())
    for item in inv:
        so = FIRMWARE / item["file"]
        prior = DSP / "ghidra_out/dso" / (item["file"][:-3] + ".txt")
        elf, f3, e3, c3 = dso_seeds(so, prior)
        text = {s["name"]: s for s in elf["sections"]}[".text"]
        name = f"dso{item['index']:02d}"
        (OUT / f"{name}.json").write_text(json.dumps({
            "image": name, "kind": "elf", "file": str(so),
            "ghidra_base": GHIDRA_DSO_BASE,
            "text_vaddr": [text["addr"], text["addr"] + text["size"]],
            "text_fileoff": text["offset"],
            "func_seeds": f3, "extra_seeds": e3,
            "seed_counts": c3}, indent=1))
        jobs.append((name, len(f3), len(e3), c3))

    for name, nf, ne, c in jobs:
        print(f"{name}: func_seeds={nf} extra_seeds={ne} {c}")


if __name__ == "__main__":
    main()
