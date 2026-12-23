#!/usr/bin/env python3
"""GL Phase 1 profiler — per-phase timing of the standard S865 chain.

Phases per sampled record (all primitives are the chain's own):
  gen    : gen_band Func build + Sim render + Nat render attempt
  probe  : ae2_probe.probe_fn (compiler ladder + byte compare +
           semantic fallback at the probe case count)
  verify : rebuild winning build + ae2 semantic_check_vma(128 cases)
  cover  : verify_band.block_coverage over the original

External-tool invocations inside cprobe are counted/timed by
wrapping cprobe.run. _run_vma / _run_cov calls are counted/timed by
wrapping the module attributes. A cap=0 microbenchmark splits
_run_vma setup cost from emulation cost.

Outputs JSON to decomp/tools/gl/profile-results.json.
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

import cprobe  # noqa: E402
import gen_band  # noqa: E402
import ae2_probe as ae2  # noqa: E402
import verify_band  # noqa: E402
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS  # noqa: E402

# ---------------- instrumentation ----------------
tool_stats = {"calls": 0, "time": 0.0, "by_tool": {}}
_orig_cprobe_run = cprobe.run


def timed_run(cmd, **kw):
    t0 = time.perf_counter()
    try:
        return _orig_cprobe_run(cmd, **kw)
    finally:
        dt = time.perf_counter() - t0
        tool_stats["calls"] += 1
        tool_stats["time"] += dt
        name = Path(str(cmd[0])).name
        e = tool_stats["by_tool"].setdefault(name, {"calls": 0, "time": 0.0})
        e["calls"] += 1
        e["time"] += dt


cprobe.run = timed_run

run_stats = {"run_vma": {"calls": 0, "time": 0.0},
             "run_cov": {"calls": 0, "time": 0.0}}
_orig_run_vma = ae2._run_vma


def timed_run_vma(*a, **kw):
    t0 = time.perf_counter()
    try:
        return _orig_run_vma(*a, **kw)
    finally:
        run_stats["run_vma"]["calls"] += 1
        run_stats["run_vma"]["time"] += time.perf_counter() - t0


ae2._run_vma = timed_run_vma

_orig_run_cov = verify_band._run_cov


def timed_run_cov(*a, **kw):
    t0 = time.perf_counter()
    try:
        return _orig_run_cov(*a, **kw)
    finally:
        run_stats["run_cov"]["calls"] += 1
        run_stats["run_cov"]["time"] += time.perf_counter() - t0


verify_band._run_cov = timed_run_cov


def snap():
    return (dict(tool_stats), {k: dict(v) for k, v in run_stats.items()})


def delta(a, b):
    tools = {"calls": b[0]["calls"] - a[0]["calls"],
             "time": b[0]["time"] - a[0]["time"]}
    runs = {k: {"calls": b[1][k]["calls"] - a[1][k]["calls"],
                "time": b[1][k]["time"] - a[1][k]["time"]}
            for k in a[1]}
    return tools, runs


# ---------------- sample ----------------
def build_sample(per_class=8):
    led = json.loads((DECOMP / "ledger.json").read_text())
    ledmap = dict(led)
    classes = {"byte": [], "sem": [], "partial": [], "nocomp": []}
    for pay_name in ("adjudication-gi.json", "adjudication-ge.json",
                     "adjudication-fz.json", "adjudication-fx.json"):
        pay = json.loads((CWORK / pay_name).read_text())
        for addr, e in pay.items():
            src = e.get("probe_source") or e.get("source")
            if not src or addr not in ledmap:
                continue
            if not (DECOMP / src).exists():
                continue
            tier = e.get("probe_tier", "")
            formed = e.get("formed") or {}
            cls = None
            if tier == "C-byte":
                cls = "byte"
            elif tier == "C-semantic":
                cls = "sem"
            elif formed.get("comparable", 0) > 0 and \
                    formed.get("blocks_covered", 0) < formed.get("blocks_total", 0):
                cls = "partial"
            elif tier == "asm":
                cls = "nocomp"
            if cls and len(classes[cls]) < per_class * 3:
                if addr not in [r["address"] for r in classes[cls]]:
                    classes[cls].append({
                        "address": addr, "source": src, "cls": cls,
                        "size": ledmap[addr]["size"],
                        "build": e.get("probe_semantic_build", "gcc13@-Os"),
                        "payload": pay_name})
    out = []
    seen = set()
    for cls, rows in classes.items():
        for row in rows:
            if row["address"] in seen:
                continue
            seen.add(row["address"])
            out.append(row)
            if len([r for r in out if r["cls"] == cls]) >= per_class:
                break
    return out


def median3(fn, repeats):
    ts = []
    last = None
    for _ in range(repeats):
        t0 = time.perf_counter()
        last = fn()
        ts.append(time.perf_counter() - t0)
    return statistics.median(ts), last


def profile_record(rec, md, repeats):
    addr = int(rec["address"], 16)
    size = rec["size"]
    img = cprobe.IMAGE.read_bytes()
    orig = img[addr - cprobe.FLASH_OF_RAW0: addr - cprobe.FLASH_OF_RAW0 + size]
    r = {"address": rec["address"], "cls": rec["cls"], "size": size,
         "source": rec["source"], "payload": rec["payload"]}

    # --- gen phase ---
    def do_gen():
        fn = gen_band.Func(addr, size, md)
        try:
            gen_band.Sim(fn).render(f"fn_{addr:08x}")
        except gen_band.Unsupported:
            pass
        try:
            gen_band.Nat(fn).render(f"fn_{addr:08x}")
        except gen_band.Unsupported:
            pass
        return fn
    t_gen, fnobj = median3(do_gen, repeats)
    r["gen_s"] = t_gen
    leaf = not fnobj.ext_calls and not any(
        (gen_band.base_mnemonic(i) == "bx" and
         gen_band.reg_idx(i, i.operands[0]) not in (14,)) or
        (gen_band.is_branch(i) and
         not (addr <= i.operands[-1].imm < addr + size))
        for blk in fnobj.blocks.values() for i in blk)
    symbol = Path(rec["source"]).stem.split("__")[0]
    fn = {"address": rec["address"], "symbol": symbol,
          "source": rec["source"], "size": size, "leaf": leaf}

    # --- probe phase ---
    s0 = snap()
    t_probe, res = median3(lambda: ae2.probe_fn(fn, 32)[0], repeats)
    tools, runs = delta(s0, snap())
    r["probe_s"] = t_probe
    r["probe_tools"] = tools
    r["probe_runs"] = runs
    r["probe_tier"] = res.get("tier") or (
        "C-byte" if res.get("byte_passes") else "?")

    # --- verify phase: rebuild winner + 128-case differential ---
    cname, opt = rec["build"].split("@")
    cfg = dict(cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(CWORK / "tools" / "ghidra_types.h")]
    src = DECOMP / rec["source"]

    def do_verify():
        s_in = snap()
        obj = cprobe.compile_obj(cfg, src, opt, f"glprof_{symbol}_{cname}")
        if leaf:
            try:
                cand = cprobe.linked_bytes(cfg, obj, symbol, addr,
                                           f"glprof_{symbol}_{cname}_x")
            except Exception:
                cand = cprobe.section_bytes(cfg, obj, symbol,
                                            f"glprof_{symbol}_{cname}_x")
        else:
            cand = cprobe.vma_bytes(cfg, obj, symbol, addr, size,
                                    f"glprof_{symbol}_{cname}_x")
        t_build = time.perf_counter()
        verdict = ae2.semantic_check_vma(orig, cand, addr, cases=128)
        return verdict, s_in, t_build
    s0 = snap()
    verdict = None
    build_t = None
    vts = []
    for _ in range(repeats):
        t_start = time.perf_counter()
        verdict, s_in, tb = do_verify()
        build_t = tb - t_start
        vts.append(time.perf_counter() - t_start)
    ts = statistics.median(vts)
    tools, runs = delta(s0, snap())
    r["verify_s"] = ts
    r["verify_build_s"] = build_t
    r["verify_tools"] = tools
    r["verify_runs"] = runs
    r["verify_verdict"] = verdict[0] if verdict else "?"

    # --- coverage phase ---
    s0 = snap()
    t_cov, cov = median3(lambda: verify_band.block_coverage(fnobj, orig),
                         repeats)
    tools, runs = delta(s0, snap())
    r["cover_s"] = t_cov
    r["cover_runs"] = runs
    r["cover_blocks"] = [len(cov[0]), len(cov[1])]
    return r


def micro():
    out = {}
    img_path = cprobe.IMAGE
    ts = []
    for _ in range(5):
        t0 = time.perf_counter()
        img_path.read_bytes()
        ts.append(time.perf_counter() - t0)
    out["image_read_s"] = statistics.median(ts)
    # seeded window generation, cold (unique case ids dodge the cache)
    ts = []
    for i in range(3):
        t0 = time.perf_counter()
        ae2._seeded_window(0x04000000, 0x800000, 10_000 + i)
        ts.append(time.perf_counter() - t0)
    out["seeded_window_8mb_cold_s"] = statistics.median(ts)
    ts = []
    for _ in range(3):
        t0 = time.perf_counter()
        ae2._seeded_window(0x04000000, 0x800000, 10_000)
        ts.append(time.perf_counter() - t0)
    out["seeded_window_8mb_warm_s"] = statistics.median(ts)
    return out


def main():
    ap_repeats = int(sys.argv[1]) if len(sys.argv) > 1 else 2
    per_class = int(sys.argv[2]) if len(sys.argv) > 2 else 8
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    sample = build_sample(per_class)
    print(f"sample: {len(sample)} records", flush=True)
    results = {"micro": micro(), "records": []}
    for i, rec in enumerate(sample):
        try:
            r = profile_record(rec, md, ap_repeats)
        except Exception as e:
            r = {"address": rec["address"], "cls": rec["cls"],
                 "error": f"{type(e).__name__}: {e}"}
        results["records"].append(r)
        print(f"[{i + 1}/{len(sample)}] {rec['address']} {rec['cls']} "
              f"{json.dumps({k: v for k, v in r.items() if k.endswith('_s')})}",
              flush=True)
        (HERE / "profile-results.json").write_text(json.dumps(results, indent=1))
    print("done")


if __name__ == "__main__":
    main()
