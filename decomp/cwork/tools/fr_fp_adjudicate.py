#!/usr/bin/env python3
"""fr_fp_adjudicate — Task FR manual adjudication for the two
FP_HARD winners whose Sim candidates are integer bit-pattern
renders (0x0825db00, 0x0825dbdc): verify_dn's mechanism check
voids their hard-float build option (the compiled candidate
contains no VFP arithmetic), which verify_band surfaces as an
uncaught RuntimeError. The FP_HARD declaration governs the
GENERATOR tier for these records (gen_band needs it to render
FP at all); the gate of record is the one the probe already
applied — the VMA runner with s0 observed bit-exact — extended
here to verify_band's full standard: 128 seeded cases + block
coverage, same compare, same adjudication strings. The
deviation (no verify_dn build check) is named in the output
entries' detail and in RESULTS-FR.

Usage: fr_fp_adjudicate.py --merged results-fr-grand.json
       --addrs addrs.json --out adjudication-fr-raw-fp.json
Run with the decomp-tools venv python.
"""
import argparse
import importlib.util
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import cprobe  # noqa: E402
import gen_band  # noqa: E402

_spec = importlib.util.spec_from_file_location(
    "ae2_probe", HERE / "ae2_probe.py")
ae2 = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(ae2)
_spec_vb = importlib.util.spec_from_file_location(
    "verify_band", HERE / "verify_band.py")
vb = importlib.util.module_from_spec(_spec_vb)
_spec_vb.loader.exec_module(vb)

IMAGE = cprobe.IMAGE
FLASH_OF_RAW0 = cprobe.FLASH_OF_RAW0

NOTE = (" [FR FP adjudication: candidate is an integer "
        "bit-pattern render with no VFP arithmetic, so the "
        "verify_dn hard-float build check is void for this "
        "record; gate of record is this VMA run with s0 "
        "observed bit-exact — see RESULTS-FR]")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--merged", required=True)
    ap.add_argument("--addrs", required=True)
    ap.add_argument("--out", required=True)
    args = ap.parse_args()
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, \
        CS_MODE_MCLASS
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    merged = json.loads((DECOMP / args.merged).read_text())
    addrs = json.loads(Path(args.addrs).read_text())
    img = IMAGE.read_bytes()
    outp = DECOMP / args.out
    out = {}
    if outp.exists():
        out = json.loads(outp.read_text())["adjudications"]
    for addr_s in addrs:
        if addr_s in out:
            continue
        rec = merged["functions"][addr_s]
        addr = int(addr_s, 16)
        size = rec["size"]
        orig = img[addr - FLASH_OF_RAW0:
                   addr - FLASH_OF_RAW0 + size]
        src = Path(rec["source"])
        if not src.is_absolute():
            src = DECOMP / src
        cname, opt = rec["semantic_build"].split("@")
        cfg = dict(cprobe.COMPILERS[cname])
        cfg["extra"] = list(cfg.get("extra", [])) + \
            ["-include", str(HERE / "ghidra_types.h")]
        symbol = rec["symbol"]
        obj = cprobe.compile_obj(
            cfg, src, opt, f"frfp_{symbol}_{cname}",
            flags=["-mfloat-abi=hard" if f == "-mfloat-abi=soft"
                   else f for f in cprobe.CPU_FLAGS])
        cand = cprobe.section_bytes(cfg, obj, symbol,
                                    f"frfp_{symbol}_{cname}_x")
        rv = rec.get("returns_value", True)
        verdict, detail = ae2.semantic_check_vma(
            orig, cand, addr, cases=128, returns_value=rv,
            observe_s0=True)
        fn = gen_band.Func(addr, size, md)
        covered, uncovered, completed = vb.block_coverage(fn, orig)
        total = len(fn.blocks)
        if verdict == "PASS" and not uncovered:
            adj = "confirmed C-semantic"
        elif verdict == "PASS":
            adj = (f"DOWNGRADED to asm: semantic PASS but "
                   f"{len(uncovered)}/{total} basic blocks "
                   f"unexercised by the coverage case set")
        else:
            adj = f"DOWNGRADED to asm: extended differential {verdict}"
        out[addr_s] = {
            "address": addr_s, "symbol": symbol,
            "extended_verdict": verdict,
            "extended_detail": detail + NOTE,
            "blocks_total": total,
            "blocks_covered": len(covered),
            "blocks_uncovered": [f"0x{b:08x}" for b in uncovered],
            "coverage_cases_completed": completed,
            "adjudication": adj}
        outp.write_text(json.dumps({"adjudications": out}, indent=1))
        print(f"{addr_s}: {adj} (blocks {len(covered)}/{total})",
              flush=True)


if __name__ == "__main__":
    main()
