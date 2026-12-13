#!/usr/bin/env python3
"""Boot-region intake parser (evidence side — NOT a build path).

Reads a Studio dumper capture of flash phys [0, 0x14000) from an
AB1571AM bud (the region no FOTA package contains: the resource
registry page + the first-stage bootloader), undoes the dumper's
frame defect, parses the resource registry against the format the
app's registry code actually implements (build_index 0x081E5AC8,
search 0x081E5A68, get_base 0x081E5BF8, get_size 0x081E5C20 in the
stock S865 CM4 image), and emits:

  * reconstruction.bin — the region as the firmware sees it, with
    every unrecoverable byte marked in holes.json (placeholder 0);
  * holes.json — one entry per byte the capture does not contain,
    with its recovery status/method;
  * registry.json — the parsed record listing (the source asset
    decomp/src/data/bootregion-registry.json is generated from
    this by bootregion_gen.py; this tool never writes src/).

THE FRAME DEFECT (measured, 2026-12-13): the Studio dumper
(src/lib/dumper.ts) parses the RACE STORAGE_READ_PAGE (0x0403)
response as a 7-byte header [status, storageType, pageCount,
addr(4)] + 256 data bytes. Real hardware returns an 8-byte header
(the extra byte, value 0x00 in all 320 pages of the reference
capture, sits between the address field and the data). The
virtual device (emulator/virtualDevice.ts) models the same
7-byte layout the library assumes, so the library's own tests
cannot see the defect. Net effect on every page of every real
capture: byte 0 is the spurious header byte (0x00), bytes 1..255
are the true page bytes 0..254, and the true byte 255 of each
page is absent from the file. 320 bytes of the region are
therefore not in the capture at all and are recovered by the
rules below (and, for code bytes, by bootregion_recover.py).

Recovery rules applied here (decode-constraint recovery of code
bytes lives in bootregion_recover.py):
  R1 erased extent — a hole inside a maximal run of 0xFF known
     bytes is 0xFF (an erased flash page is erased at every
     byte; the run is measured, not assumed).
  R2 constant extent — a hole inside a maximal run (>= 16 bytes)
     of one repeated known byte value takes that value.
  R3 registry tiling — the hole at phys 0xFF is the top byte of
     registry record slot 5's base field. All 256 candidate
     values are tried; a value is accepted only if it makes the
     record's base an XIP-form flash address AND the completed
     record set's flash spans tile [0x1000, 0x800000) with no
     gaps and no overlaps (the registry page itself, [0, 0x1000),
     is the one span no record covers — cf. range_check's
     first-page special case in the app). Exactly one value
     (0x08) satisfies this; the tool proves it by enumeration
     rather than asserting it.

Registry format (reconciled code + capture; the dossier's static
reconstruction in docs/boot-region-dossier.md §2 had the field
offsets right — +0x00 id, +0x0C base, +0x14 size — and the
terminator as the first slot whose first eight bytes are the
ASCII string "DUMMYEND", i.e. word0 0x4D4D5544 / word1
0x444E4559):

  slot k at phys k*0x30, k = 0..84, window [0, 0xFF0)
  +0x00 u32 id (sort/search key, unique)
  +0x0C u32 base (XIP-form address: 0x08000000 + phys)
  +0x14 u32 size in bytes
  all other fields are zero in the reference capture (asserted
  below; a capture that violates this fails intake loudly).

Acceptance (the dossier §8 step-1 criteria, mechanised):
terminator found; ids unique; registered set {0,1,3,4,8,9} a
subset of the record ids; every app consumer key
{0,1,3,4,6,7,8,9,15} present or explicitly explained; every
record's [base, base+size) inside the 8 MiB flash window.

Usage:
    bootregion_parse.py [--dump PATH] [--out DIR]
Default dump: ~/workspace/airreps/firmware/bootregion_s865_V310.1.865.10.bin
Default out:  decomp/build/bootregion/
"""
import argparse
import hashlib
import json
import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
REGION_LEN = 0x14000
PAGE = 0x100
XIP = 0x08000000
FLASH_LEN = 0x800000
SLOT = 0x30
WINDOW = 0xFF0
MAGIC0 = 0x4D4D5544  # "DUMM"
MAGIC1 = 0x444E4559  # "YEND"
REGISTERED = {0, 1, 3, 4, 8, 9}
CONSUMER_KEYS = {0, 1, 3, 4, 6, 7, 8, 9, 15}

DEFAULT_DUMP = (Path.home() / "workspace/airreps/firmware"
                / "bootregion_s865_V310.1.865.10.bin")
DEFAULT_OUT = HERE.parent / "build" / "bootregion"


def require(ok, message):
    if not ok:
        raise ValueError(message)


def u32(buf, off):
    return struct.unpack_from("<I", buf, off)[0]


def frame_correct(dump: bytes):
    """Undo the dumper frame defect. Returns (region, hole_offsets)
    where region is a bytearray with holes left as 0 placeholders."""
    require(len(dump) == REGION_LEN,
            f"capture length 0x{len(dump):x} != 0x{REGION_LEN:x}")
    region = bytearray(REGION_LEN)
    holes = []
    for page in range(REGION_LEN // PAGE):
        base = page * PAGE
        require(dump[base] == 0x00,
                f"page 0x{page:02x}: leading byte 0x{dump[base]:02x} != "
                "0x00 — the frame-defect model does not hold for this "
                "capture; refusing to guess")
        region[base:base + PAGE - 1] = dump[base + 1:base + PAGE]
        holes.append(base + PAGE - 1)
    return region, holes


def maximal_runs(region, holes, value):
    """Maximal [start, end) runs of `value` over known bytes; holes
    do not count as the value but do not break a run either (they
    are unknowns inside it — the caller's rule decides)."""
    runs = []
    start = None
    for i in range(REGION_LEN + 1):
        is_val = i < REGION_LEN and i not in holes and region[i] == value
        if is_val and start is None:
            start = i
        elif not is_val and start is not None:
            # a run ends at a known non-value byte or at a hole that
            # is followed (eventually) by a known non-value byte;
            # simplest sound rule: holes extend the run, a known
            # non-value byte closes it.
            if i < REGION_LEN and i in holes:
                continue
            runs.append((start, i))
            start = None
    if start is not None:
        runs.append((start, REGION_LEN))
    return runs


def parse_registry(region):
    records = []
    terminator_slot = None
    for k in range(WINDOW // SLOT):
        off = k * SLOT
        w0, w1 = u32(region, off), u32(region, off + 4)
        if w0 == MAGIC0 and w1 == MAGIC1:
            terminator_slot = k
            break
        rec = {
            "slot": k,
            "phys": off,
            "id": w0,
            "base": u32(region, off + 0x0C),
            "size": u32(region, off + 0x14),
        }
        others = [u32(region, off + o) for o in (0x04, 0x08, 0x10, 0x18,
                                                 0x1C, 0x20, 0x24, 0x28)]
        rec["other_fields_zero"] = all(v == 0 for v in others)
        records.append(rec)
    return records, terminator_slot


def spans_tile(records, skip_hole_fix=None):
    """Flash spans [base-XIP, +size) of all records whose base is
    XIP-form, sorted; returns (gaps, overlaps) against the target
    coverage [0x1000, 0x800000)."""
    spans = []
    for r in records:
        base = r["base"]
        if skip_hole_fix is not None and r["slot"] == 5:
            base = skip_hole_fix
        if XIP <= base < XIP + FLASH_LEN:
            spans.append((base - XIP, base - XIP + r["size"], r["id"]))
    spans.sort()
    gaps, overlaps = [], []
    cur = 0x1000
    for lo, hi, rid in spans:
        if lo > cur:
            gaps.append((cur, lo))
        elif lo < cur:
            overlaps.append((lo, cur, rid))
        cur = max(cur, hi)
    if cur < FLASH_LEN:
        gaps.append((cur, FLASH_LEN))
    return gaps, overlaps


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--dump", type=Path, default=DEFAULT_DUMP)
    ap.add_argument("--out", type=Path, default=DEFAULT_OUT)
    args = ap.parse_args()

    dump = args.dump.read_bytes()
    digest = hashlib.sha256(dump).hexdigest()
    region, holes = frame_correct(dump)
    hole_set = set(holes)
    hole_info = {h: {"offset": h, "page": h // PAGE, "status": "pending",
                     "method": None, "value": None, "candidates": None}
                 for h in holes}

    # R1/R2: extent rules over known bytes.
    for value, method in ((0xFF, "erased-extent"), (0x00, "constant-extent")):
        for lo, hi in maximal_runs(region, hole_set, value):
            if hi - lo < 16:
                continue
            for h in holes:
                if lo <= h < hi and hole_info[h]["status"] == "pending":
                    hole_info[h].update(status="recovered", method=method,
                                         value=value)
                    region[h] = value

    # Registry parse (record slot 5's base still has its hole byte
    # as placeholder 0 at this point if R1/R2 did not claim it).
    records, term_slot = parse_registry(region)
    require(term_slot is not None, "no DUMMYEND terminator found")

    # R3: the phys-0xFF hole is record slot 5's base top byte.
    h_ff = 0xFF
    if hole_info[h_ff]["status"] == "pending":
        good = []
        for cand in range(256):
            fixed = (region[0xFC] | region[0xFD] << 8 | region[0xFE] << 16
                     | cand << 24)
            gaps, overlaps = spans_tile(records, skip_hole_fix=fixed)
            if not gaps and not overlaps and XIP <= fixed < XIP + FLASH_LEN:
                good.append(cand)
        require(len(good) == 1,
                f"tiling rule not decisive for the 0xFF hole: {good}")
        hole_info[h_ff].update(status="recovered", method="registry-tiling",
                               value=good[0], candidates=[good[0]])
        region[h_ff] = good[0]
        records, term_slot = parse_registry(region)

    # Acceptance.
    ids = [r["id"] for r in records]
    require(len(ids) == len(set(ids)), f"duplicate ids: {ids}")
    require(REGISTERED <= set(ids),
            f"registered set {sorted(REGISTERED)} not a subset of {ids}")
    unexplained = CONSUMER_KEYS - set(ids)
    require(not unexplained, f"consumer keys missing: {unexplained}")
    for r in records:
        require(r["other_fields_zero"],
                f"slot {r['slot']}: non-zero field outside id/base/size")
        require(XIP <= r["base"] < XIP + FLASH_LEN,
                f"slot {r['slot']}: base 0x{r['base']:08x} not XIP flash")
        require(r["base"] - XIP + r["size"] <= FLASH_LEN,
                f"slot {r['slot']}: span overruns the flash window")
    gaps, overlaps = spans_tile(records)
    require(not gaps and not overlaps,
            f"flash spans do not tile: gaps={gaps} overlaps={overlaps}")
    term = {"slot": term_slot, "phys": term_slot * SLOT}
    term_tail = region[term_slot * SLOT + 8:(term_slot + 1) * SLOT]
    require(all(b == 0 for b in term_tail),
            "terminator slot has non-zero bytes past the magic pair")

    args.out.mkdir(parents=True, exist_ok=True)
    (args.out / "reconstruction.bin").write_bytes(bytes(region))
    (args.out / "holes.json").write_text(json.dumps(
        {"capture_sha256": digest,
         "holes": [hole_info[h] for h in holes]}, indent=1) + "\n")
    (args.out / "registry.json").write_text(json.dumps(
        {"capture_sha256": digest, "terminator": term,
         "records": records}, indent=1) + "\n")

    print(f"capture sha256 {digest}")
    print(f"terminator at slot {term_slot} (phys 0x{term['phys']:03x})")
    print(f"{'slot':>4} {'id':>4} {'base':>10} {'size':>10}  span (phys)")
    for r in records:
        lo = r["base"] - XIP
        print(f"{r['slot']:>4} {r['id']:>4} 0x{r['base']:08x} "
              f"0x{r['size']:08x}  [0x{lo:06x}, 0x{lo + r['size']:06x})")
    rec_holes = [h for h in holes if hole_info[h]["status"] == "recovered"]
    pen_holes = [h for h in holes if hole_info[h]["status"] != "recovered"]
    print(f"holes: {len(rec_holes)} recovered at intake, "
          f"{len(pen_holes)} pending decode recovery")
    return 0


if __name__ == "__main__":
    sys.exit(main())
