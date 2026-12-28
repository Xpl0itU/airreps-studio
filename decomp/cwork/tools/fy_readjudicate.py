#!/usr/bin/env python3
"""fy_readjudicate — Task FY: re-adjudicate the 84 FX
formed-input divergence records under the convicted FY
machinery:
  * ft_formed FRAME_RELATIVIZE on (Task DY compare rule —
    the shape of 71 records);
  * ft_formed ENTRY_APSR = 0 (declared entry-flag
    environment — the shape of 1 record);
  * the 7 entry-LR records get a candidate regenerated
    with the Task FI ENTRY_REGS declaration (the render
    seeds lr_ from the runner's entry page) and are
    adjudicated against that source;
  * the Task FW build fixes stay on throughout.
Checkpointed per record to adjudication-fy-raw.json; each
record also gets the FW exit_diag + span_shape under the
FY machinery. Usage: fy_readjudicate.py [--addrs a,b,c]
Run with the decomp-tools venv python."""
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
import gen_band as gb  # noqa: E402  (sys.path instance: the
# one ae2_probe and ft_formed consult for ENTRY_REGS)


def _load(name, fn):
    spec = importlib.util.spec_from_file_location(name, HERE / fn)
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m


ae2 = _load("ae2_probe", "ae2_probe.py")
ft = _load("ft_formed", "ft_formed.py")
fwr = _load("fw_readjudicate", "fw_readjudicate.py")
fyd2 = _load("fy_diag2", "fy_diag2.py")

ft.BUILD_EXTRA_FLAGS = ["-fno-isolate-erroneous-paths-dereference",
                        "-fno-delete-null-pointer-checks"]
ft.PREFIX_MOD4_2 = True
ft.VMA_LINK = True
ft.FRAME_RELATIVIZE = True
ft.ENTRY_APSR = 0

FLASH = cprobe.FLASH_OF_RAW0

ENTRY_LR = ["0x0824274c", "0x0833ef0c", "0x0833f2ac",
            "0x08346f84", "0x08347138", "0x083472a4",
            "0x08362428"]


def exit_diag_fy(addr, size, img, prior):
    """fw_readjudicate.exit_diag under the FY machinery
    (same construction, but ft here carries the FY hooks;
    run_case is not used — _run_vma is called with the FY
    entry APSR declared, and r0 values are recorded)."""
    orig = img[addr - FLASH: addr - FLASH + size]
    src = DECOMP / prior["probe_source"]
    cname, opt = prior["probe_semantic_build"].split("@")
    cfg = dict(cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(HERE / "ghidra_types.h")] + \
        list(ft.BUILD_EXTRA_FLAGS)
    symbol = f"fn_{addr:08x}"
    cand = ft.compile_candidate(cfg, src, opt, symbol, addr,
                                 size, f"fyd_{symbol}_{cname}")
    struct = ft.derive(addr, size, img)
    regs0 = ft.base_regs(struct)
    image, pokes = ft.build_case(struct, "all-zero",
                                 dict(ft.PROFILES)["all-zero"],
                                 img)
    o, oerr, _ = ae2._run_vma(orig, addr, regs0, image, 1000,
                              cap=40000, pokes=pokes or None,
                              entry_apsr=0)
    c, cerr, _ = ae2._run_vma(cand, addr, regs0, image, 1000,
                              cap=40000, pokes=pokes or None,
                              entry_apsr=0)
    d = {"entry_r4_11": [f"0x{v:08x}" for v in regs0[4:12]]}
    if o is None:
        d["orig"] = f"skip: {oerr}"
        return d
    if c is None:
        d["orig"] = "complete"
        d["cand"] = f"nonreturn: {cerr}"
        return d
    diffs = [i for i in ft.CMP_REGS if o[0][i] != c[0][i]]
    o_mem = {k: v for k, v in o[2].items() if k != "stack"}
    c_mem = {k: v for k, v in c[2].items() if k != "stack"}
    d["orig"] = "complete"
    d["cand"] = "complete"
    d["orig_sp"] = f"0x{o[1]:08x}"
    d["cand_sp"] = f"0x{c[1]:08x}"
    d["diffs"] = [f"r{i}" for i in diffs]
    d["sp_diff"] = o[1] != c[1]
    d["mem_diff"] = o_mem != c_mem
    d["orig_r0"] = f"0x{o[0][0]:08x}"
    d["cand_r0"] = f"0x{c[0][0]:08x}"
    fd = ae2.frame_delta_explains(o, c, ft.CMP_REGS)
    d["frame_delta"] = None if fd is None else f"0x{fd:x}"
    d["orig_exit_r4_11"] = [f"0x{v:08x}" for v in o[0][4:12]]
    d["cand_exit_r4_11"] = [f"0x{v:08x}" for v in c[0][4:12]]
    d["abiexit"] = bool(diffs) and all(
        4 <= i <= 11 and c[0][i] == regs0[i] and
        o[0][i] != regs0[i] for i in diffs) and \
        not d["sp_diff"] and not d["mem_diff"]
    return d


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--addrs", default=None)
    ap.add_argument("--out", default="adjudication-fy-raw.json")
    args = ap.parse_args()
    fx = json.loads((HERE.parent / "adjudication-fx.json")
                    .read_text())
    fv = json.loads((HERE.parent / "adjudication-fv.json")
                    .read_text())
    addrs = [a for a, e in sorted(fx.items())
             if "divergence" in (e.get("verdict") or "")]
    only = set(args.addrs.split(",")) if args.addrs else None
    outp = HERE.parent / args.out
    raw = {}
    if outp.exists():
        raw = json.loads(outp.read_text())
    img = cprobe.IMAGE.read_bytes()
    led = json.loads((DECOMP / "ledger.json").read_text())
    # entry-LR declarations + regenerated candidates
    fy_dir = HERE.parent / "fy" / "cand"
    fy_dir.mkdir(parents=True, exist_ok=True)
    er_src = {}
    for addr_s in ENTRY_LR:
        addr = int(addr_s, 16)
        size = led[addr_s]["size"]
        sc = fv[addr_s].get("size_correction")
        if sc:
            size = sc.get("adjudicated_span") or size
        p = fy_dir / f"fn_{addr:08x}__{addr:08x}.c"
        fyd2.render_entryregs(addr, size, img, p)
        er_src[addr_s] = str(p.relative_to(DECOMP))
    # render_entryregs leaves the addresses in the set;
    # keep exactly the declared set for the whole run (the
    # runner consults it per record address).
    gb.ENTRY_REGS.clear()
    gb.ENTRY_REGS.update(int(a, 16) for a in ENTRY_LR)
    for addr_s in addrs:
        if only is not None and addr_s not in only:
            continue
        if addr_s in raw:
            continue
        addr = int(addr_s, 16)
        prior = dict(fv[addr_s])
        if not prior.get("probe_semantic_build"):
            prior["probe_semantic_build"] = "gcc13@-Os"
        if addr_s in er_src:
            prior["probe_source"] = er_src[addr_s]
            prior["fy_entryregs_source"] = er_src[addr_s]
        try:
            rec = ft.adjudicate(addr_s, prior, img, ft.MD)
            size = led[addr_s]["size"]
            sc = prior.get("size_correction")
            if sc:
                size = sc.get("adjudicated_span") or size
            rec["fy_diag"] = exit_diag_fy(addr, size, img, prior)
            rec["fy_span"] = fwr.span_shape(addr, size)
            rec["fy_prior_source"] = prior["probe_source"]
        except Exception as e:
            rec = {"address": addr_s,
                   "error": f"{type(e).__name__}: {e}"}
        raw[addr_s] = rec
        st = ("ERR " + rec["error"][:70] if "error" in rec else
              f"comparable={rec['comparable']} "
              f"cov={rec['blocks_covered']}/{rec['blocks_total']} "
              f"fail={rec['fail_detail']}")
        print(f"{addr_s}: {st}", flush=True)
        outp.write_text(json.dumps(raw, indent=1))
    print(f"done: {len(raw)} records")


if __name__ == "__main__":
    main()
