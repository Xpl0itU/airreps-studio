#!/usr/bin/env python3
"""gi_diag — Task GI dynamic diagnosis of the surviving
"satisfied but not entered" class (the E-STATE
homework): re-run sample records through
gi_formed.adjudicate_sized with the trace hook on; for
each drawn passing joint case whose target stayed
uncovered, walk the intended path against the blocks
the steered execution actually reached, and dump the
first missed edge's predecessor block (disassembly +
derive sites in it) so the unmodelled condition can be
named from evidence.

Usage: gi_diag.py --addrs a,b,c [--out gi-diag-state.json]
Run with the decomp-tools venv python; TMPDIR must be
the workspace.
"""
import argparse
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import fw_readjudicate as fwr  # noqa: E402
import gi_formed  # noqa: E402
import gi_run  # noqa: E402  (ft config)
import gen_band  # noqa: E402

ft = gi_formed.ft
ft.GI_EXT = True
CW = DECOMP / "cwork"


def block_range(fn_blocks, b):
    blk = fn_blocks[b]
    return blk[0].address, blk[-1].address + blk[-1].size


def reached(fn_blocks, hits, b):
    lo, hi = block_range(fn_blocks, b)
    return any(lo <= h < hi for h in hits)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--addrs", required=True)
    ap.add_argument("--out", default="gi-diag-state.json")
    args = ap.parse_args()
    pop = {r["address"]: r for r in
           json.loads((CW / "population-gi.json")
                      .read_text())["functions"]}
    img = ft.IMAGE.read_bytes()
    out = {}
    for addr_s in args.addrs.split(","):
        addr_s = f"0x{int(addr_s, 16):08x}"
        rec = pop[addr_s]
        addr, size = int(addr_s, 16), rec["size"]
        trace = []
        res = gi_formed.adjudicate_sized(
            addr_s, rec["prior"], img, fwr.MD, size,
            trace=trace)
        fn = gen_band.Func(addr, size, fwr.MD)
        fn_blocks = {b: blk for b, blk in fn.blocks.items()
                     if b < addr + size}
        sites = []
        ft.derive(addr, size, img, sites=sites)
        findings = []
        for tr in trace:
            tgt = int(tr["target"], 16)
            if reached(fn_blocks, [int(h, 16)
                                   for h in tr["hits"]], tgt):
                continue
            hits = [int(h, 16) for h in tr["hits"]]
            chain = [addr] + [int(d, 16)
                              for _, d in tr["path"]]
            missed = None
            for i, b in enumerate(chain):
                if not reached(fn_blocks, hits, b):
                    missed = i
                    break
            if missed is None or missed == 0:
                findings.append({"target": tr["target"],
                                 "note": "entry block itself "
                                         "not reached?"})
                continue
            pred = chain[missed - 1]
            lo, hi = block_range(fn_blocks, pred)
            dis = [f"0x{i.address:08x} {i.mnemonic} "
                   f"{i.op_str}"
                   for i in fwr.MD.disasm(
                       img[pred - ft.FLASH: hi - ft.FLASH],
                       pred)]
            pred_sites = [
                {"at": f"0x{s['at']:08x}", "kind": s["kind"],
                 "lhs": str(s["lhs"]), "rhs": str(s["rhs"])}
                for s in sites if lo <= s["at"] < hi]
            findings.append({
                "target": tr["target"],
                "assignments": tr["assignments"],
                "missed_block": f"0x{chain[missed]:08x}",
                "predecessor": f"0x{pred:08x}",
                "predecessor_disasm": dis,
                "predecessor_sites": pred_sites})
        out[addr_s] = {"verdict": res["fail_detail"] or
                       ("full" if res["blocks_covered"] ==
                        res["blocks_total"] else "partial"),
                       "findings": findings}
        print(addr_s, "findings:", len(findings), flush=True)
    (CW / args.out).write_text(json.dumps(out, indent=1))
    print("wrote", args.out)


if __name__ == "__main__":
    main()
