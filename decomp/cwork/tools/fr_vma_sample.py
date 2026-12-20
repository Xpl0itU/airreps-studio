#!/usr/bin/env python3
"""fr_vma_sample — Task FR class experiment: for sampled probe
records, rebuild the winning candidate exactly as verify_band
does and run ae2_probe.semantic_check_vma (the faithful runner:
r0 + r4-r11 + SP + non-stack memory) at 32 cases. Used to test
whether pipeline-model FAILs whose first differing register is
call-clobbered (r1/r2/r3/r12) are false FAILs of the pipeline
model's all-13-register compare.

Usage: fr_vma_sample.py --merged results-fr-grand.json
       --addrs addrs.json --out results-fr-vma-sample.json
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

_spec = importlib.util.spec_from_file_location(
    "ae2_probe", HERE / "ae2_probe.py")
ae2 = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(ae2)

IMAGE = cprobe.IMAGE
FLASH_OF_RAW0 = cprobe.FLASH_OF_RAW0


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--merged", required=True)
    ap.add_argument("--addrs", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--cases", type=int, default=32)
    args = ap.parse_args()
    merged = json.loads((DECOMP / args.merged).read_text())
    addrs = json.loads(Path(args.addrs).read_text())
    img = IMAGE.read_bytes()
    out = {}
    outp = DECOMP / args.out
    if outp.exists():
        out = json.loads(outp.read_text())
    for addr_s in addrs:
        if addr_s in out:
            continue
        rec = merged["functions"][addr_s]
        addr = int(addr_s, 16)
        size = rec["size"]
        orig = img[addr - FLASH_OF_RAW0: addr - FLASH_OF_RAW0 + size]
        src = Path(rec["source"])
        if not src.is_absolute():
            src = DECOMP / src
        cname, opt = rec["semantic_build"].split("@")
        cfg = dict(cprobe.COMPILERS[cname])
        cfg["extra"] = list(cfg.get("extra", [])) + \
            ["-include", str(HERE / "ghidra_types.h")]
        symbol = rec["symbol"]
        fp_rec = bool(rec.get("fp_hard"))
        obj = cprobe.compile_obj(
            cfg, src, opt, f"frsample_{symbol}_{cname}",
            flags=(["-mfloat-abi=hard" if f == "-mfloat-abi=soft"
                    else f for f in cprobe.CPU_FLAGS]
                   if fp_rec else None))
        cand = cprobe.section_bytes(cfg, obj, symbol,
                                    f"frsample_{symbol}_{cname}_x")
        rv = rec.get("returns_value", True)
        verdict, detail = ae2.semantic_check_vma(
            orig, cand, addr, cases=args.cases, returns_value=rv,
            observe_s0=fp_rec)
        out[addr_s] = {"vma_verdict": verdict, "vma_detail": detail,
                       "pipeline_detail": rec.get("tier_detail")}
        outp.write_text(json.dumps(out, indent=1))
        print(f"{addr_s}: VMA {verdict} — {detail[:110]}", flush=True)
    from collections import Counter
    print(Counter(v["vma_verdict"] for v in out.values()))


if __name__ == "__main__":
    main()
