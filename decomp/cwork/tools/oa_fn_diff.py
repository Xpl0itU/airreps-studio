#!/usr/bin/env python3
"""oa_fn_diff — Task OA relocated LZ differential.

fn_diff_test.py with the Rust leg relocated: the Rust
candidate is linked at the record's cave address
(oa_reloc.make_relocated_compile, installed as
RS.rs_compile_candidate before fn_diff loads it) and
executed there (ft.CAND_ADDR set for the Rust legs only);
the C leg and the original run at the entry, exactly as
in fn_diff_test. Corpora (a)/(b)/(c), case ids, verdicts
and the report shape are fn_diff_test's own — this file
only installs the relocation and toggles CAND_ADDR:

  * corpus (a): fn_diff's adjudicate() wrapper — CAND_ADDR
    = cave while the probe source is the .rs, else None;
  * corpora (b)/(c): fn_diff's run_pair() wrapper —
    CAND_ADDR = cave when the candidate blob is the Rust
    blob compile_candidates produced (tracked by identity),
    else None.

Usage: oa_fn_diff.py <addr> <cave> [--harvest h.json]
       [--corpora a,b,c] [--max-b 160] [--out report.json]
Run with the decomp-tools venv python, AE2RUN_BIN pinned
to the OA daemon build.
"""
import argparse
import json
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import os

# Task PR-P1-W2B instrument fix: fn_diff's C leg is a reference
# compiled at the record's declared build (fn_diff_test
# resolve_record). The snapshot-6 recipe env a caller passes
# (NY_C_OPT / NY_C_EXTRA, e.g. regate190 recipe_env) must never
# move that reference: cprobe.compile_obj lets NY_C_OPT silently
# override every C compile in the process, which is how
# 0x0828f5bc's C reference was compiled -O2 instead of its
# declared gcc13@-Os and diverged from stock on its own. The
# gate driver's own recipe-env compile is by design and is a
# different process; here the env is dropped at startup.
os.environ.pop("NY_C_OPT", None)
os.environ.pop("NY_C_EXTRA", None)

import fn_diff_test as fdt  # noqa: E402
import oa_reloc  # noqa: E402

ft = fdt.ft


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("addr")
    ap.add_argument("cave")
    ap.add_argument("--harvest")
    ap.add_argument("--corpora", default="a,b,c")
    ap.add_argument("--max-b", type=int, default=160)
    ap.add_argument("--out")
    args = ap.parse_args()
    addr = int(args.addr, 16)
    cave = int(args.cave, 16)

    RS = fdt._load_rs_driver()
    fdt.RS = RS
    RS.rs_compile_candidate = oa_reloc.make_relocated_compile(
        RS, cave)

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

    harvest = None
    if args.harvest:
        harvest = json.loads(Path(args.harvest).read_text())
    corpora = set(args.corpora.split(","))
    r = fdt.test_record(addr, fdt.registry(), fdt.ledger(),
                        harvest, corpora, args.max_b)
    r["cave"] = args.cave
    r["tool"] = "oa_fn_diff (fn_diff_test, Rust leg relocated)"
    print(json.dumps(r, indent=1))
    if args.out:
        Path(args.out).write_text(json.dumps(
            {"tool": "oa_fn_diff", "results": [r]}, indent=1))
    return 1 if r["verdict"] == "DIVERGENT" else 0


if __name__ == "__main__":
    raise SystemExit(main())
