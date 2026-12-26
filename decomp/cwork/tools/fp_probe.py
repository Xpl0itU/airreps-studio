#!/usr/bin/env python3
"""fp_probe — Task FP band-1 driver: local generation + ae2 ladder.

Generates candidates for a population file (population-fp-band1.json
shape) with gen_band's Sim/Nat backends (LOCAL generation only — the
delegation rules' privacy gate bars firmware-derived material from
external models), probes each candidate with ae2_probe.probe_fn
(byte ladder across 4 compilers x 4 opt levels, then the seeded
semantic ladder), keeps the best tier per record, and writes a
verify_band-format merged results file. Checkpointed per record.

Usage: fp_probe.py --population cwork/population-fp-band1.json
       --out cwork/results-fp-band1.json [--limit N] [--offset N]
Run with the decomp-tools venv python.
"""
import argparse
import importlib.util
import json
import os
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import gen_band  # noqa: E402

_spec = importlib.util.spec_from_file_location("ae2_probe", HERE / "ae2_probe.py")
ae2 = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(ae2)

sys.path.insert(0, str(DECOMP / "tools" / "gl"))
import ae2run_probe  # noqa: E402

# Pool runs use the daemon probe's parallel ladder (Task HD);
# the parity harness drives probe_fn_rs directly at ladder_par=1.
os.environ.setdefault("AE2RUN_PROBE_PAR", "4")

TIER_RANK = {"C-byte": 3, "C-semantic": 2, "asm": 1, "unproven": 0}


LEDGER_ADDRS = sorted(v["address"] for v in
                      json.loads((DECOMP / "ledger.json").read_text()).values())


def gen_candidates(fn_row, cand_root, md):
    """Write sim (+nat when it renders) candidates; return manifest entries."""
    addr = int(fn_row["address"], 16)
    size = fn_row["size"]
    name = fn_row["symbol"]
    try:
        fn = gen_band.Func(addr, size, md)
    except gen_band.Unsupported as e:
        # Span lesson (TBH truncation): if a tbb/tbh case target lands
        # past the census extent but inside the gap to the next entry,
        # retry once with the extended span and record it.
        nxt = next((a for a in LEDGER_ADDRS if a > addr), None)
        if "out of span" not in str(e) or nxt is None or nxt - addr <= size:
            return [], f"cfg: {e}"
        try:
            fn = gen_band.Func(addr, nxt - addr, md)
        except gen_band.Unsupported as e2:
            return [], f"cfg: {e}; extended span also failed: {e2}"
        size = max(a + i.size for a, i in fn.insns.items()) - addr
        fn = gen_band.Func(addr, size, md)
        fn_row = {**fn_row, "size": size, "extent_extended": True,
                  "ledger_size": fn_row["size"]}
    rv = not gen_band.r0_dead_at_exits(fn)
    dis = "\n".join(f" *   0x{i.address:08x}  {i.mnemonic} {i.op_str}"
                    for _, i in sorted(fn.insns.items()))
    out = []
    for backend, cls in (("sim", gen_band.Sim), ("nat", gen_band.Nat)):
        try:
            if backend == "sim":
                try:
                    body, helpers = cls(fn).render(name)
                except gen_band.Unsupported as e:
                    if "FP_HARD" not in str(e):
                        raise
                    # Task FQ: the generator's own FP refusal
                    # is the declaration evidence — declare the
                    # record in FP_HARD (the Task FI tier) and
                    # render again; the probe/verify path then
                    # builds hard-float and observes s0.
                    gen_band.FP_HARD.add(addr)
                    fn_row = {**fn_row, "fp_hard": True}
                    body, helpers = cls(fn).render(name)
            else:
                body, helpers = cls(fn).render(name), False
        except Exception:
            # A backend crash on one shape (e.g. Nat.expr TypeError)
            # must not kill the shard: that backend yields no
            # candidate for this record; the other backend decides.
            continue
        extdecls = "".join(
            f"uint32_t ext_{t:08x}(uint32_t, uint32_t, uint32_t, "
            f"uint32_t);\n" for t in sorted(fn.ext_calls))
        src = f"""/*
 * {name} — S865 CM4 image, flash 0x{addr:08X}, {size} bytes.
 * GENERATED candidate (tools/gen_band.py, {backend} backend) from
 * the original:
{dis}
 * Proof decides: this file converts nothing until the ae2_probe
 * ladder records C-byte or C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

{extdecls}{gen_band.HELPERS if helpers else ''}{body}"""
        d = cand_root / backend
        d.mkdir(parents=True, exist_ok=True)
        fname = f"{name}__{addr:08x}.c"
        (d / fname).write_text(src)
        ent = {"address": fn_row["address"], "symbol": name,
               "size": size, "leaf": True, "returns_value": rv,
               "source": f"cwork/fp-band1/{backend}/{fname}",
               "group": f"fp-band1-{backend}"}
        if fn_row.get("fp_hard"):
            ent["fp_hard"] = True
        if fn_row.get("extent_extended"):
            ent["extent_extended"] = True
            ent["ledger_size"] = fn_row["ledger_size"]
        out.append(ent)
    return out, None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--population", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--cand-root", default="cwork/fp-band1")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--offset", type=int, default=0)
    ap.add_argument("--cases", type=int, default=32)
    args = ap.parse_args()
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    pop = json.loads((DECOMP / args.population).read_text())
    rows = pop["functions"][args.offset:]
    if args.limit:
        rows = rows[:args.limit]
    outp = DECOMP / args.out
    merged = {"functions": {}}
    if outp.exists():
        merged = json.loads(outp.read_text())
    cand_root = DECOMP / args.cand_root
    for row in rows:
        addr_s = row["address"]
        if addr_s in merged["functions"]:
            continue
        cands, err = gen_candidates(row, cand_root, md)
        if err or not cands:
            merged["functions"][addr_s] = {
                "address": addr_s, "symbol": row["symbol"],
                "size": row["size"], "leaf": True, "tier": "asm",
                "tier_detail": f"no candidate generated ({err or 'both backends unsupported'})",
                "source": None}
            outp.write_text(json.dumps(merged, indent=1))
            print(f"{addr_s}: no candidate ({err})", flush=True)
            continue
        best = None
        for cand in cands:
            # Daemon probe (Task HD); ae2.probe_fn stays as ground
            # truth and as the shim's tripwire fallback.
            res, _, _ = ae2run_probe.probe_fn_rs(cand, args.cases)
            if best is None or TIER_RANK.get(res["tier"], 0) > TIER_RANK.get(best["tier"], 0):
                best = res
            if best["tier"] == "C-byte":
                break
        merged["functions"][addr_s] = best
        outp.write_text(json.dumps(merged, indent=1))
        print(f"{addr_s} {row['symbol']}: {best['tier']} "
              f"({best.get('semantic_build', best.get('tier_detail', ''))})",
              flush=True)
    n = merged["functions"]
    from collections import Counter
    print("tiers:", Counter(v["tier"] for v in n.values()))


if __name__ == "__main__":
    main()
