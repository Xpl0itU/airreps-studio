#!/usr/bin/env python3
"""Extract and inventory the Xtensa ELF shared objects embedded in the
AB157x DSP0 segment (FOTA mover segment 0).

Cross-reference: the decompilation track (work/decomp/s865-app-map.md)
found >= 11 ET_DYN / EM_XTENSA ELF objects starting at raw offset
0x5A80C in the S865 image - the DSP/HiFi loadable modules (audio/ANC
libraries loaded by the DSP RTOS at runtime). This tool locates every
ELF header in segment 0, parses section headers + symbol tables, writes
each object to the firmware corpus dir, and emits a JSON inventory
(names, sections, ANC-relevant symbols) next to them.

Usage: python3 extract_dsp_elfs.py [unpacked_raw] [out_dir]
"""
import hashlib, json, os, struct, sys

SEG0_LEN = 0xA8000


def parse_elf(data, base):
    """Parse an ELF32-LE header at data[base:]; return dict or None."""
    if data[base:base + 4] != b"\x7fELF":
        return None
    (e_type, e_machine, _ver, e_entry, _phoff, e_shoff, _flags,
     _ehsize, _phentsize, _phnum, e_shentsize, e_shnum,
     e_shstrndx) = struct.unpack_from("<HHIIIIIHHHHHH", data, base + 16)
    if e_machine != 94:  # EM_XTENSA
        return None
    secs = []
    for i in range(e_shnum):
        off = base + e_shoff + i * e_shentsize
        (name_idx, s_type, _sflags, s_addr, s_off, s_size) = \
            struct.unpack_from("<IIIII", data, off)[:6] if False else \
            struct.unpack_from("<IIIIII", data, off)[:6]
        secs.append({"name_idx": name_idx, "type": s_type, "addr": s_addr,
                     "offset": s_off, "size": s_size})
    # section name string table
    if 0 <= e_shstrndx < len(secs):
        st = secs[e_shstrndx]
        strtab = data[base + st["offset"]: base + st["offset"] + st["size"]]
        for s in secs:
            end = strtab.find(b"\x00", s["name_idx"])
            s["name"] = strtab[s["name_idx"]:end].decode("ascii", "replace")
    extent = 0
    for s in secs:
        if s["type"] != 8:  # not SHT_NOBITS
            extent = max(extent, s["offset"] + s["size"])
    extent = max(extent, e_shoff + e_shnum * e_shentsize)
    # symbols from any SHT_SYMTAB(2)/SHT_DYNSYM(11) + linked strtab
    symbols = []
    for i, s in enumerate(secs):
        if s["type"] in (2, 11):
            # link field: need full section header; re-read sh_link
            off = base + e_shoff + i * e_shentsize
            sh_link = struct.unpack_from("<I", data, off + 24)[0]
            if sh_link >= len(secs):
                continue
            lt = secs[sh_link]
            strs = data[base + lt["offset"]: base + lt["offset"] + lt["size"]]
            for j in range(0, s["size"], 16):
                nidx, val, _sz, info = struct.unpack_from("<IIIB", data,
                                                           base + s["offset"] + j)
                if nidx == 0:
                    continue
                end = strs.find(b"\x00", nidx)
                nm = strs[nidx:end].decode("ascii", "replace")
                if nm:
                    symbols.append({"name": nm, "value": val,
                                    "type": info & 0xF})
    return {"type": e_type, "machine": e_machine, "entry": e_entry,
            "sections": secs, "extent": extent, "symbols": symbols}


def main():
    raw_path = sys.argv[1] if len(sys.argv) > 1 else os.path.expanduser(
        "~/workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw")
    out_dir = sys.argv[2] if len(sys.argv) > 2 else os.path.expanduser(
        "~/workspace/airreps/firmware")
    raw = open(raw_path, "rb").read()
    seg = raw[:SEG0_LEN]
    inventory = []
    pos = 0
    idx = 0
    while True:
        pos = seg.find(b"\x7fELF", pos)
        if pos < 0:
            break
        info = parse_elf(seg, pos)
        if info is None:
            pos += 4
            continue
        blob = seg[pos:pos + info["extent"]]
        anc_syms = [s["name"] for s in info["symbols"]
                    if any(k in s["name"].lower()
                           for k in ("anc", "coef", "fir", "iir", "biquad"))]
        fname = f"dsp0_elf_{idx:02d}_at_0x{pos:05x}.so"
        with open(os.path.join(out_dir, fname), "wb") as f:
            f.write(blob)
        inventory.append({
            "index": idx, "file": fname, "segment0_offset": pos,
            "length": info["extent"],
            "sha256": hashlib.sha256(blob).hexdigest(),
            "elf_type": info["type"], "entry": info["entry"],
            "sections": [{"name": s.get("name", "?"), "type": s["type"],
                          "addr": s["addr"], "size": s["size"]}
                         for s in info["sections"]],
            "anc_related_symbols": anc_syms,
            "symbol_count": len(info["symbols"]),
        })
        print(f"{fname}: len={info['extent']} sections="
              f"{[s.get('name') for s in info['sections']]}")
        if anc_syms:
            print(f"   ANC/coef symbols: {anc_syms}")
        pos += info["extent"]
        idx += 1
    with open(os.path.join(out_dir, "dsp_elf_inventory.json"), "w") as f:
        json.dump(inventory, f, indent=2)
    print(f"{idx} ELF objects extracted; inventory in "
          f"{os.path.join(out_dir, 'dsp_elf_inventory.json')}")


if __name__ == "__main__":
    main()
