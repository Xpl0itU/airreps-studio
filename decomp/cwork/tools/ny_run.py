#!/usr/bin/env python3
"""ny_run — Task NY: before/after executed-instruction
counts under recipe candidates, MZ basis.

Per record, up to four legs through iu_driver.py on an
AE2RUN_BIN-pinned counting daemon (IU_COUNT=1), exactly
the mj_run/nu_run route:

  c-before   C candidate, standing recipe (no NY env)
  c-after    C candidate, NY_C_* env recipe
  rs-before  Rust port, standing recipe (no NY env)
  rs-after   Rust port, NY_RS_* env recipe

Counts are totals over the case-key intersection of all
legs run (mj_run.analyse's accounting, extended to N
caps). Each leg's driver JSON (verdict / comparable /
failures / blocks / cand_text_bytes) is recorded, and
the re-gate verdicts are computed here:

  after-keep iff tier(after) >= tier(baseline),
  after.comparable >= baseline.comparable, after.failures
  == 0, after.blocks_covered >= baseline.blocks_covered
  and >= the same-language before leg's blocks_covered,
  where baseline = the c-before leg (the standing
  baseline route). Any failed leg -> recipe-rejected;
  the before number stands.

Usage:
  ny_run.py --sel sel.json --out rows.jsonl \
      [--legs c-after,rs-after] [--only 0xADDR,...]
The selection JSON is a list of records: {address, size,
build, c_source, c_symbol, rs_source, rs_symbol}.
Recipe env (NY_C_*/NY_RS_*) is taken from this process's
environment and passed ONLY to the after legs.
"""
import json
import os
import subprocess
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
REPO = DECOMP.parent
OUT = DECOMP / "cwork" / "ny"
CAP = OUT / "cap"
PY = Path.home() / "workspace/airreps/decomp-tools" / \
    "venv" / "bin" / "python3"
DRIVER = DECOMP / "tools" / "fw-opt" / "iu_driver.py"
DAEMON = Path(os.environ.get(
    "NY_DAEMON",
    str(DECOMP / "tools" / "ae2run" / "target-v2" /
        "release" / "ae2run")))

sys.path.insert(0, str(HERE))
import mj_run  # noqa: E402

TIER = {"C-byte": 4, "C-semantic": 3, "coverage-partial": 2,
        "no-comparable": 1, "FAIL": 0}


def load_selection(path):
    return json.loads(Path(path).read_text())


def build_selection():
    """The 666-record pool: nu_run's 566 + NV's 100 keeps."""
    import nu_run
    out = {}
    for addr, r in nu_run.load_selection().items():
        out[addr] = {"address": addr, "size": r["size"],
                     "build": r["build"],
                     "c_source": r["c_source"],
                     "c_symbol": r["c_symbol"],
                     "rs_source": r["rs_source"],
                     "rs_symbol": r["rs_symbol"],
                     "origin": r.get("origin")}
    led = json.loads((DECOMP / "ledger.json").read_text())
    for tag in ("a", "b", "c", "d"):
        sel = json.loads((DECOMP / "cwork" / "nv" /
                          f"sel-nv{tag}.json").read_text())
        pay = json.loads((DECOMP / "cwork" /
                          f"adjudication-nv{tag}.json").read_text())
        keeps = set(pay.get("adjudications", pay))
        for s in sel:
            addr = s["address"]
            if addr not in keeps:
                continue
            rs_src = led[addr]["c_conversion"]["source"]
            out[addr] = {
                "address": addr, "size": s["size"],
                "build": s["build"], "c_source": s["source"],
                "c_symbol": s["symbol"], "rs_source": rs_src,
                "rs_symbol": rs_src[len("src/rust/"):-len(".rs")],
                "origin": f"nv{tag}"}
    # 0x081e672c (NB-S2): the 666th counting row. Its
    # ledger source still names the C file and its gate
    # proof runs on harvested entry states, not the
    # formed chain (0 comparable formed cases) — ny_run
    # cannot re-count it; it is byte-checked only and
    # its after cell is marked, never filled.
    out["0x081e672c"] = {
        "address": "0x081e672c", "size": 290,
        "build": "gcc13@-Os",
        "c_source": "src/app/081e/app_fn_081e672c.c",
        "c_symbol": "fn_081e672c",
        "rs_source": "src/rust/fn_081e672c.rs",
        "rs_symbol": "fn_081e672c", "origin": "nb-s2-special"}
    return [out[a] for a in sorted(out)]


def run_leg(mode, rec, src_rel, symbol, tag, extra_env):
    tag = tag + os.environ.get("NY_SUFFIX", "")
    cap_path = CAP / f"{rec['address'][2:]}_{tag}.json"
    env = dict(os.environ)
    env["AE2RUN_BIN"] = str(DAEMON)
    env["IU_COUNT"] = "1"
    env["IU_CAPTURE"] = str(cap_path)
    for k in list(env):
        if k.startswith("NY_C_") or k.startswith("NY_RS_"):
            del env[k]
    env.update(extra_env)
    t0 = time.time()
    p = subprocess.run(
        [str(PY), str(DRIVER), mode, rec["address"],
         str(rec["size"]), src_rel, rec["build"], symbol],
        capture_output=True, text=True, cwd=REPO, env=env)
    dt = round(time.time() - t0, 1)
    line = None
    for ln in reversed(p.stdout.splitlines()):
        if ln.strip().startswith("{"):
            line = ln
            break
    if p.returncode != 0 or line is None:
        tail = "\n".join((p.stderr or "").splitlines()[-4:])
        raise RuntimeError(f"{tag} leg driver failed: {tail}")
    cap = json.loads(cap_path.read_text())
    return json.loads(line), cap, dt


def by_key(cap, row, leg):
    out = {}
    for e in cap:
        if e["o_insns"] is not None and e["c_insns"] is not None:
            prev = out.get(e["key"])
            if prev is not None and (
                    prev["o_insns"] != e["o_insns"] or
                    prev["c_insns"] != e["c_insns"]):
                row["validation"].append(
                    f"{leg} leg: case {e['key']} repeats with "
                    f"different counts")
            out[e["key"]] = e
    return out


def gate(after, base, before_same_lang):
    """Exact-hold re-gate of an after leg. Returns
    (keep, reasons)."""
    reasons = []
    if TIER.get(after["verdict"], 0) < TIER.get(base["verdict"], 0):
        reasons.append(f"tier {after['verdict']} < baseline "
                       f"{base['verdict']}")
    if after["comparable"] < base["comparable"]:
        reasons.append(f"comparable {after['comparable']} < "
                       f"baseline {base['comparable']}")
    if after["failures"] != 0:
        reasons.append(f"failures {after['failures']} != 0")
    if after["blocks_covered"] < base["blocks_covered"]:
        reasons.append(f"blocks {after['blocks_covered']} < "
                       f"baseline {base['blocks_covered']}")
    if before_same_lang is not None and \
            after["blocks_covered"] < before_same_lang["blocks_covered"]:
        reasons.append(f"blocks {after['blocks_covered']} < "
                       f"before {before_same_lang['blocks_covered']}")
    if before_same_lang is not None and \
            after["comparable"] < before_same_lang["comparable"]:
        reasons.append(f"comparable {after['comparable']} < "
                       f"before {before_same_lang['comparable']}")
    return (not reasons), reasons


def main():
    args = sys.argv[1:]
    def opt(name, default=None):
        return args[args.index(name) + 1] if name in args else default
    sel_path = opt("--sel")
    out_path = Path(opt("--out", str(OUT / "ny-rows.jsonl")))
    legs = opt("--legs", "c-before,c-after,rs-before,rs-after").split(",")
    only = opt("--only")
    only = set(only.split(",")) if only else None
    if sel_path == "POOL":
        sel = build_selection()
    else:
        sel = load_selection(sel_path)
    c_recipe = {k: v for k, v in os.environ.items()
                if k.startswith("NY_C_")}
    rs_recipe = {k: v for k, v in os.environ.items()
                 if k.startswith("NY_RS_") or
                 k == "RUSTC_BOOTSTRAP"}
    OUT.mkdir(parents=True, exist_ok=True)
    CAP.mkdir(parents=True, exist_ok=True)
    done = {}
    if out_path.exists():
        for ln in out_path.read_text().splitlines():
            if ln.strip():
                r = json.loads(ln)
                done[r["address"]] = r
    for rec in sel:
        addr = rec["address"]
        if only and addr not in only:
            continue
        prev = done.get(addr)
        if prev and prev.get("status") == "done" and \
                set(prev.get("legs", [])) >= set(legs):
            continue
        t0 = time.time()
        row = {"address": addr, "size": rec["size"],
               "build": rec["build"], "origin": rec.get("origin"),
               "legs": legs, "validation": [],
               "suffix": os.environ.get("NY_SUFFIX", "")}
        try:
            mj_run.recover_c_source(rec)
            c_rel = f"cwork/mj/csrc/{rec['c_symbol']}.c"
            drvs, caps = {}, {}
            if "c-before" in legs:
                d, cap, dt = run_leg("c", rec, c_rel,
                                     rec["c_symbol"], "cb", {})
                drvs["c_before"], caps["c_before"] = d, cap
                row["c_before_secs"] = dt
            if "c-after" in legs:
                d, cap, dt = run_leg("c", rec, c_rel,
                                     rec["c_symbol"], "ca", c_recipe)
                drvs["c_after"], caps["c_after"] = d, cap
                row["c_after_secs"] = dt
            if "rs-before" in legs:
                d, cap, dt = run_leg("rs", rec, rec["rs_source"],
                                     rec["rs_symbol"], "rb", {})
                drvs["rs_before"], caps["rs_before"] = d, cap
                row["rs_before_secs"] = dt
            if "rs-after" in legs:
                d, cap, dt = run_leg("rs", rec, rec["rs_source"],
                                     rec["rs_symbol"], "ra", rs_recipe)
                drvs["rs_after"], caps["rs_after"] = d, cap
                row["rs_after_secs"] = dt
            row["drv"] = drvs
            maps = {k: by_key(v, row, k) for k, v in caps.items()}
            keys = None
            for m in maps.values():
                keys = set(m) if keys is None else keys & set(m)
            keys = sorted(keys or [])
            row["cases_intersection"] = len(keys)
            if not keys:
                row["validation"].append("empty case intersection")
            else:
                ref = maps[sorted(maps)[0]]
                o_bad = [k for k in keys
                         if any(maps[m][k]["o_insns"] !=
                                ref[k]["o_insns"] for m in maps)]
                if o_bad:
                    row["validation"].append(
                        f"orig counts differ across legs on "
                        f"{len(o_bad)}/{len(keys)} cases")
                row["orig_insns"] = sum(ref[k]["o_insns"]
                                        for k in keys)
                for name, m in maps.items():
                    row[f"{name}_insns"] = sum(
                        m[k]["c_insns"] for k in keys)
                s_bad = {}
                names = sorted(maps)
                for i, a in enumerate(names):
                    for b in names[i + 1:]:
                        bad = [k for k in keys
                               if (maps[a][k]["status"],
                                   maps[a][k]["detail"]) !=
                               (maps[b][k]["status"],
                                maps[b][k]["detail"])]
                        if bad:
                            s_bad[f"{a} vs {b}"] = len(bad)
                if s_bad:
                    row["status_diffs"] = s_bad
            base = drvs.get("c_before")
            if base is not None:
                if "c_after" in drvs:
                    keep, why = gate(drvs["c_after"], base,
                                     drvs.get("c_before"))
                    row["c_gate"] = {"keep": keep, "reasons": why}
                if "rs_after" in drvs:
                    keep, why = gate(drvs["rs_after"], base,
                                     drvs.get("rs_before"))
                    row["rs_gate"] = {"keep": keep, "reasons": why}
            row["status"] = "done" if not row["validation"] \
                else "validation-failed"
        except Exception as e:
            row = {"address": addr, "status": "error",
                   "error": str(e)[:500], "legs": legs}
        row["secs"] = round(time.time() - t0, 1)
        with out_path.open("a") as f:
            f.write(json.dumps(row) + "\n")
        print(f"{addr} {row['status']} "
              f"orig={row.get('orig_insns')} "
              f"cb={row.get('c_before_insns')} "
              f"ca={row.get('c_after_insns')} "
              f"rb={row.get('rs_before_insns')} "
              f"ra={row.get('rs_after_insns')} "
              f"{row['secs']}s", flush=True)


if __name__ == "__main__":
    main()
