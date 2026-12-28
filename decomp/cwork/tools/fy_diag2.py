#!/usr/bin/env python3
"""fy_diag2 — Task FY: diagnose the fy_classify residuals.
For each record: reproduce the FX adjudication with a
run_case wrapper that logs every (idx, status) call, find
the first failing case's true index (the case index seeds
the RAM windows, so sweep cases only reproduce at their
own index), then re-run that exact case under strict /
frame / apsr / apsr+frame and against an ENTRY_REGS-
regenerated candidate (Task FI entry-LR model). Survivors
get a full diff dump. Checkpointed to fy-diag2.json.
Usage: fy_diag2.py [--addrs a,b,c]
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
gb = ft.gen_band

ft.BUILD_EXTRA_FLAGS = ["-fno-isolate-erroneous-paths-dereference",
                        "-fno-delete-null-pointer-checks"]
ft.PREFIX_MOD4_2 = True
ft.VMA_LINK = True

FLASH = cprobe.FLASH_OF_RAW0
CMP = ft.CMP_REGS
MD = ft.MD

TARGETS = ["0x081cd740", "0x0821ed08", "0x08237b24",
           "0x0824274c", "0x082af7fc", "0x082c08c0",
           "0x0833ef0c", "0x0833f2ac", "0x08346f84",
           "0x08347138", "0x083472a4", "0x08362428"]


def case_names_in_order(struct, img):
    """The initial case list names, exactly as
    ft_formed.adjudicate constructs them."""
    names = [n for n, _ in ft.PROFILES]
    fields = ft._fields(struct)
    if any(v["pointer"] for v in fields.values()):
        names.append("null-first-ptr")
    names.append("string")
    ptr_args = {a for (a, _) in fields} | \
        {int(k) for k in struct["args"]}
    sweep_vals = ft.scalar_arg_values(struct, img)
    for k in range(4):
        if k in ptr_args:
            continue
        for v in sweep_vals[:24]:
            names.append(f"arg{k}={v:#x}")
    return names


def mem_diff_dump(o, c):
    out = []
    o_mem = {k: v for k, v in o[2].items() if k != "stack"}
    c_mem = {k: v for k, v in c[2].items() if k != "stack"}
    for k in sorted(set(o_mem) | set(c_mem)):
        ob, cb = o_mem.get(k), c_mem.get(k)
        if ob == cb:
            continue
        if ob is None or cb is None:
            out.append(f"{k}: present one side only")
            continue
        diffs = [i for i in range(min(len(ob), len(cb)))
                 if ob[i] != cb[i]]
        ranges = []
        for i in diffs:
            if ranges and i - ranges[-1][1] <= 1:
                ranges[-1][1] = i
            else:
                ranges.append([i, i])
        words = []
        for s, e in ranges[:6]:
            w = s & ~3
            words.append(
                f"@{s:#x}..{e:#x} orig_word@ {w:#x}="
                f"{int.from_bytes(ob[w:w+4], 'little'):#010x} "
                f"cand={int.from_bytes(cb[w:w+4], 'little'):#010x}")
        out.append(f"{k}: {len(diffs)} bytes differ; " +
                   "; ".join(words))
    return out


def run_pair(orig, cand, addr, regs, image, pokes, idx,
             entry_apsr=None):
    kw = {"cap": 40000, "pokes": pokes or None}
    if entry_apsr is not None:
        kw["entry_apsr"] = entry_apsr
    o, oerr, _ = ae2._run_vma(orig, addr, regs, image, idx, **kw)
    if o is None:
        return None, None, f"skip: {oerr}"
    c, cerr, _ = ae2._run_vma(cand, addr, regs, image, idx, **kw)
    if c is None:
        kw2 = dict(kw)
        kw2["cap"] = 300000
        c, cerr, _ = ae2._run_vma(cand, addr, regs, image, idx, **kw2)
    if c is None:
        return o, None, f"nonreturn: {cerr}"
    return o, c, ""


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


def render_entryregs(addr, size, img, out_path):
    """Regenerate the sim candidate with gen_band.ENTRY_REGS
    declared for addr (Task FI render path)."""
    gb.ENTRY_REGS.add(addr)
    fn = None
    for growth in (0, 64, 256, 512, 1024, 2048, 4096):
        try:
            fn = gb.Func(addr, size + growth, MD)
            break
        except Exception:
            continue
    sim = gb.Sim(fn)
    name = f"fn_{addr:08x}"
    body, helpers = sim.render(name)
    extdecls = "".join(
        f"uint32_t ext_{t:08x}(uint32_t, uint32_t, uint32_t, "
        f"uint32_t);\n" for t in sorted(fn.ext_calls))
    dis = "\n".join(
        f" *   0x{i.address:08x}  {i.mnemonic} {i.op_str}"
        for _, i in sorted(fn.insns.items())
        if i.address < addr + size)
    src = f"""/*
 * {name} — S865 CM4 image, flash 0x{addr:08X}, {size} bytes.
 * GENERATED candidate (tools/gen_band.py, sim backend:
 * register-file simulation) from the original:
{dis}
 * Task FY regeneration with the Task FI ENTRY_REGS
 * declaration for this record: the render seeds lr_ (and
 * r4-r12) from the runner's entry-register page, whose
 * tenth word is the entry LR (VMA_SENTINEL|1).
 * Proof decides: this file converts nothing until the
 * formed-input chain records C-semantic for it.
 */
#include <stdint.h>
#include <stddef.h>

{extdecls}{gb.HELPERS if helpers else ''}{body}"""
    out_path.write_text(src)
    return out_path


def diagnose(addr_s, fv, led, img):
    prior = dict(fv[addr_s])
    if not prior.get("probe_semantic_build"):
        prior["probe_semantic_build"] = "gcc13@-Os"
    addr = int(addr_s, 16)
    size = led[addr_s]["size"]
    sc = prior.get("size_correction")
    if sc:
        size = sc.get("adjudicated_span") or size
    orig = img[addr - FLASH: addr - FLASH + size]
    # 1. reproduce with idx logging
    calls = []
    real_run_case = ft.run_case

    def logged_run_case(o_, c_, a_, regs, image, pokes, idx,
                        cap=40000):
        st, detail = real_run_case(o_, c_, a_, regs, image,
                                   pokes, idx, cap=cap)
        calls.append({"idx": idx, "cap": cap, "status": st,
                      "detail": detail})
        return st, detail

    ft.run_case = logged_run_case
    try:
        rec = ft.adjudicate(addr_s, prior, img, MD)
    finally:
        ft.run_case = real_run_case
    out = {"fail_detail": rec.get("fail_detail"),
           "comparable": rec.get("comparable")}
    struct = ft.derive(addr, size, img)
    names = case_names_in_order(struct, img)
    # first failing base-run call: idx in [1000, 1000+len)
    fail_call = None
    for call in calls:
        if call["status"] == "fail" and \
                1000 <= call["idx"] < 1000 + len(names):
            fail_call = call
            break
    if fail_call is None:
        # nonreturn class: first nonreturn base call
        for call in calls:
            if call["status"] == "nonreturn" and \
                    1000 <= call["idx"] < 1000 + len(names):
                fail_call = call
                break
    if fail_call is None:
        out["note"] = "no base-run fail/nonreturn call reproduced"
        out["calls"] = calls[:8]
        return out
    idx = fail_call["idx"]
    case_name = names[idx - 1000]
    out["case"] = case_name
    out["case_idx"] = idx
    out["reproduced_status"] = fail_call["status"]
    # rebuild the exact case
    sys.path.insert(0, str(HERE))
    import fy_classify as fyc
    regs0 = ft.base_regs(struct)
    regs, image, pokes = fyc.build_named_case(struct, case_name,
                                              img, regs0)
    # candidate (fixed build, on-disk source)
    src = DECOMP / prior["probe_source"]
    cname, opt = prior["probe_semantic_build"].split("@")
    cfg = dict(cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(HERE / "ghidra_types.h")] + \
        list(ft.BUILD_EXTRA_FLAGS)
    symbol = f"fn_{addr:08x}"
    cand = ft.compile_candidate(cfg, src, opt, symbol, addr, size,
                                f"fy_{symbol}_{cname}")
    o, c, err = run_pair(orig, cand, addr, regs, image, pokes, idx)
    out["strict"] = pair_status(o, c)
    if out["strict"] == "fail":
        out["diffs"] = [f"r{i}" for i in CMP if o[0][i] != c[0][i]]
        out["orig_r0"] = f"0x{o[0][0]:08x}"
        out["cand_r0"] = f"0x{c[0][0]:08x}"
        out["sp_diff"] = o[1] != c[1]
        out["mem_dump"] = mem_diff_dump(o, c)
        d = ae2.frame_delta_explains(o, c, CMP)
        out["frame_delta"] = None if d is None else f"0x{d:x}"
        o2, c2, _ = run_pair(orig, cand, addr, regs, image, pokes,
                             idx, entry_apsr=0)
        out["apsr"] = pair_status(o2, c2)
        if out["apsr"] == "fail":
            d2 = ae2.frame_delta_explains(o2, c2, CMP)
            out["apsr_frame_delta"] = None if d2 is None \
                else f"0x{d2:x}"
    elif out["strict"] == "nonreturn":
        out["note"] = err
    # ENTRY_REGS-regenerated candidate, strict compare
    fy_dir = HERE.parent / "fy" / "cand"
    fy_dir.mkdir(parents=True, exist_ok=True)
    er_path = fy_dir / f"{symbol}__{addr:08x}.c"
    try:
        render_entryregs(addr, size, img, er_path)
        prior_er = dict(prior)
        prior_er["probe_source"] = str(
            er_path.relative_to(DECOMP))
        cand_er = ft.compile_candidate(cfg, er_path, opt, symbol,
                                       addr, size,
                                       f"fye_{symbol}_{cname}")
        o3, c3, err3 = run_pair(orig, cand_er, addr, regs, image,
                                pokes, idx)
        out["entryregs"] = pair_status(o3, c3)
        if out["entryregs"] == "fail":
            out["entryregs_diffs"] = \
                [f"r{i}" for i in CMP if o3[0][i] != c3[0][i]]
            out["entryregs_mem_dump"] = mem_diff_dump(o3, c3)
            d3 = ae2.frame_delta_explains(o3, c3, CMP)
            out["entryregs_frame_delta"] = None if d3 is None \
                else f"0x{d3:x}"
        elif out["entryregs"] == "nonreturn":
            out["entryregs_note"] = err3
    except Exception as e:
        out["entryregs"] = f"error: {type(e).__name__}: {e}"
    finally:
        gb.ENTRY_REGS.discard(addr)
    # shape summary
    if out.get("entryregs") == "pass":
        out["shape"] = "entry-lr"
    elif out.get("frame_delta") is not None:
        out["shape"] = "frame"
    elif out.get("apsr") == "pass":
        out["shape"] = "apsr"
    elif out.get("apsr_frame_delta") is not None:
        out["shape"] = "apsr+frame"
    elif out["strict"] == "nonreturn":
        out["shape"] = "nonreturn"
    else:
        out["shape"] = "residual"
    return out


def main():
    only = None
    if "--addrs" in sys.argv:
        only = set(sys.argv[sys.argv.index("--addrs") + 1].split(","))
    fv = json.loads((HERE.parent / "adjudication-fv.json").read_text())
    led = json.loads((DECOMP / "ledger.json").read_text())
    img = cprobe.IMAGE.read_bytes()
    outp = HERE.parent / "fy-diag2.json"
    out = {}
    if outp.exists():
        out = json.loads(outp.read_text())
    for addr_s in TARGETS:
        if only is not None and addr_s not in only:
            continue
        if addr_s in out:
            continue
        try:
            out[addr_s] = diagnose(addr_s, fv, led, img)
        except Exception as e:
            out[addr_s] = {"error": f"{type(e).__name__}: {e}"}
        r = out[addr_s]
        print(f"{addr_s}: {r.get('shape', 'ERR ' + r.get('error', '')[:70])}"
              f" case={r.get('case')} strict={r.get('strict')}"
              f" entryregs={r.get('entryregs')}", flush=True)
        outp.write_text(json.dumps(out, indent=1))
    print(f"done: {len(out)} records")


if __name__ == "__main__":
    main()
