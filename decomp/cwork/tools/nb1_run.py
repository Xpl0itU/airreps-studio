#!/usr/bin/env python3
"""nb1_run — Task NB-A (Programme NB Stage 1) driver.

For the two no-comparable records whose input structure the
formed seeder cannot derive (0x081e672c, RESULTS-GJ;
0x081e7e66, RESULTS-GT), adjudicate the standing sim C
candidate against stock on:

  (formed) the standard formed corpus, re-derived through
      gi_formed.adjudicate_sized (the GJ/GT route itself —
      the baseline this task must beat is its 0 comparable);
  (trace)  entry states harvested from a real stock boot
      (emulator/nb_harvest.ts, the LZ corpus-(c) route),
      replayed as hand cases through ft_formed.run_case —
      candidate-vs-stock per case in the ae2run daemon
      (run_case's native pair shape). No Rust port exists
      for these records, so fn_diff_test.py (which requires
      one) cannot run them; this is the FA-style hand-case
      route: explicit cases, daemon adjudication, no Python
      adjudication anywhere.

Trace-case construction (per snapshot):
  - regs: the harvested r0..r12, verbatim;
  - pokes: every harvested window chunk inside the pair
    model's seedable RAM ranges (fn_diff_test.C_RANGES),
    exactly as LZ corpus (c) replays them;
  - plus the harvested stack window re-based onto the pair
    model's entry SP (STACK_ENTRY_SP + (addr - harvested
    sp)): the model relativises the frame to its own SP, so
    without the re-base a caller-frame reader (0x081e7e66
    reads [sp+0x14..0x50] before anything else) would see
    the daemon's case-id filler instead of the real caller
    frame the harvest captured. The re-based bytes are the
    harvested bytes, byte for byte; only their address
    changes, by the model's own frame-relativisation delta.

Coverage: for each passing trace case, the chain's own
coverage runner (verify_band._run_cov, the same call
gi_formed makes) accumulates executed PCs of the original;
blocks are the gen_band blocks of the adjudicated span,
counted exactly as adjudicate_sized counts them.

Usage:
  nb1_run.py --harvest harvest.json [--formed] [--out r.json]
Run with the decomp-tools venv python.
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
sys.path.insert(0, str(DECOMP / "tools" / "fw-opt"))

import fn_diff_test as fdt  # noqa: E402  (sets the standing ft config)

ft = fdt.ft
gi = fdt.gi_formed
vb = ft.vb

RECORDS = {
    0x081E672C: {"size": 290, "src": "cwork/fp-band1/sim/fn_081e672c__081e672c.c",
                 "build": "gcc13@-Os", "formed_from": "GJ"},
    0x081E7E66: {"size": 662, "src": "cwork/fp-band1/sim/fn_081e7e66__081e7e66.c",
                 "build": "gcc13@-Os", "formed_from": "GT"},
}
CASE0 = 800000


def compile_c(addr, rec):
    import cprobe
    img = ft.IMAGE.read_bytes()
    orig = img[addr - ft.FLASH: addr - ft.FLASH + rec["size"]]
    cname, opt = rec["build"].split("@")
    cfg = dict(cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(HERE / "ghidra_types.h")] + \
        list(ft.BUILD_EXTRA_FLAGS)
    cand = fdt.ORIG_COMPILE(cfg, DECOMP / rec["src"], opt,
                            f"fn_{addr:08x}", addr, rec["size"],
                            f"nb1_c_{addr:08x}")
    return orig, cand


def blocks_for(addr, size, img):
    import gen_band
    fn = None
    for growth in (0, 64, 256, 512, 1024, 2048, 4096):
        try:
            fn = gen_band.Func(addr, size + growth, fdt.MD)
            break
        except Exception:
            continue
    if fn is None:
        raise RuntimeError("gen_band.Func failed at all span growths")
    return {b: blk for b, blk in fn.blocks.items() if b < addr + size}


# Poke ranges for NB trace cases. fn_diff_test.C_RANGES is
# LZ's conservative seedable set; the ae2run runner also
# backs demand/poke-fallback pages outside its RAM windows
# (runner.rs region map + MEM_INVALID demand fill), and the
# genuine boot's stack/buffers sit in the 0x402xxxxx CPU
# alias of the 0x0402xxxxx SYSRAM/RAM2 window — so NB keeps
# every RAM-form window chunk (flash-form windows are
# dropped: the runner's image window serves flash reads
# with the real image bytes).
POKE_RANGES = [(0x04000000, 0x04800000), (0x14000000, 0x15000000),
               (0x20000000, 0x20100000), (0x30000000, 0x30100000),
               (0x40000000, 0x40800000)]


def trace_cases_nb(addr, harvest):
    """Harvested cases (LZ corpus-(c) shape), plus the SP
    re-base of the stack window. Returns (cases, status)."""
    if not harvest:
        return [], "no harvest file supplied"
    book = harvest.get("snapshots") or {}
    snaps = book.get(f"0x{addr:08x}", book.get(f"0x{addr:x}"))
    if snaps is None:
        return [], "record absent from the harvest"
    if not snaps:
        return [], "the trace never enters this record"
    SP = ft.STACK_ENTRY_SP
    cases = []
    for i, s in enumerate(snaps):
        pokes = {}
        dropped = 0
        sp = int(s["sp"], 16)
        for w in s.get("windows", []):
            base = int(w["base"], 16)
            data = bytes(b if b is not None else 0
                         for b in w["bytes"])
            for off in range(0, len(data), 256):
                a = base + off
                if any(lo <= a < hi for lo, hi in POKE_RANGES):
                    pokes[a] = data[off:off + 256]
                else:
                    dropped += 1
            # SP re-base: the stack window additionally at
            # the model's entry SP (frame relativisation).
            if sp - 1024 <= base < sp + 256:
                for off in range(0, len(data), 256):
                    a = SP + (base + off - sp)
                    if SP - 2048 <= a < SP + 2048:
                        pokes[a] = data[off:off + 256]
        cases.append({"name": f"c-trace-{i}-cycle{s['cycle']}",
                      "pokes": pokes,
                      "regs": [int(r, 16) for r in s["regs"]],
                      "dropped_chunks": dropped,
                      "count": s.get("count", 1),
                      "cycle": s["cycle"],
                      "harvest_sp": s["sp"],
                      "harvest_lr": s["lr"]})
    return cases, None


def run_record(addr, rec, harvest, do_formed):
    out = {"address": f"0x{addr:08x}", "size": rec["size"],
           "source": rec["src"], "build": rec["build"]}
    img = ft.IMAGE.read_bytes()
    if do_formed:
        res = fdt.adjudicate(addr, rec["size"], rec["src"], rec["build"])
        out["formed"] = {
            "comparable": res["comparable"],
            "fail_detail": res["fail_detail"],
            "blocks_total": res["blocks_total"],
            "blocks_covered": res["blocks_covered"],
            "blocks_uncovered": res["blocks_uncovered"],
            "steering_tries": res["steering_tries"],
            "joint_tries": res["joint_tries"],
            "cases": [{"case": c["case"], "status": c["status"],
                       "detail": c["detail"][:200]}
                      for c in res["cases"]],
        }
    orig, cand = compile_c(addr, rec)
    if cand is None:
        out["trace"] = {"status": "error: candidate compile returned None"}
        return out

    out["cand_len"] = len(cand)
    cases, why = trace_cases_nb(addr, harvest)
    if why:
        out["trace"] = {"status": f"untestable: {why}"}
        return out
    fn_blocks = blocks_for(addr, rec["size"], img)
    hit = set()
    rows = []
    cid = CASE0 + (addr & 0xFFF) * 1000
    empty = bytes(0x10000)
    for case in cases:
        cid += 1
        st, detail = fdt.run_pair(orig, cand, addr, case["regs"],
                                  empty, case["pokes"], cid)
        if st in ("skip", "nonreturn"):
            # the formed chain's own remedy for slow formed
            # walks (gi_formed.run_all): retry at the raised
            # cap before calling the case incomparable.
            st2, detail2 = ft.run_case(orig, cand, addr,
                                       case["regs"], empty,
                                       case["pokes"], cid,
                                       cap=300000)
            detail = (f"cap40000: {detail} | cap300000: "
                      f"{detail2}")
            st = st2
        row = {"case": case["name"], "status": st,
               "detail": detail[:300], "entries": case.get("count", 1),
               "cycle": case.get("cycle"),
               "dropped_chunks": case.get("dropped_chunks"),
               "n_pokes": len(case["pokes"])}
        if st == "pass":
            vb._run_cov(orig, addr, case["regs"], empty, cid, False,
                        hit, pokes=case["pokes"],
                        lo=ft.UNIT_LO_RECORDS.get(addr))
        rows.append(row)
    # Modelled-callee variants on snapshot 0: the chain's
    # call-model mechanism (Task DZ/GW M1) pins a callee's
    # return value as an environment input, identically on
    # both sides. Used only to reach blocks the harvested
    # states cannot take (an allocation that never fails
    # on the boot trajectory; a string compare that never
    # returns "equal" there).
    MODELS = {
        0x081E672C: [
            ("alloc-fail", {0x081E6234: [("r", 0)]}),
            ("strcmp-eq", {0x081CB170: [("r", 0)]}),
        ],
    }
    for mname, model in MODELS.get(addr, []):
        for ci, case in enumerate(cases):
            cid += 500000
            st, detail = ft.run_case(orig, cand, addr, case["regs"],
                                     empty, case["pokes"], cid,
                                     cap=300000, call_model=model)
            rows.append({"case": f"c-trace-{ci}-{mname}",
                         "status": st, "detail": detail[:300],
                         "entries": case.get("count", 1),
                         "cycle": case.get("cycle"),
                         "model": mname,
                         "dropped_chunks": case.get("dropped_chunks"),
                         "n_pokes": len(case["pokes"])})
            if st == "pass":
                vb._run_cov(orig, addr, case["regs"], empty, cid,
                            False, hit, pokes=case["pokes"],
                            lo=ft.UNIT_LO_RECORDS.get(addr),
                            call_model=model)
    covered = []
    for baddr, blk in sorted(fn_blocks.items()):
        bend = blk[-1].address + blk[-1].size
        if any(baddr <= h < bend for h in hit):
            covered.append(f"0x{baddr:08x}")
    uncovered = [f"0x{b:08x}" for b in sorted(fn_blocks)
                 if f"0x{b:08x}" not in covered]
    out["trace"] = {
        "cases": rows,
        "comparable": sum(1 for r in rows if r["status"] == "pass"),
        "failures": sum(1 for r in rows if r["status"] == "fail"),
        "nonreturn": sum(1 for r in rows if r["status"] == "nonreturn"),
        "skipped": sum(1 for r in rows if r["status"] == "skip"),
        "blocks_total": len(fn_blocks),
        "blocks_covered": len(covered),
        "blocks_uncovered": uncovered,
    }
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--harvest", required=True)
    ap.add_argument("--formed", action="store_true")
    ap.add_argument("--addrs", default="")
    ap.add_argument("--out")
    args = ap.parse_args()
    harvest = json.loads(Path(args.harvest).read_text())
    addrs = [int(a, 16) for a in args.addrs.split(",") if a] or \
        list(RECORDS)
    results = []
    for addr in addrs:
        t0 = time.time()
        r = run_record(addr, RECORDS[addr], harvest, args.formed)
        r["secs"] = round(time.time() - t0, 1)
        results.append(r)
        f = r.get("formed", {})
        t = r.get("trace", {})
        print(f"{r['address']} formed: comparable={f.get('comparable')} "
              f"blocks={f.get('blocks_covered')}/{f.get('blocks_total')} | "
              f"trace: comparable={t.get('comparable')} "
              f"fail={t.get('failures')} nonret={t.get('nonreturn')} "
              f"skip={t.get('skipped')} "
              f"blocks={t.get('blocks_covered')}/{t.get('blocks_total')} "
              f"({r['secs']}s)", flush=True)
    if args.out:
        Path(args.out).write_text(json.dumps(
            {"tool": "nb1_run", "results": results}, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main())
