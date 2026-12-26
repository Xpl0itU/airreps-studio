#!/usr/bin/env python3
"""HC parity + bench: ae2_probe.probe_fn (Python ground
truth) vs ae2run_probe.probe_fn_rs (daemon ladder +
pipeline job, VMA ladder via the daemon semantic job).

Parity: full res-dict equality (canonical JSON) and
cand_store equality by per-candidate SHA-256, over the
GL parity sample (long-green records; NOT HB's pool).
Forced fresh: no result caching anywhere in either path.

Bench (--bench): the 12 HC profile records, 3 interleaved
rounds of {python, daemon serial ladder, daemon 4-lane
ladder}, medians reported. The box is shared with Task
HB — contention is a stated caveat on every figure.

Run with the decomp-tools venv python; PATH must carry
/usr/lib/llvm-23/bin (the chain drivers' env).
"""
import hashlib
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
import parity as P  # noqa: E402
import ae2run_probe as rp  # noqa: E402
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS  # noqa: E402

md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
md.detail = True


def build_fns(per_class):
    out = []
    for rec in P.build_sample(per_class):
        addr = int(rec["address"], 16)
        try:
            fnobj = gen_band.Func(addr, rec["size"], md)
        except gen_band.Unsupported:
            continue
        rv = not gen_band.r0_dead_at_exits(fnobj)
        symbol = Path(rec["source"]).stem.split("__")[0]
        out.append({"address": rec["address"], "symbol": symbol,
                    "source": rec["source"], "size": rec["size"],
                    "leaf": True, "returns_value": rv,
                    "cls": rec["cls"]})
    return out


def store_hashes(store):
    return {c: {o: hashlib.sha256(b).hexdigest()
                for o, b in per.items()}
            for c, per in store.items()}


def first_diff(a, b, path=""):
    if type(a) is not type(b):
        return f"{path}: type {type(a).__name__} vs {type(b).__name__}"
    if isinstance(a, dict):
        for k in sorted(set(a) | set(b)):
            if k not in a:
                return f"{path}.{k}: only in rs"
            if k not in b:
                return f"{path}.{k}: only in py"
            d = first_diff(a[k], b[k], f"{path}.{k}")
            if d:
                return d
        return None
    if a != b:
        sa, sb = str(a), str(b)
        return f"{path}: py={sa[:160]} rs={sb[:160]}"
    return None


def parity():
    fns = build_fns(5)
    print(f"parity sample: {len(fns)} records", flush=True)
    results = []
    bad = 0
    for fn in fns:
        t0 = time.perf_counter()
        res_py, _, store_py = ae2.probe_fn(fn, 32)
        t_py = time.perf_counter() - t0
        t0 = time.perf_counter()
        res_rs, _, store_rs = rp.probe_fn_rs(fn, 32, ladder_par=1)
        t_rs = time.perf_counter() - t0
        d = first_diff(res_py, res_rs)
        h_py, h_rs = store_hashes(store_py), store_hashes(store_rs)
        hd = None if h_py == h_rs else first_diff(h_py, h_rs, "store")
        ok = d is None and hd is None
        bad += 0 if ok else 1
        results.append({"address": fn["address"], "cls": fn["cls"],
                        "tier_py": res_py.get("tier"),
                        "ok": ok, "diff": d or hd,
                        "t_py": round(t_py, 2), "t_rs": round(t_rs, 2)})
        print(f"{fn['address']}: {'OK ' if ok else 'BAD'} "
              f"tier {res_py.get('tier')} py {t_py:.1f}s "
              f"rs {t_rs:.1f}s {d or hd or ''}", flush=True)
    out = {"records": results, "bad": bad,
           "fallbacks": rp.FALLBACKS}
    (HERE / "probe-parity-results.json").write_text(
        json.dumps(out, indent=1))
    print(f"parity: {len(results) - bad}/{len(results)} exact, "
          f"fallbacks {rp.FALLBACKS}")
    return bad


def bench():
    fns = build_fns(3)
    print(f"bench sample: {len(fns)} records", flush=True)
    rows = []
    for fn in fns:
        ts = {"py": [], "rs1": [], "rs4": []}
        for _ in range(3):
            t0 = time.perf_counter()
            ae2.probe_fn(fn, 32)
            ts["py"].append(time.perf_counter() - t0)
            t0 = time.perf_counter()
            rp.probe_fn_rs(fn, 32, ladder_par=1)
            ts["rs1"].append(time.perf_counter() - t0)
            t0 = time.perf_counter()
            rp.probe_fn_rs(fn, 32, ladder_par=4)
            ts["rs4"].append(time.perf_counter() - t0)
        med = {k: round(statistics.median(v), 2) for k, v in ts.items()}
        rows.append({"address": fn["address"], "cls": fn["cls"], **med})
        print(f"{fn['address']} ({fn['cls']}): py {med['py']}s "
              f"rs-serial {med['rs1']}s rs-par4 {med['rs4']}s",
              flush=True)
    tot = {k: round(statistics.median(r[k] for r in rows), 2)
           for k in ("py", "rs1", "rs4")}
    print("MEDIAN per record:", tot)
    (HERE / "probe-bench-results.json").write_text(json.dumps(
        {"records": rows, "median": tot,
         "fallbacks": rp.FALLBACKS}, indent=1))
    return tot


if __name__ == "__main__":
    if "--bench" in sys.argv:
        bench()
    else:
        sys.exit(1 if parity() else 0)
