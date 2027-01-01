#!/usr/bin/env python3
"""OZ P3-B2S blob fn_diff: oa_fn_diff with the Rust candidate
compile replaced by a fixed blob (the record's packaged
build-form bytes). The blob object is a module-level singleton
so oa_fn_diff's identity tracking (id(cand) in rust_blob_ids)
marks it as the Rust leg and executes it at the cave.

Usage: blob_fn_diff.py <addr> <cave> <blob-file>
       [--corpora a,b,c] [--out report.json]
"""
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parents[2]
sys.path.insert(0, str(DECOMP / "cwork/tools"))
sys.path.insert(0, str(DECOMP / "tools"))

import os

# PR-P1-W2B: same instrument fix as oa_fn_diff.py — drop the
# caller's snapshot-6 recipe env so fn_diff's C reference leg
# compiles at the record's declared build (see oa_fn_diff.py).
os.environ.pop("NY_C_OPT", None)
os.environ.pop("NY_C_EXTRA", None)

import fn_diff_test as fdt  # noqa: E402
import oa_reloc  # noqa: E402

ft = fdt.ft
BLOB = b""


def blob_compile(cfg, src, opt, symbol, addr, span, tag):
    return BLOB


def main():
    global BLOB
    import argparse
    ap = argparse.ArgumentParser()
    ap.add_argument("addr")
    ap.add_argument("cave")
    ap.add_argument("blob")
    ap.add_argument("--harvest")
    ap.add_argument("--corpora", default="a,b,c")
    ap.add_argument("--max-b", type=int, default=160)
    ap.add_argument("--out")
    args = ap.parse_args()
    addr = int(args.addr, 16)
    cave = int(args.cave, 16)
    BLOB = Path(args.blob).read_bytes()

    RS = fdt._load_rs_driver()
    fdt.RS = RS
    RS.rs_compile_candidate = blob_compile

    orig_adjudicate = fdt.adjudicate

    def adjudicate_at(addr_, size, src_rel, build):
        ft.CAND_ADDR = cave if str(src_rel).endswith(".rs") \
            else None
        try:
            return orig_adjudicate(addr_, size, src_rel, build)
        finally:
            ft.CAND_ADDR = None

    fdt.adjudicate = adjudicate_at

    rust_blob_ids = set()
    orig_compile_candidates = fdt.compile_candidates

    def compile_candidates_tracked(addr_, rec, reg):
        orig, c_bytes, r_bytes = orig_compile_candidates(
            addr_, rec, reg)
        if r_bytes is not None:
            rust_blob_ids.add(id(r_bytes))
        return orig, c_bytes, r_bytes

    fdt.compile_candidates = compile_candidates_tracked

    orig_run_pair = fdt.run_pair

    def run_pair_reloc(orig, cand, addr_, regs, image, pokes,
                       case_id):
        ft.CAND_ADDR = cave if id(cand) in rust_blob_ids \
            else None
        try:
            return orig_run_pair(orig, cand, addr_, regs, image,
                                 pokes, case_id)
        finally:
            ft.CAND_ADDR = None

    fdt.run_pair = run_pair_reloc

    import json
    harvest = None
    if args.harvest:
        harvest = json.loads(Path(args.harvest).read_text())
    corpora = set(args.corpora.split(","))
    r = fdt.test_record(addr, fdt.registry(), fdt.ledger(),
                        harvest, corpora, args.max_b)
    r["cave"] = args.cave
    r["tool"] = "blob_fn_diff (fn_diff_test, candidate = " \
                "segment-extracted build-form bytes)"
    print(json.dumps(r, indent=1))
    if args.out:
        Path(args.out).write_text(json.dumps(
            {"tool": "blob_fn_diff", "results": [r]}, indent=1))
    return 1 if r["verdict"] == "DIVERGENT" else 0


if __name__ == "__main__":
    raise SystemExit(main())
