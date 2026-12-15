#!/usr/bin/env python3
"""verify_dy — Task DY: harness/sim unblocks + coverage-partial
remainder.

Item 1: gen_band IT live-flag semantics (arm conditions now
evaluate against the live flags; the Task AR latch snapshot is
gone). scan-it finds every promoted record whose sim render
can change semantics under the fix — an IT block with a
flag-setting arm that is not the block's last arm — and the
sweep re-verifies each such record individually (run_unit,
fresh evidence; no promoted record may change verdict).

Item 2: frame-pointer relativization (ae2.frame_delta_explains
+ verify_dn.compare's relativize_frame rule, DW's named
unblock for the func_08263328 class): records in RELATIVIZE
run std + directed corpora with the rule on; the observed
deltas are recorded per corpus in the adjudication output.

Item 3: the provably-unreachable class (0x0829a12c, and the
two earlier members 0x08273894 / 0x081ca1ac re-run fresh):
promotion with the unreachability proof in the justification,
per the programme decision recorded in RESULTS-DY.md.

Item 4: coverage-partial steering remainder, smallest first.

Modes: run <addr> [--no-bespoke] [--std-cap N]
       scan-it
Output: adjudication-dy.json (incremental, one entry per run).
"""
import importlib.util
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))


def _load(name, fn):
    spec = importlib.util.spec_from_file_location(name, HERE / fn)
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m


import cprobe  # noqa: E402
import gen_band  # noqa: E402
vdn = _load("verify_dn", "verify_dn.py")
vdo = _load("verify_do", "verify_do.py")
vdp = _load("verify_dp", "verify_dp.py")
vdr = _load("verify_dr", "verify_dr.py")
vdw = _load("verify_dw", "verify_dw.py")
gdp = _load("gen_dp", "gen_dp.py")
ae2 = vdp.ae2

IMG = cprobe.IMAGE.read_bytes()
LED = json.loads((DECOMP / "ledger.json").read_text())
import os
OUT = Path(os.environ["DY_OUT"]) if "DY_OUT" in os.environ \
    else DECOMP / "cwork/adjudication-dy.json"

BUILDERS = {}
for _m in (vdn, vdo, vdp, vdr, vdw):
    BUILDERS.update(getattr(_m, "BUILDERS", {}))

SPAN = {}
for _m in (vdp, vdr, vdw):
    SPAN.update(getattr(_m, "SPAN", {}))
for _a, _e in vdn.ENTRIES.items():
    SPAN[_a] = _e[4]
# verify_dq's span table lives in spans-do.json (present in the
# work tree; verify_dq itself does not load in the fork tree).
for _p in (DECOMP / "cwork/spans-do.json",
           DECOMP.parent.parent / "work/decomp/cwork/spans-do.json"):
    if _p.exists():
        for _a, _v in json.loads(_p.read_text()).items():
            SPAN.setdefault(_a, _v["span"])
        break
LO = dict(getattr(vdw, "LO", {}))
CAPS = dict(getattr(vdw, "CAPS", {}))
STD_CAPS = dict(getattr(vdw, "STD_CAPS", {}))
# Task DY: 0x081d9428's original completes in 0/128 standard
# cases at the default caps — re-verdict at raised caps.
CAPS["0x081d9428"] = 3000000
STD_CAPS["0x081d9428"] = 3000000

# Records adjudicated under the frame-pointer relativization
# rule (item 2). Membership is explicit and per-record: the
# rule stays off everywhere else.
RELATIVIZE = {"0x08263328"}

# Records whose bespoke corpus is seed-mined (item 4): a
# deterministic random search over the standard corpus's
# register families, keeping the cases that cover new blocks
# (greedy set cover over the base ladder's hit set). The
# mined specs are recorded in the adjudication output, so
# the corpus is reproducible exactly.
MINE = set()


def span_of(addr_s):
    if addr_s in SPAN:
        return SPAN[addr_s]
    return LED[addr_s]["size"]


def mine_cases(addr, span, orig, cand, base_hit, lo=None, cap=150000,
               budget=260, barren_stop=60):
    """Deterministic seed mining: random cases from the
    standard corpus's register families; a case is kept if
    the original completes, the candidate matches (strict
    compare; a mismatch is a real failure and aborts), and
    its hit set covers at least one block the running set
    lacks. Stops early after `barren_stop` consecutive
    cases add nothing. Returns (cases, fail, hit)."""
    import random as _r
    S = ae2.VMA_SCRATCH
    rng = _r.Random(addr * 7919 + 0xD15E)
    have = set(base_hit)
    kept, kept_specs = [], []
    fail = None
    barren = 0
    for n in range(budget):
        if barren >= barren_stop:
            break
        family = n % 3
        if family == 0:
            regs = [rng.randrange(0, 256) for _ in range(13)]
        elif family == 1:
            base = S + 0x100
            offs = sorted(rng.randrange(0, 0x40) * 4 for _ in range(4))
            regs = [base + o for o in offs] + \
                [rng.randrange(0, 256) for _ in range(9)]
        else:
            regs = []
            for _ in range(13):
                kind = rng.randrange(4)
                if kind == 0:
                    regs.append(rng.randrange(0, 64))
                elif kind == 1:
                    regs.append(S + rng.randrange(0, 0x800) * 4)
                elif kind == 2:
                    regs.append(rng.randrange(0, 2 ** 32))
                else:
                    regs.append(S + rng.randrange(0, 0x1000))
        zero_ram = (n % 4 == 3)
        scratch = b"\x00" * 0x10000 if zero_ram else \
            bytes(rng.randrange(256) for _ in range(4096)) + \
            b"\x00" * (0x10000 - 4096)
        case = {"regs": regs, "scratch_in": scratch,
                "case": 20000 + n, "zero_ram": zero_ram,
                "pokes": None, "call_model": None}
        h = set()
        o, oe, _ = vdp.dn_run_cap(orig, addr, regs, scratch,
                                  20000 + n, zero_ram=zero_ram,
                                  hit=h, cap=cap, lo=lo)
        if o is None:
            barren += 1
            continue
        new_blocks = h - have
        if not new_blocks:
            barren += 1
            continue
        barren = 0
        c, ce, _ = vdp.dn_run_cap(cand, addr, regs, scratch,
                                  20000 + n, zero_ram=zero_ram,
                                  cap=cap, lo=lo)
        if c is None:
            fail = f"mined case {n}: candidate {ce} where " \
                   "original completed"
            break
        why = vdn.compare(o, c, True)
        if why:
            fail = f"mined case {n}: {why}"
            break
        kept.append(case)
        kept_specs.append({"regs": regs, "case": 20000 + n,
                           "zero_ram": zero_ram,
                           "scratch": "zero" if zero_ram
                           else "rng4096"})
        have |= h
    return kept, kept_specs, fail, have


def run_unit(addr_s, bespoke=True, std_cap=None):
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
    addr = int(addr_s, 16)
    span = span_of(addr_s)
    orig = IMG[addr - cprobe.FLASH_OF_RAW0:
               addr - cprobe.FLASH_OF_RAW0 + span]
    lo = LO.get(addr_s)
    gdp.gen(addr, span, lo=lo)
    cand = vdn.build_cand(
        f"func_{addr:08x}", f"cwork/dp/func_{addr:08x}__{addr:08x}.c",
        addr, span, False)
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    fn = gen_band.Func(addr, span, md, lo=lo)
    rel = addr_s in RELATIVIZE
    out = {"address": addr_s, "span": span}
    if rel:
        out["relativize_frame"] = True
    hit = set()
    scap = std_cap if std_cap is not None else STD_CAPS.get(addr_s, 40000)
    verdict, detail = ae2.semantic_check_vma(
        orig, cand, addr, cases=128, returns_value=True, cap=scap,
        lo=lo, relativize_frame=rel)
    out["std"] = verdict
    out["std_detail"] = detail
    out["std_cap"] = scap
    shit, comp = vdn.std_coverage_hit(fn, orig)
    hit |= shit
    out["std_completed"] = comp
    cap = CAPS.get(addr_s, 300000)
    for name, cases in (("gen", vdo.generic_cases(addr, span)),
                        ("gen2", vdo.generic_cases2(addr, span))):
        vdn.frame_deltas_used.clear()
        comp, fail, h = vdp.directed_run_cap(
            orig, cand, addr, cases, cap=cap, lo=lo,
            relativize_frame=rel)
        out[name] = {"compared": comp, "fail": fail}
        if rel and vdn.frame_deltas_used:
            out[name]["frame_deltas"] = sorted(
                {hex(d) for d in vdn.frame_deltas_used})
        hit |= h
        if fail:
            break
    if addr_s in MINE and \
            out.get("gen", {}).get("fail") is None and \
            out.get("gen2", {}).get("fail") is None:
        kept, specs, mfail, mhit = mine_cases(addr, span, orig,
                                              cand, hit, lo=lo,
                                              cap=cap)
        out["mined"] = {"compared": len(kept), "fail": mfail,
                        "cases": specs}
        hit |= mhit
    if bespoke and addr_s in BUILDERS and \
            out.get("gen", {}).get("fail") is None and \
            out.get("gen2", {}).get("fail") is None:
        vdn.frame_deltas_used.clear()
        comp, fail, h = vdp.directed_run_cap(
            orig, cand, addr, BUILDERS[addr_s](), cap=cap, lo=lo,
            relativize_frame=rel)
        out["bespoke"] = {"compared": comp, "fail": fail}
        if rel and vdn.frame_deltas_used:
            out["bespoke"]["frame_deltas"] = sorted(
                {hex(d) for d in vdn.frame_deltas_used})
        hit |= h
    covered, uncovered = vdn.blocks_of(fn, hit)
    out["blocks"] = f"{len(covered)}/{len(fn.blocks)}"
    out["uncovered"] = [f"0x{b:08x}" for b in uncovered]
    print(json.dumps(out))
    data = {}
    if OUT.exists():
        data = json.loads(OUT.read_text())
    data[addr_s] = out
    OUT.write_text(json.dumps(data, indent=1) + "\n")
    return out


# ---------------------------------------------------------- item 1 scan

def _eff_sets_flags(fn, i):
    """render_insn's flag-suppression rule, replicated: does
    this arm's render write the live flags?"""
    sf = gen_band.sets_flags(i)
    if sf and i.address in fn.eff_cc and i.size == 2 and \
            gen_band.base_mnemonic(i) not in ("cmp", "cmn", "tst",
                                              "teq"):
        sf = False
    return sf


def it_blocks(fn):
    """Yield (it_addr, [arm insns]) for each IT block in the
    decoded map."""
    addrs = sorted(fn.insns)
    idx = {a: k for k, a in enumerate(addrs)}
    for a in addrs:
        i = fn.insns[a]
        m = i.mnemonic.replace(".w", "")
        if m in gen_band.IT_MNS:
            n = len(m) - 1
            arms = []
            for k in range(1, n + 1):
                if idx[a] + k < len(addrs):
                    arms.append(fn.insns[addrs[idx[a] + k]])
            yield a, arms


def scan_it():
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    promoted = [a for a, fn in sorted(LED.items())
                if (fn.get("c_conversion") or {}).get("form")
                in ("C-semantic", "C-byte")]
    affected, it_bearing, undecodable = [], [], []
    for addr_s in promoted:
        addr = int(addr_s, 16)
        span = span_of(addr_s)
        try:
            fn = gen_band.Func(addr, span, md, lo=LO.get(addr_s))
        except Exception as e:
            undecodable.append((addr_s, str(e)))
            continue
        blocks = list(it_blocks(fn))
        if not blocks:
            continue
        it_bearing.append(addr_s)
        for it_addr, arms in blocks:
            if any(_eff_sets_flags(fn, arm) for arm in arms[:-1]):
                affected.append({
                    "address": addr_s,
                    "it_block": f"0x{it_addr:08x}",
                    "flag_arm": f"0x{next(arm.address for arm in arms[:-1] if _eff_sets_flags(fn, arm)):08x}",
                })
                break
    print(json.dumps({"promoted_scanned": len(promoted),
                      "it_bearing": it_bearing,
                      "affected": affected,
                      "undecodable": undecodable}, indent=1))


def cases_08200e04():
    """0x08200e04 (span 576): DW base ladder 27/36, mining
    +1. The uncovered chain hangs off block 0x08200eca with
    r7 == 0 (r7 = a2): -> ef8 (ext_081ff740 on a frame
    buffer) -> cbz f3a / else f06 -> f10 -> the f32/f16
    counted loop -> f38. Gates: byte[P1] >= a0 at entry
    (P1 = word[0x14231f4c], poked to scratch); the
    ext_0822002c result must be exactly 2 — otherwise block
    0x08200e4c runs and clobbers byte[P2] with r4, forcing
    the e74 compare equal and the fc4/bhs exit; fp =
    ext_08221b84 modelled 0x41 so the e7e arithmetic leaves
    fp = 0 and the loop count [sp+0x10] = byte[P1+1] = 7.
    ext_081ff740's three calls (e7e, eca, ef8) take the
    spec list in order. Block 0x0820103c: byte[P2] < r4 at
    e74 (P2 = word[0x14231f50], poked; the ==2 path skips
    the clobber) -> fc8 -> fda with sl = a3 = 1 -> fee ->
    ffa -> ext_0820c214 == 0 -> cbz."""
    import struct as _st
    S = ae2.VMA_SCRATCH
    P1V, P2V = 0x14231F4C, 0x14231F50
    OBJ, OBJ2, A1 = S + 0x2000, S + 0x2800, S + 0x3000

    def mk(a0, a3, cm, b0=0, b1=7, p2=3, seed=37001):
        base = {0x08221B84: [0x41], 0x081FF2DC: [0],
                0x0822002C: [2]}
        base.update(cm or {})
        return vdw._case(
            vdw._regs(a0, A1, 0, a3), seed=seed, call_model=base,
            pokes={P1V: _st.pack("<I", OBJ),
                   P2V: _st.pack("<I", OBJ2)},
            scratch=vdw.scr_with(vdw.B(OBJ - S, b0),
                                 vdw.B(OBJ - S + 1, b1),
                                 vdw.B(OBJ2 - S, p2)))

    out = []
    out.append(mk(0, 0, {0x081FF740: [0, 0, 0]}))       # f3a path
    out.append(mk(0, 0, {0x081FF740: [0, 0, 5]},
                  seed=37002))                          # f06 path
    out.append(mk(0xFF, 1, {0x0820C214: [0]}, b0=0xFF,
                  seed=37003))                          # 0x0820103c
    return out


def cases_08252600_r3():
    """0x08252600 round 3 (on top of DR's rounds 1-2): the
    remaining blocks are the per-message case bodies, each
    gated on field state of the object ext_081f424a returns.
    Sweep the dispatch set x several found-object contents
    patterns (zero, ones, graded, three seeded-random), both
    byte gates for a subset. The DR builder's FND layout
    (S+0x3800) and message layout are reused."""
    import random as _r
    S = ae2.VMA_SCRATCH
    OBJ, AUX1, AUX2, FND = S + 0x2000, S + 0x2800, S + 0x3000, \
        S + 0x3800
    out = []
    seed = 38001
    hws = (0x2C15, 0x2C16, 0x2C17, 0x2C18, 0x2C40, 0x2C7F,
           0x2C80, 0x2C81, 0x2C82, 0x2C83, 0x2C84, 0x2C85)

    def pattern(k):
        if k == 0:
            return bytes(0x100)
        if k == 1:
            return b"\xff" * 0x100
        if k == 2:
            return bytes((i * 7 + 3) & 0xFF for i in range(0x100))
        rng = _r.Random(9000 + k)
        return bytes(rng.randrange(256) for _ in range(0x100))

    for hw in hws:
        for k in range(6):
            scr = bytearray(0x10000)
            scr[OBJ - S + 1] = 0x5A
            scr[OBJ - S + 4:OBJ - S + 6] = hw.to_bytes(2, "little")
            scr[FND - S:FND - S + 0x100] = pattern(k)
            out.append(vdw._case(
                vdw._regs(OBJ, AUX1, AUX2, 0), seed=seed,
                call_model={0x081F424A: [FND]},
                scratch=bytes(scr)))
            seed += 1
    for hw in (0x2C15, 0x2C17, 0x2C80, 0x2C83):
        for k in (0, 3):
            scr = bytearray(0x10000)
            scr[OBJ - S + 1] = 0x5C
            scr[OBJ - S + 4:OBJ - S + 6] = hw.to_bytes(2, "little")
            scr[FND - S:FND - S + 0x100] = pattern(k)
            out.append(vdw._case(
                vdw._regs(OBJ, AUX1, AUX2, 0), seed=seed,
                call_model={0x081F424A: [FND]},
                scratch=bytes(scr)))
            seed += 1
    return out


DY_BUILDERS = {"0x08200e04": cases_08200e04,
               "0x08252600": lambda: vdr.BUILDERS["0x08252600"]()
               + cases_08252600_r3()}
BUILDERS.update(DY_BUILDERS)

if __name__ == "__main__":
    if sys.argv[1] == "run":
        sc = None
        if "--std-cap" in sys.argv:
            sc = int(sys.argv[sys.argv.index("--std-cap") + 1])
        if "--mine" in sys.argv:
            MINE.add(sys.argv[2])
        run_unit(sys.argv[2], bespoke="--no-bespoke" not in sys.argv,
                 std_cap=sc)
    elif sys.argv[1] == "scan-it":
        scan_it()
