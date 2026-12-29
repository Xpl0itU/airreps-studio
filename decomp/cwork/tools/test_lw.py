#!/usr/bin/env python3
"""Task LW regression tests — the contained-entry guard in
build_segment.py (guard A extension, RESULTS-LW).

The defect (Task LO §4.1–§4.5, boot-proven): a placed Rust
port's audited span straddles an independent census function
with its own ledger conversion; placement overwrites the
contained function's head, and the boot faults when the
contained entry is called. Guard A never protected residue
entries. The guard refuses the container BY NAME unless the
contained entry is provably reachable only from inside the
span — reference sites (literal/pointer words + direct
branches from a hand-rolled linear Thumb decode) searched in
the stock segment image, fail-closed: no findable sites, or
any site outside the span, refuses.

Three legs: (1) decoder unit checks on synthetic halfwords
plus real instruction bytes whose targets objdump confirms;
(2) guard verdicts on a synthetic image/ledger/census
(admissible-inside, outside-site, no-sites, Rust-candidate
victim, span-boundary victims);
(3) the five real LO-convicted records, with audited spans
measured by compiling each port exactly as rust_port_entries
does, against the real census/ledger/stock image.

Task MS-F leg (4): the extended victim set (asm-STAY and
no-ledger-row victims now refuse — leg 2's V4/V6 expectations
are the MS-F ones), the real MS-D-convicted record 0x081d6a90
refused with its two unconverted victims, the standing
placement-refusal recovery gate, and the truncate proof's
TBB/TBH refusal on a synthetic assembled object.
Run: python3 test_lw.py (exit 0 = all pass).
"""
import json
import re
import struct
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(DECOMP / "tools"))
import build_segment as bs  # noqa: E402

FAILURES = []


def check(name, cond, detail=""):
    print(f"{'PASS' if cond else 'FAIL'} {name} {detail}")
    if not cond:
        FAILURES.append(name)


def dec(raw, base):
    hws = struct.unpack(f"<{len(raw) // 2}H", raw)
    return bs.thumb_branch_target(hws, 0, base)


def hw1(v):
    return struct.pack("<H", v)


def hw2(a, b):
    return struct.pack("<HH", a, b)


# ---- leg 1: decoder unit checks ------------------------------------
def t_decoder():
    b = 0x1000
    check("B T1 fwd", dec(hw1(0xD008), b) == b + 4 + 0x10)
    check("B T1 back", dec(hw1(0xD1FC), b) == b + 4 - 8)
    check("B T2", dec(hw1(0xE064), b) == b + 4 + 200)
    # 0xB142 is a real CBZ from the stock image (objdump:
    # cbz r2, +0x10 at 0x81caec2).
    check("CBZ", dec(hw1(0xB142), b) == b + 4 + 0x10)
    check("CBNZ i-bit", dec(hw1(0xBB43), b) == b + 4 + 80)
    # Real BL bytes: 0x081ddbe0 -> 0x081de5b4 (LO §4.5's call
    # site, recorded there by its return address 0x081ddbe5).
    check("BL real", dec(bytes.fromhex("00f0e8fc"), 0x081DDBE0)
          == 0x081DE5B4)
    check("BL back", dec(hw2(0xF7FF, 0xFF80), b) == b + 4 - 0x100)
    # Real B.W T3 bytes: beq.w 0x81ca1d2 -> 0x81ca39a (objdump).
    check("B.W T3 real", dec(bytes.fromhex("00f0e280"), 0x81CA1D2)
          == 0x81CA39A)
    # Real B.W T4 bytes: b.w 0x81cb508 -> 0x81cb310 (objdump).
    check("B.W T4 real", dec(bytes.fromhex("fff702bf"), 0x81CB508)
          == 0x81CB310)
    check("BLX", dec(hw2(0xF000, 0xE820), b) == 0x1044)
    for name, v in (("push", 0xB500), ("svc", 0xDF00),
                    ("udf", 0xDE00), ("bkpt", 0xBE00),
                    ("nop", 0xBF00)):
        check(f"non-branch {name}", dec(hw1(v), b) is None)


# ---- leg 2: synthetic guard verdicts -------------------------------
def t_synthetic():
    base = 0x1000
    seg = bytearray(0x400)
    for off in range(0, len(seg), 2):  # NOP filler keeps sync
        struct.pack_into("<H", seg, off, 0xBF00)

    def word(addr, val):
        struct.pack_into("<I", seg, addr - base, val)

    def hw(addr, val):
        struct.pack_into("<H", seg, addr - base, val)

    word(0x1160, 0x1141)        # inside site (Thumb word) -> V1
    hw(0x1110, 0xE000 | 0x16)   # B T2 inside -> V1 (0x1140)
    word(0x1390, 0x1150)        # outside site -> V1b (0x1150)
    word(0x1380, 0x1241)        # outside site -> V2 (0x1240)
    word(0x1398, 0x11C1)        # outside site -> V4 (asm STAY)
    word(0x139C, 0x11D1)        # outside site -> V5 (Rust cand.)
    word(0x13A0, 0x1181)        # outside site -> boundary entry
    word(0x13A4, 0x11C9)        # outside site -> V6 (no row)

    census = {a: {"address": a, "size": 0x10} for a in
              (0x1100, 0x1140, 0x1150, 0x1180, 0x11C0, 0x11C8,
               0x11D0, 0x1200, 0x1240, 0x1300, 0x1340)}

    def crow(src):
        return {"c_conversion": {"source": src,
                                 "form": "C-semantic"}}

    ledger = {
        hex(0x1140): crow("src/app/a.c"),
        hex(0x1150): crow("src/app/b.c"),
        hex(0x1240): crow("src/app/c.c"),
        hex(0x1340): crow("src/app/d.c"),
        hex(0x1180): crow("src/app/e.c"),
        # An asm STAY adjudication is not a conversion (the
        # ledger's real shape — cf. 0x081de548/0x081de5c8).
        hex(0x11C0): {"c_conversion": {"form": "asm",
                                       "reason": "STAY asm"}},
        hex(0x11D0): crow("src/rust/fn_x.rs"),
    }
    entries = [{"addr": a, "span": 0x40, "audited_span": 0x80}
               for a in (0x1100, 0x1180, 0x1200, 0x1300)]
    vios = bs.contained_entry_violations(
        entries, census, ledger, bytes(seg), base)
    got = {(v["addr"], v["victim"]) for v in vios}
    # Task MS-F: V4 (0x11C0, asm STAY) and V6 (0x11C8, no ledger
    # row) inside 0x1180's span are victims now — both have an
    # outside reference site, so both refuse their container.
    # V5 (0x11D0, Rust candidate) stays excluded (guard A).
    want = {(0x1100, 0x1150), (0x1200, 0x1240), (0x1300, 0x1340),
            (0x1180, 0x11C0), (0x1180, 0x11C8)}
    check("synthetic violation set", got == want,
          f"got={sorted(hex(a) + '/' + hex(v) for a, v in got)}")
    by = {(v["addr"], v["victim"]): v for v in vios}
    v2 = by.get((0x1200, 0x1240), {})
    check("outside site named", v2.get("outside") == [0x1380],
          f"outside={v2.get('outside')}")
    v3 = by.get((0x1300, 0x1340), {})
    check("no-sites victim", v3.get("sites") == [],
          f"sites={v3.get('sites')}")


# ---- leg 3: the five real records ----------------------------------
FIVE = {
    0x08266534: {0x082665C0},
    0x081D1138: {0x081D117C},
    0x081E4FC8: {0x081E50A0, 0x081E50AC},
    0x08339684: {0x0833979C},
    # Task MS-F: 0x081de548/0x081de5c8 are asm-STAY census
    # entries inside this span — victims under the extended
    # set, inadmissible on their site evidence.
    0x081DE474: {0x081DE5B4, 0x081DE548, 0x081DE5C8},
}


def audited_span(addr, ledger, work):
    """Compile one ledger Rust record exactly as
    rust_port_entries does and return its .text size (the
    audited span). The exidx strip and alignment normalisation
    in rust_port_entries do not change the .text size, so they
    are not repeated here."""
    row = next(r for k, r in ledger.items() if int(k, 16) == addr)
    cc = row["c_conversion"]
    rel = cc["source"]
    src = bs.DECOMP / rel
    text = src.read_text(errors="ignore")
    target = ("thumbv7em-none-eabihf"
              if re.search(r"\bf32\b|\bf64\b", text)
              else "thumbv7em-none-eabi")
    cfg = cc.get("probe_semantic_build") or "gcc13@-Os"
    opt = bs.RUST_OPT_MAP[cfg.split("@")[-1]] if "@" in cfg else "s"
    obj = work / (re.sub(r"[^A-Za-z0-9]+", "_", rel) + ".o")
    r = bs.run([bs.RUSTC, "--edition", "2021", "--crate-type",
                "lib", "--emit", "obj", "--target", target,
                "-C", f"opt-level={opt}", "-C", "codegen-units=1",
                "-C", "panic=abort", "-C", "overflow-checks=off",
                "-C", "debuginfo=0", "-C", "target-cpu=cortex-m4",
                str(src), "-o", str(obj)], )
    assert r is not None
    objdump = str(bs.P.TC_BIN / "arm-none-eabi-objdump")
    defined = []
    for line in bs.run([bs.P.NM, str(obj)]).splitlines():
        parts = line.split()
        if len(parts) == 3 and parts[1] in "Tt":
            defined.append(parts[2])
    assert len(defined) == 1, (hex(addr), defined)
    for line in bs.run([objdump, "-h", str(obj)]).splitlines():
        p = line.split()
        if len(p) >= 3 and p[1] == f".text.{defined[0]}":
            return int(p[2], 16)
    raise AssertionError(f"no .text section for {hex(addr)}")


def t_real():
    cfg = bs.MODELS["865"]
    image = (bs.CORPUS / cfg["stock"]).read_bytes()
    seg = image[cfg["app_raw"]:cfg["app_raw"] + cfg["seg_len"]]
    census = {f["address"]: f for f in
              json.loads(bs.P.CENSUS.read_text())["functions"]}
    ledger = json.loads(bs.P.LEDGER.read_text())
    words, branches = bs.reference_site_index(seg, bs.APP_BASE)
    ws = sorted(words.get(0x082665C0, []) + words.get(0x082665C1, []))
    check("anchor word sites 0x082665c0",
          ws == [0x0834004C, 0x08340B30, 0x08366584],
          f"got={[hex(x) for x in ws]}")
    check("anchor branch site 0x081ddbe0",
          0x081DDBE0 in branches.get(0x081DE5B4, []))
    work = Path(tempfile.mkdtemp(prefix="test_lw_"))
    entries = []
    for addr in FIVE:
        entries.append({"addr": addr,
                        "span": census[addr]["size"],
                        "audited_span": audited_span(addr, ledger,
                                                     work)})
    vios = bs.contained_entry_violations(
        entries, census, ledger, seg, bs.APP_BASE)
    got = {}
    for v in vios:
        got.setdefault(v["addr"], set()).add(v["victim"])
    check("five real records refused, victims exact", got == FIVE,
          "got=" + str({hex(a): [hex(x) for x in vs]
                        for a, vs in got.items()}))


# ---- leg 4: Task MS-F ----------------------------------------------
def t_msf():
    # Standing placement-refusal recovery gate.
    check("standing refusal: refused block",
          bs.standing_placement_refusal(
              {"placement": {"status": "refused"}}) is True)
    check("standing refusal: no block",
          bs.standing_placement_refusal({}) is False)
    check("standing refusal: other status",
          bs.standing_placement_refusal(
              {"placement": {"status": "placed"}}) is False)

    # The real MS-D conviction: 0x081d6a90's audited span (286 B)
    # contains the unconverted census entries 0x081d6b08 and
    # 0x081d6b70; the extended guard must refuse it, naming both.
    cfg = bs.MODELS["865"]
    image = (bs.CORPUS / cfg["stock"]).read_bytes()
    seg = image[cfg["app_raw"]:cfg["app_raw"] + cfg["seg_len"]]
    census = {f["address"]: f for f in
              json.loads(bs.P.CENSUS.read_text())["functions"]}
    ledger = json.loads(bs.P.LEDGER.read_text())
    work = Path(tempfile.mkdtemp(prefix="test_msf_"))
    span = audited_span(0x081D6A90, ledger, work)
    vios = bs.contained_entry_violations(
        [{"addr": 0x081D6A90, "span": census[0x081D6A90]["size"],
          "audited_span": span}], census, ledger, seg, bs.APP_BASE)
    got = {v["victim"] for v in vios if v["addr"] == 0x081D6A90}
    check("MS-D record 0x081d6a90 refused, unconverted victims",
          {0x081D6B08, 0x081D6B70} <= got,
          f"span={span} got={[hex(x) for x in sorted(got)]}")

    # Truncate proof refuses a section containing TBB (computed
    # dispatch into the tail is unprovable). Synthetic objects,
    # G=8, all 32-bit instructions (the proof's objdump line
    # parser does not match 16-bit insn lines): [0] nop.w ·
    # [4] <4 B unconditional transfer ending at G, target 0
    # (< G)> · [8] mov.w (tail). With a plain b.w as the
    # transfer the proof PASSES (control — every other proof
    # leg is satisfied); with tbb it must refuse, and the TBB
    # check is the only difference.
    as_exe = str(bs.P.TC_BIN / "arm-none-eabi-as")

    def tbb_obj(name, transfer):
        src = work / f"{name}.s"
        src.write_text(
            ".syntax unified\n.thumb\n"
            f".section .text.{name},\"ax\",%progbits\n"
            f".globl {name}\n.type {name},%function\n"
            f"{name}:\n1: nop.w\n {transfer}\n mov.w r0, r0\n")
        obj = work / f"{name}.o"
        bs.run([as_exe, "-mcpu=cortex-m4", "-mthumb", str(src),
                "-o", str(obj)])
        return bs.truncate_proof(str(obj), name, 0x1000, 8,
                                 str(work))

    check("truncate proof control (b.w) passes",
          tbb_obj("testctl", "b.w 1b") is not None)
    check("truncate proof refuses TBB section",
          tbb_obj("testtbb", "tbb [pc, r0]") is None)


def main():
    t_decoder()
    t_synthetic()
    t_real()
    t_msf()
    print(f"\n{'ALL PASS' if not FAILURES else 'FAILURES: ' + str(FAILURES)}")
    return 1 if FAILURES else 0


if __name__ == "__main__":
    sys.exit(main())
