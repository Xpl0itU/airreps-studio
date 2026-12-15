#!/usr/bin/env python3
"""verify_do — Task DO adjudication: 0x082115cc hand translation,
the 256-511 B asm band (span-checked first, CO rule), under the
no-assembly rule (acceptance = behavioural equivalence on the
differential runner).

Reuses verify_dn's dn_run / directed_run / build_cand /
std_coverage_hit / blocks_of. Modes:
  spans           — compute CO spans for the band + 115cc and
                    compare with candidate header spans.
  std  [addrs...] — 128-case VMA differential + block coverage.
  dir  [addrs...] — directed corpora (BUILDERS) + coverage union.
Output: adjudication-do.json (incremental, resumable).
Run with the decomp-tools venv python from decomp/.
"""
import importlib.util
import json
import re
import struct
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import cprobe  # noqa: E402
import gen_band  # noqa: E402

_spec = importlib.util.spec_from_file_location("ae2_probe",
                                               HERE / "ae2_probe.py")
ae2 = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(ae2)
_spec2 = importlib.util.spec_from_file_location("verify_band",
                                                HERE / "verify_band.py")
vb = importlib.util.module_from_spec(_spec2)
_spec2.loader.exec_module(vb)
_spec3 = importlib.util.spec_from_file_location("verify_dn",
                                                HERE / "verify_dn.py")
vdn = importlib.util.module_from_spec(_spec3)
_spec3.loader.exec_module(vdn)

OUT = DECOMP / "cwork/adjudication-do.json"
_led_raw = json.loads((DECOMP / "ledger.json").read_text())
LEDGER = _led_raw["functions"] if "functions" in _led_raw else _led_raw

BAND = [0x0827a8a0, 0x082914c8, 0x08272a9c, 0x08293718, 0x081fdd20,
        0x08296038, 0x08272764, 0x082186b8, 0x08295c10, 0x082db0b4,
        0x08213910, 0x0827e8c8, 0x081fde74, 0x082ca914, 0x081fe89c,
        0x0827a5f0, 0x081ff8f0, 0x082ca248, 0x08273894, 0x082dabdc,
        0x0821d7c8, 0x08274a30, 0x08201284, 0x082822e4, 0x082743c4,
        0x08295798, 0x0827928c, 0x082745ac]


def ledger_row(addr):
    for k, r in LEDGER.items():
        if r["address"] == addr:
            return r
    raise KeyError(hex(addr))


def co_span(addr, size):
    """The programme's CO extent rule (gen_band main): if the CFG
    at the ledger extent reaches past it (tbb/tbh case targets or
    near branches into the gap), extend to the CFG closure bounded
    by the next ledger function, trimmed to the reachable max."""
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    nxt = min((r["address"] for r in LEDGER.values()
               if r["address"] > addr), default=addr + size)

    def near_out(fn):
        return any(
            (gen_band.is_branch(i) or i.mnemonic in ("cbz", "cbnz"))
            and addr + size <= i.operands[-1].imm < nxt
            for i in fn.insns.values())

    try:
        fn = gen_band.Func(addr, size, md)
        if not near_out(fn):
            return size, False
        raise gen_band.Unsupported("cold blocks past ledger extent")
    except gen_band.Unsupported:
        if nxt - addr <= size:
            raise
        fn = gen_band.Func(addr, nxt - addr, md)
        span = max(a + i.size for a, i in fn.insns.items()) - addr
        return span, True


def cand_header_span(src):
    txt = (DECOMP / src).read_text()
    m = re.search(r"flash 0x[0-9A-Fa-f]+, (\d+) bytes", txt)
    return int(m.group(1)) if m else None


ENTRIES = {
    "0x082115cc": ("func_082115cc", "cwork/do/func_082115cc__082115cc.c",
                   160, False, 2368),
}
for _a in BAND:
    _row = ledger_row(_a)
    ENTRIES[f"0x{_a:08x}"] = (
        f"func_{_a:08x}", f"cwork/band3/band-sim/func_{_a:08x}__{_a:08x}.c",
        _row["size"], False, None)  # span filled by spans mode / std


def _regs(a0=0, a1=0, a2=0, a3=0):
    S = ae2.VMA_SCRATCH
    r = [S + 0x100 + 4 * k for k in range(13)]
    r[0], r[1], r[2], r[3] = a0, a1, a2, a3
    return r


def _case(regs, seed=7000, zero_ram=False, pokes=None, call_model=None,
          scratch=None):
    return {"regs": regs,
            "scratch_in": scratch if scratch is not None
            else b"\x00" * 0x10000,
            "case": seed, "zero_ram": zero_ram, "pokes": pokes,
            "call_model": call_model}


# ------------------------------------------------------------ 115cc
def cases_082115cc():
    S = ae2.VMA_SCRATCH
    EV = S + 0x200          # event record (a2)
    OBJ = S + 0x400         # object returned by ext_082107fc
    SUB = S + 0x600         # object at OBJ+0xa4
    AUX = S + 0x800         # generic callee-return pointer
    out = []

    def build(idx, seed, find_ret=OBJ, byte4=1, byte5=1, byte8=1,
              hw14=0x0003, hw12=0x0040, a1=0x11110000, extra=None,
              cm_extra=None, pokes=None):
        scr = bytearray(0x10000)
        struct.pack_into("<I", scr, 0x200, OBJ)        # ev[0] handle
        struct.pack_into("<I", scr, 0x204, AUX)        # ev[4] word
        scr[0x208] = byte8                             # ev[8]
        struct.pack_into("<H", scr, 0x20a, 0x1234)     # ev[0xa]
        for i in range(0x40):
            scr[0x20c + i] = (i * 7 + 1) & 0xFF        # ev[0xc..]
        scr[0x204] = byte4
        scr[0x205] = byte5
        scr[0x246] = 0x46
        scr[0x247] = 0x47
        # object fields
        struct.pack_into("<I", scr, 0x404, AUX)        # obj[4]
        struct.pack_into("<H", scr, 0x40e, 0x00e0)     # obj[0xe]
        scr[0x410] = 0x10                              # obj[0x10]
        scr[0x411] = 0x20                              # obj[0x11]
        struct.pack_into("<H", scr, 0x412, hw12)       # obj[0x12]
        struct.pack_into("<H", scr, 0x414, hw14)       # obj[0x14]
        struct.pack_into("<I", scr, 0x4a4, SUB)        # obj[0xa4]
        scr[0x4a2] = 0xa2
        scr[0x4a8] = 0xa8
        struct.pack_into("<H", scr, 0x4aa, 0)          # obj[0xaa]
        scr[0x60e] = 0x0e                              # sub[0xe]
        if extra:
            extra(scr)
        cm = {0x082107fc: [find_ret],
              0x08288c64: [AUX],
              0x082114b8: [OBJ],
              0x08211584: [OBJ]}
        if cm_extra:
            cm.update(cm_extra)
        regs = _regs(0x30000002 + idx, a1, EV, AUX)
        return _case(regs, seed=seed, call_model=cm, scratch=bytes(scr),
                     pokes=pokes)

    seed = 7000
    for idx in range(28):
        out.append(build(idx, seed)); seed += 1
        out.append(build(idx, seed, find_ret=0)); seed += 1
        out.append(build(idx, seed, byte4=0, byte5=0, byte8=0,
                         hw14=0xffff, hw12=0)); seed += 1
        out.append(build(idx, seed, byte4=2, hw14=0x0430,
                         hw12=0x40, a1=0x03fffff5)); seed += 1
    # out-of-range events
    for a0 in (0x30000000, 0x30000001, 0x30000002 + 28, 0x30000100,
               0x00000000, 0x40000000):
        c = build(0, seed)
        c["regs"][0] = a0
        out.append(c); seed += 1

    # ---- targeted variants for the deep blocks
    AUX2 = S + 0x900

    def extra_setup(scr):
        scr[0x804] = 1                                   # AUX+4 byte
        struct.pack_into("<I", scr, 0x904, OBJ)          # AUX2+4 = obj
        struct.pack_into("<I", scr, 0xA00 + 0, 0)        # pad
        scr[0xA00] = 0x20
        scr[0xA01] = 0x41

    def build_x(idx, seed, **kw):
        kw.setdefault("extra", extra_setup)
        return build(idx, seed, **kw)

    # case 2 deep: 288bbc -> 0, eac0 -> 0 (fatal-stub block)
    out.append(build_x(2, seed, cm_extra={0x08288bbc: [0],
                                          0x0820eac0: [0]})); seed += 1
    out.append(build_x(2, seed, cm_extra={0x08288bbc: [0]})); seed += 1
    # case 1: 2651e4 -> AUX (byte+4 set), cb20 -> AUX2 (match)
    out.append(build_x(1, seed, cm_extra={0x082651e4: [AUX],
                                          0x081fcb20: [AUX2]})); seed += 1
    # case 1 tail: f954 -> 0 with frame halfwords (0xf000, 0x47)
    out.append(build_x(1, seed, cm_extra={
        0x0821f954: [{"ret": 0, "writes": [(1, 0, struct.pack("<HH", 0xf000, 0x47))]}]})); seed += 1
    # case 3: 2114b8 -> 0 (find fallback); 212ec4 -> obj
    out.append(build_x(3, seed, cm_extra={0x082114b8: [0]})); seed += 1
    out.append(build_x(3, seed, cm_extra={0x08212ec4: [OBJ]})); seed += 1
    # case 3 tail: f954 -> 0 with response halfwords; cb20 -> AUX2
    out.append(build_x(3, seed, cm_extra={
        0x0821f954: [{"ret": 0, "writes": [(1, 0, struct.pack("<HH", 0xf000, 0x47))]}],
        0x081fcb20: [AUX2]})); seed += 1
    # case 4: global byte 0, fdb00 -> 0x40, 77440 -> 0 (fr byte 0)
    out.append(build_x(4, seed, pokes={0x14232ce8: b"\x00"},
                       cm_extra={0x081fdb00: [0x40],
                                 0x08277440: [{"ret": 0, "writes": [(1, 0, b"\x00")]}]})); seed += 1
    # case 4: 212ec4 -> 0 (212e8c path)
    out.append(build_x(4, seed, cm_extra={0x08212ec4: [0]})); seed += 1
    # case 4: global byte 0, fdb00 -> 0x41 (1a10 path)
    out.append(build_x(4, seed, pokes={0x14232ce8: b"\x00"},
                       cm_extra={0x081fdb00: [0x41]})); seed += 1
    # case 5: 77440 -> 0 with fr[0x1c] = 1, hw14 bit7+bit8 set
    out.append(build_x(5, seed, hw14=0x01c0,
                       cm_extra={0x08277440: [{"ret": 0, "writes": [(1, 0, b"\x01")]}]})); seed += 1
    # case 5: ae8 -> 1 then 0xff-path; ae8 -> 5,0 + loop A table poke
    out.append(build_x(5, seed, cm_extra={0x08210ae8: [1, 0]})); seed += 1
    out.append(build_x(5, seed,
                       pokes={0x14232d58 + 0x14: struct.pack("<H", 0x0400)},
                       cm_extra={0x08210ae8: [5, 0],
                                 0x081ff2b0: [AUX, AUX, AUX, AUX, AUX]})); seed += 1
    # case 8/9: f298 -> 0
    out.append(build_x(8, seed, cm_extra={0x0820f298: [0]})); seed += 1
    out.append(build_x(9, seed, cm_extra={0x0820f298: [0]})); seed += 1
    # case 20: cb20 -> 0
    out.append(build_x(20, seed, cm_extra={0x081fcb20: [0]})); seed += 1
    # case 25: ev+4 -> string ptr; e4ae -> 0 (scan, base d2)
    def str_setup(scr):
        extra_setup(scr)
        struct.pack_into("<I", scr, 0x204, S + 0xA00)
    out.append(build_x(25, seed, extra=str_setup,
                       cm_extra={0x0820e4ae: [0],
                                 0x081cb184: [0, 0, 0]})); seed += 1
    # case 25: e4ae -> nonzero, 0 (r7=1, base d8)
    out.append(build_x(25, seed, extra=str_setup,
                       cm_extra={0x0820e4ae: [AUX, 0],
                                 0x081cb184: [0, 0, 0]})); seed += 1
    return out


def generic_cases2(addr, span):
    """Wave 2: zeroed-field objects and byte-stream objects."""
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    fn = gen_band.Func(addr, span, md)
    exts = sorted(fn.ext_calls)
    S = ae2.VMA_SCRATCH
    O1, O2, O3 = S + 0x200, S + 0x500, S + 0x800
    out = []
    seed = 12000

    def zero_scratch():
        scr = bytearray(0x10000)
        for o in (O1, O2, O3):
            struct.pack_into("<I", scr, o - S, o)
            struct.pack_into("<I", scr, o - S + 4, O2)
        return bytes(scr)

    def stream_scratch():
        scr = bytearray(0x10000)
        pat = bytes([0x0d, 0x00, 0x47, 0xf0, 0x01, 0x02, 0x03, 0x04])
        for o in (O1, O2, O3):
            for j in range(0x100):
                scr[o - S + j] = pat[j % len(pat)]
            struct.pack_into("<I", scr, o - S, O2)
            struct.pack_into("<I", scr, o - S + 0x40, O3)
        return bytes(scr)

    for scr_fn in (zero_scratch, stream_scratch):
        for cm in (None, {t: [0] for t in exts},
                   {t: [O2] for t in exts}):
            for a0 in (O1, O2, 0, 1, 2, 3, 5, 8, 13):
                out.append(_case(_regs(a0, O2, O3, O1), seed=seed,
                                 call_model=cm, scratch=scr_fn()))
                seed += 1
            for a1 in (O1, O3, 0, 2):
                out.append(_case(_regs(O1, a1, O3, O2), seed=seed,
                                 call_model=cm, scratch=scr_fn()))
                seed += 1
            for a2 in (O2, O1, 0):
                out.append(_case(_regs(O1, O2, a2, O3), seed=seed,
                                 call_model=cm, scratch=scr_fn()))
                seed += 1
    return out


def cases_08272764():
    S = ae2.VMA_SCRATCH
    out = generic_cases(0x08272764, 298) + generic_cases2(0x08272764, 298)
    for c in out:
        p = dict(c.get("pokes") or {})
        p[0x14241434] = struct.pack("<H", 1)
        p[0x14241430] = struct.pack("<I", S + 0x500)
        c["pokes"] = p
    return out


BUILDERS = {"0x082115cc": cases_082115cc,
            "0x08272764": cases_08272764}


# ------------------------------------------------------------ generic
def generic_cases(addr, span):
    """Generic steering matrix for the band records: dispatch-index
    sweeps on a0, valid patterned objects on a1/a2 (and a0), and
    callee-return variants (stub / all-zero / object-returning)
    for the record's own external callees."""
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    fn = gen_band.Func(addr, span, md)
    exts = sorted(fn.ext_calls)
    S = ae2.VMA_SCRATCH
    O1, O2, O3 = S + 0x200, S + 0x500, S + 0x800

    def scratch(seed):
        scr = bytearray(0x10000)
        objs = [O1, O2, O3]
        for oi, o in enumerate(objs):
            off = o - S
            for j in range(0, 0x100, 4):
                struct.pack_into("<I", scr, off + j,
                                 objs[(oi + j // 4) % 3])
            for j in range(0x100, 0x180):
                scr[off - 0x100 + j] = 0  # no-op guard
            for j in range(0, 0x80, 2):
                struct.pack_into("<H", scr, off + j,
                                 (seed + j // 2) & 0xFFFF)
            for j in range(0x80, 0x100):
                scr[off + j] = (seed * 3 + j) & 0xFF
        return bytes(scr)

    out = []
    seed = 9000
    a0s = [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15,
           16, 20, 24, 32, 48, 64, 0x47, 0x7F, 0xFF, O1, O2, O3]
    cms = [None,
           {t: [0] for t in exts},
           {t: [O2] for t in exts},
           {t: [0, O2, 1] for t in exts}]
    for ci, cm in enumerate(cms):
        for a0 in a0s:
            regs = _regs(a0, O2, O3, O1)
            out.append(_case(regs, seed=seed, call_model=cm,
                             scratch=scratch(seed)))
            seed += 1
        for a1 in (0, 1, 2, O1, O3):
            regs = _regs(O1, a1, O3, O2)
            out.append(_case(regs, seed=seed, call_model=cm,
                             scratch=scratch(seed)))
            seed += 1
        for a2 in (0, 1, O2, O1):
            regs = _regs(O1, O2, a2, O3)
            out.append(_case(regs, seed=seed, call_model=cm,
                             scratch=scratch(seed)))
            seed += 1
    return out


def main():
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    img = cprobe.IMAGE.read_bytes()
    mode = sys.argv[1] if len(sys.argv) > 1 else "std"
    only = set(sys.argv[2:])
    out = {}
    if OUT.exists():
        out = json.loads(OUT.read_text())["adjudications"]

    if mode == "spans":
        res = {}
        for addr_s, (symbol, src, size, leaf, span) in sorted(ENTRIES.items()):
            addr = int(addr_s, 16)
            if addr_s == "0x082115cc":
                res[addr_s] = {"ledger": size, "span": span,
                               "cand_header": cand_header_span(src)}
                continue
            try:
                cspan, ext = co_span(addr, size)
            except Exception as e:
                res[addr_s] = {"ledger": size, "error": str(e)}
                continue
            res[addr_s] = {"ledger": size, "span": cspan,
                           "extended": ext,
                           "cand_header": cand_header_span(src),
                           "cand_match": cand_header_span(src) == cspan}
        print(json.dumps(res, indent=1))
        (DECOMP / "cwork/spans-do.json").write_text(json.dumps(res, indent=1))
        return

    spans = {}
    if (DECOMP / "cwork/spans-do.json").exists():
        spans = json.loads((DECOMP / "cwork/spans-do.json").read_text())

    for addr_s, (symbol, src, size, leaf, span) in sorted(ENTRIES.items()):
        if only and addr_s not in only:
            continue
        addr = int(addr_s, 16)
        if span is None:
            span = spans[addr_s]["span"]
        orig = img[addr - cprobe.FLASH_OF_RAW0:
                   addr - cprobe.FLASH_OF_RAW0 + span]
        cand = vdn.build_cand(symbol, src, addr, span, leaf)
        adj = out.get(addr_s, {"address": addr_s, "symbol": symbol,
                               "ledger_size": size, "span": span})
        if mode == "std":
            verdict, detail = ae2.semantic_check_vma(
                orig, cand, addr, cases=128, returns_value=True)
            adj["extended_verdict"] = verdict
            adj["extended_detail"] = detail
            try:
                fn = gen_band.Func(addr, span, md)
            except Exception as e:
                adj["blocks_total"] = None
                adj["blocks_uncovered"] = [f"gen_band: {e}"]
                out[addr_s] = adj
                print(json.dumps(adj), flush=True)
                OUT.write_text(json.dumps({"adjudications": out}, indent=1))
                continue
            hit, completed = vdn.std_coverage_hit(fn, orig)
            covered, uncovered = vdn.blocks_of(fn, hit)
            adj["blocks_total"] = len(fn.blocks)
            adj["blocks_covered"] = len(covered)
            adj["blocks_uncovered"] = [f"0x{b:08x}" for b in uncovered]
            adj["coverage_cases_completed"] = completed
            frame_delta = None
            if verdict != "PASS":
                frame_delta = vb.classify_frame_address(orig, cand, addr)
                if frame_delta is not None:
                    adj["frame_delta"] = frame_delta
            if frame_delta is not None and not uncovered:
                adj["adjudication"] = "confirmed C-semantic (frame-address caveat)"
            elif verdict == "PASS" and not uncovered:
                adj["adjudication"] = "confirmed C-semantic"
            elif verdict == "PASS":
                adj["adjudication"] = ("STAYS asm: differentials PASS "
                                       "but blocks unexercised: "
                                       + ", ".join(adj["blocks_uncovered"]))
            else:
                adj["adjudication"] = f"STAYS asm: differential {verdict}"
        elif mode == "dir":
            cases = BUILDERS[addr_s]() if addr_s in BUILDERS else \
                generic_cases(addr, span)
        elif mode == "dir2":
            cases = generic_cases(addr, span) + generic_cases2(addr, span)
            compared, fail, hit = vdn.directed_run(orig, cand, addr, cases)
            fn = gen_band.Func(addr, span, md)
            shit, _ = vdn.std_coverage_hit(fn, orig)
            covered, uncovered = vdn.blocks_of(fn, shit | hit)
            adj["directed_compared"] = compared
            adj["directed_fail"] = fail
            adj["blocks_total"] = len(fn.blocks)
            adj["blocks_covered"] = len(covered)
            adj["blocks_uncovered"] = [f"0x{b:08x}" for b in uncovered]
            adj["adjudication"] = (
                f"directed(1+2): compared={compared} fail={fail} "
                f"blocks {len(covered)}/{len(fn.blocks)}")
            out[addr_s] = adj
            print(json.dumps(adj), flush=True)
            OUT.write_text(json.dumps({"adjudications": out}, indent=1))
            continue
            compared, fail, hit = vdn.directed_run(orig, cand, addr, cases)
            fn = gen_band.Func(addr, span, md)
            shit, _ = vdn.std_coverage_hit(fn, orig)
            covered, uncovered = vdn.blocks_of(fn, shit | hit)
            adj["directed_compared"] = compared
            adj["directed_fail"] = fail
            adj["blocks_total"] = len(fn.blocks)
            adj["blocks_covered"] = len(covered)
            adj["blocks_uncovered"] = [f"0x{b:08x}" for b in uncovered]
            adj["adjudication"] = (
                f"directed: compared={compared} fail={fail} "
                f"blocks {len(covered)}/{len(fn.blocks)}")
        out[addr_s] = adj
        print(json.dumps(adj), flush=True)
        OUT.write_text(json.dumps({"adjudications": out}, indent=1))


if __name__ == "__main__":
    main()
