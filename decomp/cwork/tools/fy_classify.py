#!/usr/bin/env python3
"""fy_classify — Task FY: classify the 84 FX formed-input
divergence records by re-running each record's FIRST
FAILING formed case (named in the FX fail_detail) under
four configurations:
  strict      — as FX ran it (FW build fixes on, raw compare)
  frame       — strict pair + ae2.frame_delta_explains (DY)
  apsr        — entry APSR declared 0 on both sides, raw
  apsr+frame  — entry APSR 0 pair + frame_delta_explains
Checkpointed per record to fy-classify.json.
Usage: fy_classify.py [--addrs a,b,c]
Run with the decomp-tools venv python."""
import importlib.util
import json
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import cprobe  # noqa: E402


def _load(name, fn):
    spec = importlib.util.spec_from_file_location(name, HERE / fn)
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m


ae2 = _load("ae2_probe", "ae2_probe.py")
ft = _load("ft_formed", "ft_formed.py")

ft.BUILD_EXTRA_FLAGS = ["-fno-isolate-erroneous-paths-dereference",
                        "-fno-delete-null-pointer-checks"]
ft.PREFIX_MOD4_2 = True
ft.VMA_LINK = True

FLASH = cprobe.FLASH_OF_RAW0
CMP = ft.CMP_REGS


def first_fail_case(fail_detail):
    if not fail_detail:
        return None
    m = re.match(r"case ([^:@]+)(@300k)?:", fail_detail)
    if m:
        return m.group(1)
    m = re.search(r"first: case ([^:]+):", fail_detail)
    if m:
        return m.group(1)
    return None


def build_named_case(struct, name, img, regs0):
    """Rebuild (regs, image, pokes) for a case name from
    ft_formed.adjudicate's case construction (profiles and
    scalar-arg sweeps only; no FY-population record failed
    on a steering case)."""
    profs = dict(ft.PROFILES)
    if name in profs:
        image, pokes = ft.build_case(struct, name, profs[name], img)
        return list(regs0), image, pokes
    if name == "null-first-ptr":
        fields = ft._fields(struct)
        pf = [(a, o) for (a, o), v in fields.items() if v["pointer"]]
        image, pokes = ft.build_case(struct, "count2", profs["count2"],
                                     img, null_fields={pf[0]})
        return list(regs0), image, pokes
    if name == "string":
        image, pokes = ft.build_case(struct, "count2", profs["count2"],
                                     img, str_variant=True)
        return list(regs0), image, pokes
    m = re.fullmatch(r"arg(\d+)=(0x[0-9a-f]+|\d+)", name)
    if m:
        regs = list(regs0)
        regs[int(m.group(1))] = int(m.group(2), 0)
        image, pokes = ft.build_case(struct, "count2", profs["count2"],
                                     img)
        return regs, image, pokes
    raise ValueError(f"cannot rebuild case {name!r}")


def pair_status(o, c):
    if o is None:
        return "skip"
    if c is None:
        return "nonreturn"
    diffs = [i for i in CMP if o[0][i] != c[0][i]]
    o_mem = {k: v for k, v in o[2].items() if k != "stack"}
    c_mem = {k: v for k, v in c[2].items() if k != "stack"}
    if diffs or o[1] != c[1] or o_mem != c_mem:
        return "fail"
    return "pass"


def run_pair(orig, cand, addr, regs, image, pokes, idx, entry_apsr=None):
    kw = {"cap": 40000, "pokes": pokes or None}
    if entry_apsr is not None:
        kw["entry_apsr"] = entry_apsr
    o, oerr, _ = ae2._run_vma(orig, addr, regs, image, idx, **kw)
    if o is None:
        return None, None, oerr
    c, cerr, _ = ae2._run_vma(cand, addr, regs, image, idx, **kw)
    if c is None:
        c, cerr, _ = ae2._run_vma(cand, addr, regs, image, idx,
                                  cap=300000,
                                  pokes=pokes or None,
                                  **({"entry_apsr": entry_apsr}
                                     if entry_apsr is not None
                                     else {}))
    return o, c, cerr


def classify(addr_s, fx_entry, fv, led, img):
    prior = dict(fv[addr_s])
    if not prior.get("probe_semantic_build"):
        prior["probe_semantic_build"] = "gcc13@-Os"
    addr = int(addr_s, 16)
    size = led[addr_s]["size"]
    sc = prior.get("size_correction")
    if sc:
        size = sc.get("adjudicated_span") or size
    orig = img[addr - FLASH: addr - FLASH + size]
    src = DECOMP / prior["probe_source"]
    cname, opt = prior["probe_semantic_build"].split("@")
    cfg = dict(cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(HERE / "ghidra_types.h")] + \
        list(ft.BUILD_EXTRA_FLAGS)
    symbol = f"fn_{addr:08x}"
    cand = ft.compile_candidate(cfg, src, opt, symbol, addr, size,
                                f"fy_{symbol}_{cname}")
    struct = ft.derive(addr, size, img)
    regs0 = ft.base_regs(struct)
    case_name = first_fail_case(
        fx_entry["verify"]["formed"]["fail_detail"])
    regs, image, pokes = build_named_case(struct, case_name, img,
                                          regs0)
    out = {"case": case_name, "size": size}
    o, c, err = run_pair(orig, cand, addr, regs, image, pokes, 1000)
    st = pair_status(o, c)
    out["strict"] = st
    if st == "fail":
        out["orig_r0"] = f"0x{o[0][0]:08x}"
        out["cand_r0"] = f"0x{c[0][0]:08x}"
        out["diffs"] = [f"r{i}" for i in CMP if o[0][i] != c[0][i]]
        d = ae2.frame_delta_explains(o, c, CMP)
        out["frame_delta"] = None if d is None else f"0x{d:x}"
        o2, c2, _ = run_pair(orig, cand, addr, regs, image, pokes,
                             1000, entry_apsr=0)
        st2 = pair_status(o2, c2)
        out["apsr"] = st2
        if st2 == "fail":
            out["apsr_orig_r0"] = f"0x{o2[0][0]:08x}"
            out["apsr_cand_r0"] = f"0x{c2[0][0]:08x}"
            d2 = ae2.frame_delta_explains(o2, c2, CMP)
            out["apsr_frame_delta"] = None if d2 is None \
                else f"0x{d2:x}"
        else:
            out["apsr_frame_delta"] = None
    elif st == "nonreturn":
        o2, c2, _ = run_pair(orig, cand, addr, regs, image, pokes,
                             1000, entry_apsr=0)
        out["apsr"] = pair_status(o2, c2)
    if out.get("frame_delta") is not None:
        out["shape"] = "frame"
    elif out.get("apsr") == "pass":
        out["shape"] = "apsr"
    elif out.get("apsr_frame_delta") is not None:
        out["shape"] = "apsr+frame"
    elif st == "nonreturn":
        out["shape"] = "nonreturn"
    elif st == "skip":
        out["shape"] = "skip"
    else:
        out["shape"] = "residual"
    return out


def main():
    only = None
    if "--addrs" in sys.argv:
        only = set(sys.argv[sys.argv.index("--addrs") + 1].split(","))
    fx = json.loads((HERE.parent / "adjudication-fx.json").read_text())
    fv = json.loads((HERE.parent / "adjudication-fv.json").read_text())
    led = json.loads((DECOMP / "ledger.json").read_text())
    img = cprobe.IMAGE.read_bytes()
    outp = HERE.parent / "fy-classify.json"
    out = {}
    if outp.exists():
        out = json.loads(outp.read_text())
    addrs = [a for a, e in sorted(fx.items())
             if "divergence" in (e.get("verdict") or "")]
    for addr_s in addrs:
        if only is not None and addr_s not in only:
            continue
        if addr_s in out:
            continue
        try:
            out[addr_s] = classify(addr_s, fx[addr_s], fv, led, img)
        except Exception as e:
            out[addr_s] = {"error": f"{type(e).__name__}: {e}"}
        r = out[addr_s]
        print(f"{addr_s}: {r.get('shape', 'ERR ' + r.get('error', '')[:60])}"
              f" case={r.get('case')} strict={r.get('strict')}"
              f" delta={r.get('frame_delta')} apsr={r.get('apsr')}",
              flush=True)
        outp.write_text(json.dumps(out, indent=1))
    print(f"done: {len(out)} records")


if __name__ == "__main__":
    main()
