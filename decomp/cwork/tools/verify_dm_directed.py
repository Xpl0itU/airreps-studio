#!/usr/bin/env python3
"""verify_dm_directed — Task DM directed re-run for the 3 CX stays.

0x082817f4 / 0x0828b2e4 / 0x082d2604 each held by Task CX on
coverage alone (semantic PASS, 1/3 blocks unexercised):

  * 0x082817f4: block 0x082817fe (bx lr) taken iff the word at
    0x1424167c (=[0x14241518]+0x164) != a0. Coverage families never
    set a0 relative to that seeded RAM word. Directed cases compute
    the seeded word for a chosen case seed (ae2._seeded_page is
    deterministic) and set a0 == word (tail-call path) or
    a0 == word^0xA5A5A5A5 (return path), plus zero-RAM variants.
  * 0x0828b2e4: block 0x0828b2f2 (bx lr) taken iff the byte at
    0x142418f4 == a0 (full-width cmp against the zero-extended
    byte). Directed cases set a0 == seeded byte / a0 != it, plus
    zero-RAM variants.
  * 0x082d2604: block 0x082d2610 (the != 0x0e return-0 block is the
    covered one; the unexercised block is the 0x0e fall-through
    body starting 0x082d2610) taken iff *(u8*)(a0 + *(u16*)a0 - 8)
    == 0x0e. Directed cases point a0 into VMA_SCRATCH with a
    crafted object: u16 offset in {8,16,32,255}, byte 0x0e at
    a0+off-8, payload byte at a0+off, a1 swept.

Per function: 128-case VMA differential (unchanged), directed
differential over the directed cases (AAPCS-observable state),
block coverage over verify_band.coverage_cases PLUS directed
cases. Promotion rule: C-semantic iff all three PASS / full.
Output: adjudication-dm-directed.json.
Run with the decomp-tools venv python from decomp/.
"""
import importlib.util
import json
import random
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

TARGETS = {
    "0x082817f4": dict(size=16, symbol="fn_082817f4",
                       src="cwork/residue2/fn_082817f4__082817f4.c",
                       leaf=False),
    "0x0828b2e4": dict(size=16, symbol="fn_0828b2e4",
                       src="cwork/residue2/fn_0828b2e4__0828b2e4.c",
                       leaf=False),
    "0x082d2604": dict(size=26, symbol="fn_082d2604",
                       src="cwork/residue2/fn_082d2604__082d2604.c",
                       leaf=True),
}


def seeded_at(addr, case):
    page = addr & ~(ae2.PAGE - 1)
    data = ae2._seeded_page(page, case)
    return data[addr - page: addr - page + 4]


def base_regs():
    return [ae2.VMA_SCRATCH + 0x100 + 4 * k for k in range(13)]


def directed_cases(addr_s):
    """Yield (regs, scratch, case_seed, zero_ram)."""
    out = []
    rnd_scratch = bytes(random.Random(7).randrange(256)
                        for _ in range(4096)) + b"\x00" * (0x10000 - 4096)
    if addr_s == "0x082817f4":
        for i, seed in enumerate(range(2000, 2008)):
            word = struct.unpack("<I", seeded_at(0x1424167C, seed))[0]
            for a0 in (word, word ^ 0xA5A5A5A5, 0, 1):
                regs = base_regs(); regs[0] = a0
                out.append((regs, rnd_scratch, seed, False))
        for a0 in (0, 1, 0xFFFFFFFF):
            regs = base_regs(); regs[0] = a0
            out.append((regs, rnd_scratch, 3000, True))
    elif addr_s == "0x0828b2e4":
        for seed in range(2100, 2108):
            b = seeded_at(0x142418F4, seed)[0]
            for a0 in (b, b ^ 0xFF, b | 0x100, 0):
                regs = base_regs(); regs[0] = a0
                out.append((regs, rnd_scratch, seed, False))
        for a0 in (0, 7):
            regs = base_regs(); regs[0] = a0
            out.append((regs, rnd_scratch, 3100, True))
    elif addr_s == "0x082d2604":
        for off in (8, 16, 32, 255):
            for payload, a1 in ((0x25, 0x10), (0x10, 0x10), (0x00, 0x00),
                                (0xFF, 0x01), (0x80, 0xFF)):
                scr = bytearray(0x10000)
                struct.pack_into("<H", scr, 0x100, off)
                scr[0x100 + off - 8] = 0x0E
                scr[0x100 + off] = payload
                regs = base_regs()
                regs[0] = ae2.VMA_SCRATCH + 0x100
                regs[1] = a1
                out.append((regs, bytes(scr), 3200 + off, False))
        # non-0x0e control cases
        for marker in (0x00, 0x0D, 0x0F):
            scr = bytearray(0x10000)
            struct.pack_into("<H", scr, 0x100, 16)
            scr[0x100 + 8] = marker
            scr[0x100 + 16] = 0x25
            regs = base_regs(); regs[0] = ae2.VMA_SCRATCH + 0x100
            regs[1] = 0x10
            out.append((regs, bytes(scr), 3300, False))
    return out


def main():
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    img = cprobe.IMAGE.read_bytes()
    adjudications = {}
    for addr_s, cfg_t in TARGETS.items():
        addr = int(addr_s, 16)
        size = cfg_t["size"]
        orig = img[addr - cprobe.FLASH_OF_RAW0:
                   addr - cprobe.FLASH_OF_RAW0 + size]
        cfg = dict(cprobe.COMPILERS["gcc13"])
        cfg["extra"] = list(cfg.get("extra", [])) + \
            ["-include", str(HERE / "ghidra_types.h")]
        src = DECOMP / cfg_t["src"]
        obj = cprobe.compile_obj(cfg, src, "-Os",
                                 f"dm_{cfg_t['symbol']}_gcc13")
        if cfg_t["leaf"]:
            cand = cprobe.section_bytes(cfg, obj, cfg_t["symbol"],
                                        f"dm_{cfg_t['symbol']}_gcc13_x")
        else:
            cand = cprobe.vma_bytes(cfg, obj, cfg_t["symbol"], addr,
                                    size, f"dm_{cfg_t['symbol']}_gcc13_x")
        verdict, detail = ae2.semantic_check_vma(orig, cand, addr,
                                                 cases=128,
                                                 returns_value=True)
        # directed differential
        dir_compared = 0
        dir_fail = None
        for idx, (regs, scratch, seed, zero_ram) in \
                enumerate(directed_cases(addr_s)):
            o, oerr, _ = ae2._run_vma(orig, addr, regs, scratch, seed,
                                      zero_ram=zero_ram)
            if o is None:
                dir_fail = f"directed case {idx}: original ({oerr})"
                break
            c, cerr, _ = ae2._run_vma(cand, addr, regs, scratch, seed,
                                      zero_ram=zero_ram)
            if c is None:
                dir_fail = f"directed case {idx}: candidate ({cerr})"
                break
            dir_compared += 1
            o_mem = {k: v for k, v in o[2].items() if k != "stack"}
            c_mem = {k: v for k, v in c[2].items() if k != "stack"}
            cmp_regs = [0] + list(range(4, 12))
            if [i for i in cmp_regs if o[0][i] != c[0][i]] \
                    or o[1] != c[1] or o_mem != c_mem:
                dir_fail = (f"directed case {idx}: observable differs "
                            f"(orig r0=0x{o[0][0]:08X} "
                            f"cand r0=0x{c[0][0]:08X})")
                break
        dir_verdict = "PASS" if dir_fail is None and dir_compared >= 6 \
            else ("FAIL" if dir_fail else "INCONCLUSIVE")
        # coverage: vb families + directed
        fn = gen_band.Func(addr, size, md)
        hit = set()
        completed = 0
        all_cases = []
        for idx, (regs, zero_ram) in enumerate(vb.coverage_cases(addr)):
            rng = random.Random(idx * 7919 + addr)
            scratch = b"\x00" * 0x10000 if zero_ram else \
                bytes(rng.randrange(256) for _ in range(4096)) + \
                b"\x00" * (0x10000 - 4096)
            all_cases.append((regs, scratch, idx, zero_ram))
        all_cases += directed_cases(addr_s)
        for regs, scratch, seed, zero_ram in all_cases:
            if vb._run_cov(orig, addr, regs, scratch, seed, zero_ram,
                           hit):
                completed += 1
        covered, uncovered = [], []
        for baddr, blk in sorted(fn.blocks.items()):
            bend = blk[-1].address + blk[-1].size
            (covered if any(baddr <= h < bend for h in hit)
             else uncovered).append(baddr)
        if verdict == "PASS" and dir_verdict == "PASS" and not uncovered:
            adj_text = "confirmed C-semantic"
        elif verdict != "PASS":
            adj_text = f"STAYS asm: extended differential {verdict}"
        elif dir_verdict != "PASS":
            adj_text = (f"STAYS asm: directed differential "
                        f"{dir_verdict}: {dir_fail}")
        else:
            adj_text = ("STAYS asm: differentials PASS but blocks "
                        f"unexercised: {[f'0x{b:08x}' for b in uncovered]}")
        adj = {"address": addr_s, "symbol": cfg_t["symbol"],
               "extended_verdict": verdict, "extended_detail": detail,
               "directed_verdict": dir_verdict,
               "directed_detail": dir_fail or
               f"{dir_compared} directed cases: registers + non-stack "
               "memory writes identical",
               "blocks_total": len(fn.blocks),
               "blocks_covered": len(covered),
               "blocks_uncovered": [f"0x{b:08x}" for b in uncovered],
               "coverage_cases_completed": completed,
               "adjudication": adj_text}
        adjudications[addr_s] = adj
        print(json.dumps(adj, indent=1), flush=True)
    (DECOMP / "cwork/adjudication-dm-directed.json").write_text(
        json.dumps({"adjudications": adjudications}, indent=1))


if __name__ == "__main__":
    main()
