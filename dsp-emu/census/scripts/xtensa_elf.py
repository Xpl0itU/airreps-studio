#!/usr/bin/env python3
"""Minimal ELF32-LE (EM_XTENSA) parser shared by the DSP census tools.

Parses section headers (with names), the dynamic table, RELA relocation
sections and .ctors/.dtors contents for the 11 ET_DYN DSOs embedded in
the AB157x DSP0 segment. No third-party dependencies.
"""
import struct

SHT_DYNAMIC = 6
SHT_RELA = 4
SHT_NOBITS = 8
DT_INIT = 12
DT_INIT_ARRAY = 25
DT_PREINIT_ARRAY = 32
DT_FINI = 13
DT_FINI_ARRAY = 26


def parse_elf(data, base=0):
    """Parse an ELF image held in `data` starting at `base`.
    Returns dict with entry, sections (name/addr/offset/size/type/flags),
    dynamic entries and rela entries."""
    if data[base:base + 4] != b"\x7fELF":
        raise ValueError("not an ELF")
    (e_type, e_machine, _ver, e_entry, _phoff, e_shoff, _flags,
     _ehsize, _phentsize, _phnum, e_shentsize, e_shnum,
     e_shstrndx) = struct.unpack_from("<HHIIIIIHHHHHH", data, base + 16)
    secs = []
    for i in range(e_shnum):
        off = base + e_shoff + i * e_shentsize
        vals = struct.unpack_from("<IIIIIIIIII", data, off)
        secs.append({"name_idx": vals[0], "type": vals[1], "flags": vals[2],
                     "addr": vals[3], "offset": vals[4], "size": vals[5],
                     "link": vals[6]})
    if 0 <= e_shstrndx < len(secs):
        st = secs[e_shstrndx]
        strtab = data[base + st["offset"]: base + st["offset"] + st["size"]]
        for s in secs:
            end = strtab.find(b"\x00", s["name_idx"])
            s["name"] = strtab[s["name_idx"]:end].decode("ascii", "replace")
    else:
        for s in secs:
            s["name"] = ""
    dynamic = {}
    relas = []
    for s in secs:
        if s["type"] == SHT_DYNAMIC:
            for j in range(0, s["size"], 8):
                tag, val = struct.unpack_from("<iI", data,
                                              base + s["offset"] + j)
                dynamic.setdefault(tag, []).append(val)
        elif s["type"] == SHT_RELA:
            for j in range(0, s["size"], 12):
                r_off, r_info, r_add = struct.unpack_from(
                    "<IIi", data, base + s["offset"] + j)
                relas.append({"offset": r_off, "sym": r_info >> 8,
                              "type": r_info & 0xFF, "addend": r_add,
                              "section": s["name"]})
    return {"type": e_type, "machine": e_machine, "entry": e_entry,
            "sections": secs, "dynamic": dynamic, "relas": relas}


def section_bytes(data, sec, base=0):
    if sec["type"] == SHT_NOBITS:
        return b""
    return data[base + sec["offset"]: base + sec["offset"] + sec["size"]]


def words(data, sec, base=0):
    """All aligned 32-bit words of a section's file bytes."""
    b = section_bytes(data, sec, base)
    return [struct.unpack_from("<I", b, i)[0]
            for i in range(0, len(b) - 3, 4)]
