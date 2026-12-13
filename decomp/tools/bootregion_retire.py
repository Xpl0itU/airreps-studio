#!/usr/bin/env python3
"""Boot-region hole retirement (evidence side — NOT a build path).

The first S865 capture of flash phys [0, 0x14000) was taken with
the Studio dumper's frame defect (see bootregion_parse.py): the
true byte 255 of every page was absent. bootregion_parse.py +
bootregion_recover.py proved 211 of the 320 missing bytes and
left 109 "ambiguous", each with an enumerated candidate set and
a marked choice in the reconstruction.

The maintainer re-captured the region with the corrected dumper
(Task AY fixed src/lib/dumper.ts and both device models). This
tool cross-checks that re-capture against everything the first
capture established, and — only if every hard check passes —
retires the 109 ambiguous bytes with their true values.

Hard checks (any failure aborts before anything is written):
  * the re-capture is exactly 0x14000 bytes;
  * its registry parses to the same 11 records + terminator as
    the first capture's registry.json;
  * it agrees with the reconstruction at every byte that is not
    a hole (the 81,600 directly-read bytes);
  * it agrees with all 211 proven-recovered hole bytes.

Soft check (recorded, not a gate): for each ambiguous hole,
whether the true byte falls inside the candidate set recorded
by bootregion_recover.py. The sets were predictions, never
proofs, and the 2026-12-13 re-capture showed they are NOT
guaranteed supersets — see the analysis recorded in
doc["recapture"]["candidate_set_analysis"] and in
docs/boot-region-dossier.md §9. A byte outside its set does not
block retirement (the capture's authority rests on the hard
checks above, which are independent of the sets), but every
such byte is flagged per-hole as candidate_set_contained=false
so the record stays honest.

On success the tool writes the true bytes into
reconstruction.bin (which then equals the re-capture exactly)
and updates holes.json: each retired hole keeps its candidate
set and its first-capture choice (as "chosen") and gains
status "recovered", method "recapture", the true value, and
the containment flag. Re-running bootregion_gen.py then folds
the true bytes into the source tree and the ledger.

Usage:
    bootregion_retire.py [--dir decomp/build/bootregion]
        [--capture ~/workspace/airreps/firmware/bootregion_s865_V310.1.865.10_fixed.bin]
        [--check-only]
"""
import argparse
import hashlib
import json
import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
REGION_LEN = 0x14000
SLOT = 0x30

DEFAULT_CAPTURE = (Path.home() / "workspace/airreps/firmware"
                   / "bootregion_s865_V310.1.865.10_fixed.bin")

CANDIDATE_SET_ANALYSIS = (
    "83 of 109 true bytes fell inside their recorded candidate "
    "sets; 26 fell outside, and no proven recovery was wrong "
    "(211/211 confirmed). The 26 misses have two root causes, "
    "both in the candidate-set generators, neither in a recovery "
    "proof. (1) 25 misses are decode-resync sets "
    "(bootregion_recover.py channel 4): the survivor test "
    "anchored on a lattice decoded with the hole byte = 0x00 "
    "(a 16-bit decode) and required the post-hole decode to "
    "re-align with that lattice at the next boundary, plus a "
    "branch-target-in-that-lattice filter. Every candidate "
    ">= 0xE8 — i.e. every value making the halfword at hole-1 a "
    "32-bit Thumb-2 prefix (hw1 >= 0xE800) — shifts the boundary "
    "by 2 and was systematically rejected: all 25 true bytes are "
    "byte #1 or byte #3 of a 32-bit instruction (sub.w, str.w, "
    "ldr.w, bl, bne.w, bfc, strd...), and every affected set "
    "caps at 0xE5..0xE7. The sets were labelled "
    "decode-consistent survivors; they were not the full "
    "decode-consistent superset. (2) 1 miss is the hand-narrowed "
    "pool set at 0x0A3FF ({0x14, 0x40, 0xA2}): the true byte is "
    "0xA0 — the pool word is 0xA0070800, an address in the "
    "0xA007xxxx MMIO block (loaded by the ldr at phys 0x0A3DE); "
    "the hand list simply missed the 0xA0 address space the "
    "firmware also uses. Corroboration that the re-capture, not "
    "the sets, is right at these 26 bytes: the capture agrees "
    "with the reconstruction at all 81,600 non-hole bytes and "
    "with all 211 proven bytes, its registry is byte-identical, "
    "and the 26 true bytes decode into coherent wide "
    "instructions whose BL/B.W targets land on census function "
    "starts or valid true-lattice starts."
)


def parse_registry(region):
    records = []
    for k in range(REGION_LEN // SLOT):
        off = k * SLOT
        if region[off:off + 8] == b"DUMMYEND":
            return records, k
        records.append({
            "id": struct.unpack_from("<I", region, off)[0],
            "base": struct.unpack_from("<I", region, off + 0x0C)[0],
            "size": struct.unpack_from("<I", region, off + 0x14)[0],
        })
    raise ValueError("no DUMMYEND terminator in capture registry")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--dir", type=Path,
                    default=HERE.parent / "build" / "bootregion")
    ap.add_argument("--capture", type=Path, default=DEFAULT_CAPTURE)
    ap.add_argument("--check-only", action="store_true",
                    help="verify only; write nothing")
    args = ap.parse_args()

    capture = args.capture.read_bytes()
    recon = (args.dir / "reconstruction.bin").read_bytes()
    doc = json.loads((args.dir / "holes.json").read_text())
    registry = json.loads((args.dir / "registry.json").read_text())
    holes = {h["offset"]: h for h in doc["holes"]}
    sha = hashlib.sha256(capture).hexdigest()

    def fail(msg):
        print(f"RETIRE REFUSED: {msg}")
        return 1

    # --- hard checks -------------------------------------------------
    if len(capture) != REGION_LEN:
        return fail(f"capture length 0x{len(capture):x} != 0x{REGION_LEN:x}")
    records, term_slot = parse_registry(capture)
    want = [{"id": r["id"], "base": r["base"], "size": r["size"]}
            for r in registry["records"]]
    if records != want or term_slot != registry["terminator"]["slot"]:
        return fail("capture registry does not match the first capture's "
                    f"registry (records equal: {records == want}, "
                    f"terminator slot {term_slot} vs "
                    f"{registry['terminator']['slot']})")
    print(f"registry: 11 records identical, terminator at slot {term_slot}")

    outside = [i for i in range(REGION_LEN)
               if capture[i] != recon[i] and i not in holes]
    if outside:
        return fail(f"{len(outside)} diffs outside hole positions, "
                    f"first at 0x{outside[0]:05x}")
    print("non-hole bytes: capture == reconstruction at all "
          f"{REGION_LEN - len(holes)} positions")

    proven = [(o, h) for o, h in sorted(holes.items())
              if h["status"] == "recovered"]
    bad = [(o, h["value"], capture[o]) for o, h in proven
           if capture[o] != h["value"]]
    if bad:
        return fail(f"{len(bad)} proven bytes contradicted, first: "
                    f"0x{bad[0][0]:05x} proven 0x{bad[0][1]:02x} "
                    f"capture 0x{bad[0][2]:02x}")
    print(f"proven bytes: {len(proven)}/{len(proven)} agree")

    # --- soft check + retirement ------------------------------------
    amb = [(o, h) for o, h in sorted(holes.items())
           if h["status"] == "ambiguous"]
    contained, outside_set, choice_right = [], [], 0
    region = bytearray(recon)
    for o, h in amb:
        true = capture[o]
        inside = h.get("candidates") is not None and true in h["candidates"]
        (contained if inside else outside_set).append(o)
        if true == h["value"]:
            choice_right += 1
        h["chosen"] = h["value"]
        h.update(status="recovered", method="recapture", value=true,
                 candidate_set_contained=inside,
                 evidence=[f"corrected re-capture {args.capture.name} "
                           f"(sha256 {sha[:16]}...)"])
        region[o] = true
    print(f"ambiguous bytes: {len(amb)} retired; candidate-set "
          f"containment {len(contained)}/{len(amb)}; first-capture "
          f"choices already right: {choice_right}/{len(amb)}")
    if outside_set:
        print("outside their candidate sets (see analysis): "
              + ", ".join(f"0x{o:05x}" for o in outside_set))
    assert bytes(region) == capture, "retired reconstruction != capture"

    doc["recapture"] = {
        "file": args.capture.name,
        "sha256": sha,
        "registry_identical": True,
        "non_hole_agreement": REGION_LEN - len(holes),
        "proven_agreement": f"{len(proven)}/{len(proven)}",
        "ambiguous_retired": len(amb),
        "candidate_set_contained": len(contained),
        "candidate_set_outside": len(outside_set),
        "candidate_set_outside_offsets":
            [f"0x{o:05x}" for o in outside_set],
        "first_capture_choices_right": choice_right,
        "candidate_set_analysis": CANDIDATE_SET_ANALYSIS,
    }
    if args.check_only:
        print("--check-only: nothing written")
        return 0
    (args.dir / "reconstruction.bin").write_bytes(bytes(region))
    (args.dir / "holes.json").write_text(json.dumps(doc, indent=1) + "\n")
    print(f"wrote reconstruction.bin (== re-capture, sha256 {sha[:16]}...) "
          "and updated holes.json")
    return 0


if __name__ == "__main__":
    sys.exit(main())
