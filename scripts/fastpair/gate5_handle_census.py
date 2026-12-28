"""Task KX gate 5: the stock handle-map census (RESULTS-KX item 2).

Scans each stock image for GATT value-attribute records in the
formed-list record shape the walker consumes: a 16-byte record
{u8 properties, u16 handle, u16 uuid, 3 zero pad bytes, u32
type-descriptor pointer into the model's descriptor family, u32
trailing word}. The descriptor family is anchored on each model's
characteristic-declaration descriptor (the 0x2803 descriptor the
census located: 865 0x0832C191, 705 0x0832408D, 605 0x08327FA9,
thumb-bit forms); candidate descriptors are the image positions
carrying the stock descriptor prefix, and a record counts only
when its descriptor pointer names one of them.

The attested map is identical on all three models and tops out
at 0x72 (the DIS span); the module's block 0x00C0-0x00C8 sits
0x4D handles above the highest attested allocation, and stock
has no runtime handle allocator (services register with
pre-assigned handles - RESULTS-JL E2 / RESULTS-KX item 2), so
the block is confirmed collision-free against every
statically-defined allocation. Runtime-formed services cannot
be excluded from held evidence alone; that caveat is recorded
in fastpair.h with the block.
"""
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from fp_harness_common import Results

MODELS = {
    "865": ("/home/hatch/workspace/airreps/firmware/"
            "unpacked_V310.1.865.10_fota.bin.raw", 0x08122000,
            0x0832C191),
    "705": ("/home/hatch/workspace/airreps/firmware/"
            "unpacked_V310.1.705.59_fota.bin.raw", 0x08122000,
            0x0832408D),
    "605": ("/home/hatch/workspace/airreps/firmware/"
            "unpacked_V310.1.605.27_fota.bin.raw", 0x0810C000,
            0x08327FA9),
}
DESC_PREFIX = bytes.fromhex("00fb349b5f80000080001000")
FP_LO, FP_HI = 0x00C0, 0x00C8

EXPECTED = {
    0x05: {0x2A01}, 0x09: {0x2AA6}, 0x13: {0x2A05},
    0x17: {0x2B29}, 0x19: {0x2B3A}, 0x1B: {0x2B2A},
    0x33: {0x2A19},
    0x64: {0x2A24}, 0x66: {0x2A25}, 0x68: {0x2A26},
    0x6A: {0x2A27}, 0x6C: {0x2A28}, 0x6E: {0x2A29},
    0x70: {0x2A2A}, 0x72: {0x2A50},
}


def census(img, base, anchor):
    # Candidate type descriptors: image positions carrying the
    # stock descriptor prefix, within the family window of the
    # model's anchor descriptor; stored form carries the thumb bit.
    tds = set()
    start = 0
    while True:
        i = img.find(DESC_PREFIX, start)
        if i < 0:
            break
        addr = base + i
        if anchor - 0x81 <= addr + 1 <= anchor + 0x120:
            tds.add(addr + 1)
        start = i + 1
    hits = {}
    for td in tds:
        needle = struct.pack("<I", td)
        start = 0
        while True:
            pos = img.find(needle, start)
            if pos < 8:
                break
            start = pos + 1
            rec = pos - 8
            handle, uuid = struct.unpack_from("<HH", img, rec + 1)
            if handle == 0 or handle > 0x200 or uuid == 0:
                continue
            if img[rec + 5:rec + 8] != b"\x00\x00\x00":
                continue
            hits.setdefault(handle, set()).add(uuid)
    return hits


def main():
    res = Results("KX gate 5: stock handle-map census")
    for name, (path, base, anchor) in MODELS.items():
        img = open(path, "rb").read()
        hits = census(img, base, anchor)
        res.check("S%s: attested value-attribute map matches the "
                  "recorded census exactly" % name,
                  hits == EXPECTED,
                  "got %s" % {hex(k): [hex(u) for u in sorted(v)]
                              for k, v in sorted(hits.items())})
        res.check("S%s: highest attested handle is 0x72 (DIS span)"
                  % name,
                  max(hits) == 0x72)
        res.check("S%s: FP block 0xC0-0xC8 disjoint from every "
                  "attested allocation" % name,
                  all(not (FP_LO <= hdl <= FP_HI) for hdl in hits))
    res.check("FP block sits 0x4D handles above the highest "
              "attested allocation (0xC0 - 0x72 - 1)",
              FP_LO - 0x72 - 1 == 0x4D)
    ok = res.summary()
    if ok:
        print("VERDICT: handle block 0x00C0-0x00C8 CONFIRMED "
              "collision-free against every statically-defined "
              "stock allocation on all three models.")
    return 0 if ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
