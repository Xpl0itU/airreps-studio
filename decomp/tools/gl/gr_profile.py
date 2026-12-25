#!/usr/bin/env python3
"""GR step 0 — full-pipeline re-profile (first since GL).

Std chain per record (parity.build_sample records):
  gen     gen_band Func build + Sim/Nat renders
  probe   ae2_probe.probe_fn(fn, 32): compiler ladder
          (cprobe.run aggregate) + pipeline.semantic_check
          + ae2._run_vma aggregates inside it
  rebuild verify_band's winner rebuild (compile + extract)
  sem     semantic_check_vma(128): Python, then ae2run rs
  cover   block_coverage: Python, then ae2run rs

Formed chain per record (adjudication-gi records):
  gi_formed.adjudicate_sized with ft.run_case counted,
  once on Python run_case, once with ae2run_formed.
  run_case_rs substituted; derive/build_case/compile
  aggregates counted separately.

Single pass per phase per record; medians across records
(the GN/GQ method). Verdicts cross-checked py vs rs.
Run with the decomp-tools venv python.
"""
import json
import statistics
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CWORK = DECOMP / "cwork"
sys.path.insert(0, str(CWORK / "tools"))
sys.path.insert(0, str(DECOMP / "tools"))
sys.path.insert(0, str(HERE))

import cprobe  # noqa: E402
import gen_band  # noqa: E402
import ae2_probe as ae2  # noqa: E402
import verify_band as vb  # noqa: E402
import parity as P  # noqa: E402
from ae2run_client import semantic_check_vma_rs  # noqa: E402
from ae2run_cover import block_coverage_rs  # noqa: E402
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS  # noqa: E402

# ---------- generic counters ----------
class Agg:
    def __init__(self):
        self.n = 0
        self.t = 0.0

    def wrap(self, fn):
        def w(*a, **kw):
            t0 = time.perf_counter()
            try:
                return fn(*a, **kw)
            finally:
                self.n += 1
                self.t += time.perf_counter() - t0
        return w

    def snap(self):
        return (self.n, self.t)

    def delta(self, s):
        return {"calls": self.n - s[0], "time": round(self.t - s[1], 3)}


tool_agg = Agg()
cprobe.run = tool_agg.wrap(cprobe.run)
vma_agg = Agg()
ae2._run_vma = vma_agg.wrap(ae2._run_vma)
pipe_agg = Agg()
ae2.pipeline.semantic_check = pipe_agg.wrap(ae2.pipeline.semantic_check)

md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
md.detail = True
img = cprobe.IMAGE.read_bytes()
out = {"std": [], "formed": []}


def med(vals):
    return round(statistics.median(vals), 2) if vals else None


# ---------- std chain ----------
sample = P.build_sample(14)[:8]
for rec in sample:
    addr = int(rec["address"], 16)
    orig, cand, rv, fp = P.build_cand(rec, md)
    size = len(orig)
    r = {"address": rec["address"], "size": size}
    # gen
    tg = []
    fnobj = None
    for _ in range(3):
        t0 = time.perf_counter()
        fnobj = gen_band.Func(addr, size, md)
        for cls in (gen_band.Sim, gen_band.Nat):
            try:
                cls(fnobj).render(f"fn_{addr:08x}")
            except gen_band.Unsupported:
                pass
        tg.append(time.perf_counter() - t0)
    r["gen_s"] = round(statistics.median(tg), 3)
    leaf = not fnobj.ext_calls
    symbol = Path(rec["source"]).stem.split("__")[0]
    fn = {"address": rec["address"], "symbol": symbol,
          "source": rec["source"], "size": size, "leaf": leaf}
    # probe
    s_tool, s_vma, s_pipe = tool_agg.snap(), vma_agg.snap(), pipe_agg.snap()
    t0 = time.perf_counter()
    res, _, _ = ae2.probe_fn(fn, 32)
    r["probe_s"] = round(time.perf_counter() - t0, 2)
    r["probe_tools"] = tool_agg.delta(s_tool)
    r["probe_vma"] = vma_agg.delta(s_vma)
    r["probe_pipe"] = pipe_agg.delta(s_pipe)
    r["probe_tier"] = res.get("tier")
    # verify rebuild (verify_band's shape, winning build)
    build = rec.get("build") or res.get("semantic_build") or "gcc13@-Os"
    cname, opt = build.split("@")
    cfg = dict(cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(CWORK / "tools" / "ghidra_types.h")]
    src = DECOMP / rec["source"]
    s_tool = tool_agg.snap()
    t0 = time.perf_counter()
    obj = cprobe.compile_obj(cfg, src, opt, f"grprof_{symbol}_{cname}")
    if leaf:
        try:
            cand2 = cprobe.linked_bytes(cfg, obj, symbol, addr,
                                        f"grprof_{symbol}_{cname}_x")
        except Exception:
            cand2 = cprobe.section_bytes(cfg, obj, symbol,
                                         f"grprof_{symbol}_{cname}_x")
    else:
        cand2 = cprobe.vma_bytes(cfg, obj, symbol, addr, size,
                                 f"grprof_{symbol}_{cname}_x")
    r["rebuild_s"] = round(time.perf_counter() - t0, 2)
    r["rebuild_tools"] = tool_agg.delta(s_tool)
    # semantic py vs rs (cand from parity.build_cand, as gn_e2e)
    t0 = time.perf_counter()
    v_py, d_py = ae2.semantic_check_vma(orig, cand, addr, cases=128,
                                        returns_value=rv, observe_s0=fp)
    r["sem_py_s"] = round(time.perf_counter() - t0, 2)
    t0 = time.perf_counter()
    v_rs, d_rs = semantic_check_vma_rs(orig, cand, addr, cases=128,
                                       returns_value=rv, observe_s0=fp)
    r["sem_rs_s"] = round(time.perf_counter() - t0, 2)
    r["sem_agree"] = (v_py, d_py) == (v_rs, d_rs)
    # coverage py vs rs
    fnb = gen_band.Func(addr, size, md)
    t0 = time.perf_counter()
    cov_py = vb.block_coverage(fnb, orig)
    r["cov_py_s"] = round(time.perf_counter() - t0, 2)
    t0 = time.perf_counter()
    cov_rs = block_coverage_rs(fnb, orig)
    r["cov_rs_s"] = round(time.perf_counter() - t0, 2)
    r["cov_agree"] = (len(cov_py[0]), len(cov_py[1]), cov_py[2]) == \
        (len(cov_rs[0]), len(cov_rs[1]), cov_rs[2])
    out["std"].append(r)
    print("STD", json.dumps(r), flush=True)

# ---------- formed chain ----------
import ft_formed as ft  # noqa: E402
import gi_formed  # noqa: E402
from ae2run_formed import run_case_rs  # noqa: E402

rc_agg = Agg()
bc_agg = Agg()
dv_agg = Agg()
cc_agg = Agg()
ft.build_case = bc_agg.wrap(ft.build_case)
ft.derive = dv_agg.wrap(ft.derive)
gi_formed.ft.build_case = ft.build_case
gi_formed.ft.derive = ft.derive
ft.compile_candidate = cc_agg.wrap(ft.compile_candidate)
gi_formed.ft.compile_candidate = ft.compile_candidate
# gi_formed did `from ft_formed import compile_candidate` — rebind
gi_formed.compile_candidate = ft.compile_candidate

pay = json.loads((CWORK / "adjudication-gi.json").read_text())
led = json.loads((DECOMP / "ledger.json").read_text())
picks = []
for a, e in pay.items():
    if e.get("probe_source") and e.get("probe_semantic_build") and \
            a in led and (DECOMP / e["probe_source"]).exists():
        picks.append(a)
    if len(picks) >= 4:
        break

orig_rc = ft.run_case


def rc_rs(*a, **kw):
    return run_case_rs(*a, cap=kw.get("cap", 40000),
                       call_model=kw.get("call_model"),
                       entry_apsr=ft.ENTRY_APSR,
                       frame_relativize=ft.FRAME_RELATIVIZE)


for addr_s in picks:
    e = pay[addr_s]
    r = {"address": addr_s}
    for mode in ("py", "rs"):
        rc = rc_agg.wrap(orig_rc if mode == "py" else rc_rs)
        ft.run_case = rc
        gi_formed.run_case = rc
        gi_formed.ft.run_case = rc
        s_rc, s_bc, s_dv, s_cc, s_tool = rc_agg.snap(), bc_agg.snap(), \
            dv_agg.snap(), cc_agg.snap(), tool_agg.snap()
        t0 = time.perf_counter()
        res = gi_formed.adjudicate_sized(addr_s, e, img, md,
                                         led[addr_s]["size"])
        dt = time.perf_counter() - t0
        r[f"total_{mode}_s"] = round(dt, 2)
        r[f"run_case_{mode}"] = rc_agg.delta(s_rc)
        r[f"build_case_{mode}"] = bc_agg.delta(s_bc)
        r[f"derive_{mode}"] = dv_agg.delta(s_dv)
        r[f"compile_{mode}"] = cc_agg.delta(s_cc)
        r[f"tools_{mode}"] = tool_agg.delta(s_tool)
        r[f"verdict_{mode}"] = str(res.get("verdict", res))[:60]
    r["verdict_agree"] = r["verdict_py"] == r["verdict_rs"]
    out["formed"].append(r)
    print("FORMED", json.dumps(r), flush=True)

# ---------- summary ----------
def summ(rows, key):
    return med([r[key] for r in rows if key in r])

s = out["std"]
out["summary_std"] = {
    "gen_s": summ(s, "gen_s"), "probe_s": summ(s, "probe_s"),
    "rebuild_s": summ(s, "rebuild_s"), "sem_py_s": summ(s, "sem_py_s"),
    "sem_rs_s": summ(s, "sem_rs_s"), "cov_py_s": summ(s, "cov_py_s"),
    "cov_rs_s": summ(s, "cov_rs_s"),
    "probe_tools_s": med([r["probe_tools"]["time"] for r in s]),
    "probe_pipe_s": med([r["probe_pipe"]["time"] for r in s]),
    "probe_vma_s": med([r["probe_vma"]["time"] for r in s]),
}
f = out["formed"]
out["summary_formed"] = {
    "total_py_s": summ(f, "total_py_s"), "total_rs_s": summ(f, "total_rs_s"),
    "run_case_py_s": med([r["run_case_py"]["time"] for r in f]),
    "run_case_rs_s": med([r["run_case_rs"]["time"] for r in f]),
}
print("SUMMARY", json.dumps(out["summary_std"]), flush=True)
print("SUMMARYF", json.dumps(out["summary_formed"]), flush=True)
(HERE / "gr-profile-results.json").write_text(json.dumps(out, indent=1))
print("DONE", flush=True)
