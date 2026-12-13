#!/usr/bin/env python3
"""Boot-region hole recovery (evidence side — NOT a build path).

The Studio capture of flash phys [0, 0x14000) lacks the true byte
255 of every 256-byte page (see bootregion_parse.py: the dumper's
frame defect). bootregion_parse.py recovers the holes that extent
rules and the registry tiling decide. This tool attacks the rest
with the channels below. A hole is marked "recovered" ONLY when
the evidence admits exactly one value under a stated mechanical
rule; anything else stays "ambiguous" with its surviving
candidate set recorded, so the residual uncertainty of the
reconstruction is exactly enumerable (and a re-capture with the
corrected dumper can be cross-checked against every proven byte
and every candidate set).

KNOWN FLAW in the candidate sets (found by the 2026-12-13
re-capture, which confirmed all 211 proven bytes but landed
outside 26 of the 109 sets — full analysis in
bootregion_retire.py / the dossier §9): the sets are NOT
guaranteed supersets. Channel 4's survivor test anchors on a
lattice decoded with the hole byte = 0x00 and rejects any
candidate that shifts the decode boundary — systematically
excluding every value >= 0xE8 (32-bit Thumb-2 prefixes), which
is exactly where 25 of the 26 true bytes lived; and the
hand-narrowed POOL_AMBIGUOUS list missed the 0xA0 MMIO address
space (1 miss). Treat the sets as a heuristic prediction, never
as a bound on the truth; a re-capture remains the only
settlement. Do not "fix" a future capture to fit these sets.

Channels, in order:

  corpus-match — the 33-byte context around the hole (16 known
    bytes each side) is searched in every other corpus image
    (the S865/S705/S605 app images share the IoT SDK's library
    code with the bootloader). Recovered only if every
    occurrence in every image agrees on the missing byte. The
    reconstruction itself is searched too, but an occurrence at
    the hole's own offset (its placeholder byte) never counts.

  string-forced — holes inside the rodata string table
    [0x918C, 0x9EA0). Each rule below names the hole, the exact
    left/right fragments the reconstruction must show, and the
    value; the tool verifies the fragments before applying.
    The completions are forced by the string itself: an English
    word or format token with exactly one possible character
    ("record_" + d + "ata", "proc" + e + "ss", "versi" + o + "n",
    "dat" + a, "ba" + s + "ic", "pa" + r + "tition",
    "addres" + s, "a" + d + "dr", "record_data" + ':'), or the
    NUL terminator of a complete CRLF-terminated string sitting
    immediately before the next string's first byte (the byte
    cannot be a printable character: the table is
    NUL-terminated throughout, and a printable byte would merge
    two complete log lines into one string with no terminator
    between them). Two string holes are NOT forced and stay
    ambiguous with restricted candidate sets: 0x94FF
    (sentence-final '.' or '!' before CRLF) and 0x9DFF (the
    separator between "bl_fota_move_data() failed." and
    "err:%x": NUL — two adjacent strings — or ' ').

  pool-usage — holes that are the top byte of a literal-pool
    word. Decided by the referencing instruction's usage:
    * 0xBFFF: the word (low bytes 0x020000) is loaded by 11
      sites that all dereference it with offsets 0x200..0x304
      in read-modify-write bitfield sequences — a peripheral
      register block. The only candidate that is a mapped
      register block containing the app's known CKSYS
      clock-switch register (0xA2020250 = base + 0x250) is
      0xA2020000 -> top byte 0xA2. RECOVERED.
    * 0x49FF, 0x74FF, 0x77FF, 0xA3FF: usage narrows the word
      to a mapped address space or a small constant but does
      not decide it; they stay ambiguous with the narrowed
      candidate sets recorded ({0x00, 0x04, 0x08, 0x14} top
      bytes, resp. {0x14, 0x40, 0xA2} for 0xA3FF, whose word is
      dereferenced at word and word-0x800).

  decode-resync (candidate generation only) — for the remaining
    code holes: a candidate byte survives if decoding the
    placeholder lattice window with that byte reproduces every
    lattice instruction outside the hole's own instruction
    exactly and lands on the right anchor, with branch targets
    on lattice boundaries. Thumb-2's encoding density means
    this alone leaves ~200 survivors for a 16-bit opcode byte —
    it is recorded as the candidate set, NOT as a recovery.
    The reconstruction's chosen byte for an ambiguous hole is
    the first survivor, or the unanimous vote of a shorter
    (8+8) corpus context when that vote exists and is among
    the survivors; the choice is marked as a choice.

Usage: bootregion_recover.py [--dir decomp/build/bootregion]
       [--corpus ~/workspace/airreps/firmware]
"""
import argparse
import json
import sys
from pathlib import Path

from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS, CS_OP_IMM

HERE = Path(__file__).resolve().parent
CODE_LO, CODE_HI = 0x3000, 0xC4F0
XIP = 0x08000000
CTX = 16

md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
md.detail = True

# (hole, left fragment, right fragment, value, rationale)
STRING_RULES = [
    (0x91FF, b"record_", b"ata:%x", 0x64, "record_data"),
    (0x92FF, b"record_data", b"%x, record_len", 0x3A, "record_data:%x"),
    (0x93FF, b"proc", b"ss\r\n", 0x65, "process"),
    (0x95FF, b"versi", b"n records", 0x6F, "version"),
    (0x96FF, b"dat", b" = %x", 0x61, "data"),
    (0x97FF, b"is_ba", b"ic_info_found", 0x73, "is_basic_info_found"),
    (0x99FF, b"pa", b"tition info fail!", 0x72, "partition"),
    (0x9AFF, b"addres", b" check failed", 0x73, "address"),
    (0x9CFF, b"a", b"dr:%x", 0x64, "addr"),
]
STRING_TERMINATORS = [0x98FF, 0x9BFF]  # NUL after a CRLF-terminated string
STRING_AMBIGUOUS = {
    0x94FF: ([0x2E, 0x21], 0x2E, "sentence-final '.' or '!' before CRLF"),
    0x9DFF: ([0x00, 0x20], 0x00, "NUL (two strings) or ' ' separator"),
}
POOL_AMBIGUOUS = {
    0x49FF: ([0x00, 0x04, 0x08, 0x14], 0x00),
    0x74FF: ([0x00, 0x04, 0x08, 0x14], 0x04),
    0x77FF: ([0x00, 0x04, 0x08, 0x14], 0x04),
    0xA3FF: ([0x14, 0x40, 0xA2], 0xA2),
}


def load_corpus(corpus_dir):
    corpus = {}
    for pat in ("unpacked_*.raw", "dsp0_*.bin"):
        for p in sorted(Path(corpus_dir).glob(pat)):
            corpus[p.name] = p.read_bytes()
    return corpus


def context_occurrences(region, h, corpus, ctx):
    left, right = region[h - ctx:h], region[h + 1:h + 1 + ctx]
    occ = []
    images = dict(corpus)
    images["self"] = bytes(region)
    for name, img in images.items():
        start = 0
        while True:
            i = img.find(bytes(left), start)
            if i < 0:
                break
            if img[i + ctx + 1:i + ctx + 1 + ctx] == bytes(right):
                if not (name == "self" and i == h - ctx):
                    occ.append((name, i + ctx, img[i + ctx]))
            start = i + 1
    return occ


def build_lattice(region):
    lat = {}
    off = CODE_LO
    while off < CODE_HI:
        insns = list(md.disasm(bytes(region[off:off + 4]), XIP + off))
        if not insns:
            off += 2
            continue
        lat[off] = insns[0]
        off += insns[0].size
    return lat


def resync_survivors(region, lat, h, pending):
    starts = sorted(lat)
    a = None
    for s in starts:
        if s > h - 1:
            break
        if s >= h - 0x40 and not any(s <= p < h for p in pending if p != h):
            a = s
    b = None
    for s in starts:
        if s > h and s <= h + 0x40 and not any(h < p <= s for p in pending if p != h):
            b = s
            break
    if a is None or b is None:
        return []
    survivors = []
    window = bytearray(region[a:b])
    for v in range(256):
        window[h - a] = v
        ok, off, hole_insn = True, a, None
        while off < b:
            insns = list(md.disasm(bytes(window[off - a:off - a + 4]), XIP + off))
            if not insns:
                ok = False
                break
            ins = insns[0]
            if off + ins.size > b:
                ok = False
                break
            if off <= h < off + ins.size:
                hole_insn = ins
            else:
                ref = lat.get(off)
                if ref is None or ref.size != ins.size or \
                        bytes(window[off - a:off - a + ins.size]) != \
                        bytes(region[off:off + ins.size]):
                    ok = False
                    break
            off += ins.size
        if not ok or hole_insn is None:
            continue
        if hole_insn.operands and hole_insn.operands[-1].type == CS_OP_IMM and \
                hole_insn.mnemonic not in ("mov", "movs", "add", "adds", "sub",
                                           "subs", "cmp", "ldr", "str"):
            t = hole_insn.operands[-1].imm - XIP
            if CODE_LO <= t < CODE_HI and t not in lat:
                continue
        survivors.append(v)
    return survivors


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--dir", type=Path, default=HERE.parent / "build" / "bootregion")
    ap.add_argument("--corpus", type=Path,
                    default=Path.home() / "workspace/airreps/firmware")
    args = ap.parse_args()

    region = bytearray((args.dir / "reconstruction.bin").read_bytes())
    doc = json.loads((args.dir / "holes.json").read_text())
    holes = {h["offset"]: h for h in doc["holes"]}
    pending = {h for h, e in holes.items() if e["status"] != "recovered"}
    corpus = load_corpus(args.corpus)

    def recover(h, method, value, extra=None):
        region[h] = value
        e = holes[h]
        e.update(status="recovered", method=method, value=value)
        if extra:
            e.update(extra)
        pending.discard(h)

    def ambiguous(h, candidates, choice, note):
        region[h] = choice
        holes[h].update(status="ambiguous", method=None,
                        candidates=candidates, value=choice, note=note)
        pending.discard(h)

    # Channel 1: corpus-match.
    for h in sorted(pending):
        occ = context_occurrences(region, h, corpus, CTX)
        vals = {b for _, _, b in occ}
        if occ and len(vals) == 1:
            recover(h, "corpus-match", vals.pop(),
                    {"evidence": [f"{n}@0x{o:x}" for n, o, _ in occ[:8]],
                     "occurrences": len(occ)})
    print(f"after corpus-match: {len(pending)} pending")

    # Channel 2: string rules.
    for h, left, right, value, why in STRING_RULES:
        if h not in pending:
            continue
        assert bytes(region[h - len(left):h]) == left, f"0x{h:x} left mismatch"
        assert bytes(region[h + 1:h + 1 + len(right)]) == right, f"0x{h:x} right mismatch"
        recover(h, "string-forced", value, {"evidence": [f"completes '{why}'"]})
    for h in STRING_TERMINATORS:
        if h not in pending:
            continue
        assert region[h - 2] == 0x0D and region[h - 1] == 0x0A, f"0x{h:x} no CRLF"
        assert 0x20 <= region[h + 1] <= 0x7E, f"0x{h:x} no next string"
        recover(h, "string-forced", 0x00,
                {"evidence": ["NUL terminator after CRLF-terminated string"]})
    for h, (cands, choice, note) in STRING_AMBIGUOUS.items():
        if h in pending:
            ambiguous(h, cands, choice, note)
    print(f"after string rules: {len(pending)} pending")

    # Channel 3: pool-usage.
    if 0xBFFF in pending:
        assert bytes(region[0xBFFC:0xBFFF]) == b"\x00\x00\x02", "pool low bytes"
        recover(0xBFFF, "pool-usage", 0xA2,
                {"evidence": ["word 0xA2020000: 11 RMW users, offsets "
                              "0x200..0x304; contains CKSYS 0xA2020250"]})
    for h, (cands, choice) in POOL_AMBIGUOUS.items():
        if h in pending:
            ambiguous(h, cands, choice,
                      "pool word top byte: usage narrows to these address "
                      "spaces/constants but does not decide")
    print(f"after pool-usage: {len(pending)} pending")

    # Channel 4: decode-resync candidate sets for the rest.
    lat = build_lattice(region)
    for h in sorted(list(pending)):
        survivors = resync_survivors(region, lat, h, pending)
        choice = survivors[0] if survivors else region[h]
        vote = context_occurrences(region, h, corpus, 8)
        vote_vals = {b for _, _, b in vote}
        note = "decode-resync survivors; choice is the first survivor"
        if len(vote_vals) == 1 and vote and list(vote_vals)[0] in survivors:
            choice = list(vote_vals)[0]
            note = ("decode-resync survivors; choice is the unanimous "
                    "8+8-context corpus vote (a choice, not a proof)")
        ambiguous(h, survivors or None, choice, note)
    print(f"after decode-resync: {len(pending)} pending")

    (args.dir / "reconstruction.bin").write_bytes(bytes(region))
    (args.dir / "holes.json").write_text(json.dumps(doc, indent=1) + "\n")
    from collections import Counter
    print(Counter(e["method"] for e in holes.values() if e["status"] == "recovered"))
    amb = [e for e in holes.values() if e["status"] == "ambiguous"]
    print("ambiguous:", len(amb),
          "offsets:", ", ".join(f"0x{e['offset']:05x}" for e in amb))
    return 0


if __name__ == "__main__":
    sys.exit(main())
