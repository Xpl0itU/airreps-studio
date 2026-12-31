#!/usr/bin/env python3
"""JV4 Phase 3a gate orchestrator (NY methodology, JV4 population).

Per record, per language: candidate recipes are gated on the
CURRENT source in this tree:
  - adjudication: ny_run legs (before + after on the common case
    intersection; ny_run.gate exact-hold vs the c-before baseline,
    which is also the JV4 relaxed keep rule's baseline leg:
    comparable >= baseline, failures == 0, blocks >= baseline,
    tier >= baseline);
  - LZ: fn_diff_test corpora a+b, verdict attributed per
    language (NY p2a_lz logic); IDENTICAL required.
Rescue / Tier-2 records additionally gate the Rust leg through
the relocated OA gate (oa_gate_driver, candidate executed at
its cave on the cand_addr daemon) vs its own standing relocated
run, and LZ through oa_fn_diff.
Counts: ny_run before/after executed-insns on the leg
intersection (MZ basis).

Resumable: progress.json updated after every sub-step.
Daemon: AE2RUN_BIN / NY_DAEMON pinned to the NX-OA composed
daemon (cand_addr support). RS json route: NY_RS_TARGET_DIR =
the JV4 build-std sysroot shim (jv4-eabi/jv4-eabihf names
symlinked to NY's ny-* names), RUSTC_BOOTSTRAP=1.
"""
import json
import os
import subprocess
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
WT = HERE.parents[3]
DECOMP = WT / "decomp"
PY = Path.home() / "workspace/airreps/decomp-tools" / "venv" / "bin" / "python3"
DAEMON = "/home/hatch/workspace/airreps/nxoa-daemon-src/target-v2/release/ae2run"
SHIM = "/home/hatch/workspace/airreps/jv4-json-shim"
PROG = HERE / "progress.json"
SEL_ONE = HERE / f"sel-one-{os.getpid()}.json"

sys.path.insert(0, str(DECOMP / "cwork" / "tools"))
import ny_run as nyr  # noqa: E402

ENVS = {
    ("c", "o2"): {"NY_C_OPT": "-O2"},
    ("c", "o3"): {"NY_C_OPT": "-O3"},
    ("rs", "o3"): {"NY_RS_OPT": "3"},
    ("rs", "json"): {"RUSTC_BOOTSTRAP": "1", "NY_RS_TARGET_DIR": SHIM},
}
RUN_OF = {("c", "o2"): "A", ("rs", "o3"): "A",
          ("c", "o3"): "B", ("rs", "json"): "B"}
RUN_ENV = {"A": {"NY_C_OPT": "-O2", "NY_RS_OPT": "3"},
           "B": {"NY_C_OPT": "-O3", "RUSTC_BOOTSTRAP": "1",
                 "NY_RS_TARGET_DIR": SHIM}}
TIE_PREF = {"c": ["o2", "o3"], "rs": ["json", "o3"]}


def clean_env(extra):
    env = dict(os.environ)
    for k in list(env):
        if k.startswith("NY_C_") or k.startswith("NY_RS_") or \
                k in ("RUSTC_BOOTSTRAP", "NY_SUFFIX"):
            del env[k]
    env.update(extra)
    env["AE2RUN_BIN"] = DAEMON
    env["NY_DAEMON"] = DAEMON
    return env


def run_ny(rec, run_tag, legs, suffix):
    out = HERE / f"rows-{rec['address'][2:]}-{run_tag}.jsonl"
    if out.exists():
        out.unlink()
    SEL_ONE.write_text(json.dumps([rec]))
    env = clean_env(RUN_ENV[run_tag])
    env["NY_SUFFIX"] = suffix
    p = subprocess.run(
        [str(PY), str(DECOMP / "cwork/tools/ny_run.py"),
         "--sel", str(SEL_ONE), "--out", str(out),
         "--legs", ",".join(legs), "--only", rec["address"]],
        capture_output=True, text=True, cwd=WT, env=env,
        timeout=3600)
    rows = [json.loads(ln) for ln in out.read_text().splitlines()
            if ln.strip()]
    if not rows or rows[-1].get("status") != "done":
        raise RuntimeError(
            f"ny_run {run_tag} {rec['address']}: "
            f"{(rows[-1] if rows else p.stderr[-300:])}")
    return rows[-1]


def lz_verdict_for(res, lang):
    if res["verdict"] == "UNTESTABLE":
        return "LZ-untestable: " + res.get("reason", "?")
    if res.get("comparable_total", 0) == 0:
        return "LZ-untestable: no comparable case in any corpus"
    if res["verdict"] == "IDENTICAL":
        return "IDENTICAL"
    key = "c_status" if lang == "c" else "r_status"
    other = "r_status" if lang == "c" else "c_status"
    mine = [d for d in res.get("divergent_cases", [])
            if d.get(key) != "pass" and d.get(other) == "pass"]
    if mine:
        return (f"DIVERGENT ({len(mine)} case(s), "
                f"e.g. {mine[0].get('case')})")
    return "IDENTICAL"


def run_lz(rec, lang, recipe, cave=None):
    env = clean_env(ENVS.get((lang, recipe), {}))
    tmp = HERE / f"lz-{rec['address'][2:]}-{lang}-{recipe}.json"
    if lang == "rs" and cave:
        argv = [str(PY), str(DECOMP / "cwork/tools/oa_fn_diff.py"),
                rec["address"], cave, "--out", str(tmp)]
    else:
        argv = [str(PY), str(DECOMP / "cwork/tools/fn_diff_test.py"),
                rec["address"], "--out", str(tmp)]
    p = subprocess.run(argv, capture_output=True, text=True,
                       cwd=WT, env=env, timeout=3600)
    try:
        res = json.loads(tmp.read_text())["results"][0]
        return lz_verdict_for(res, lang)
    except Exception as e:
        return f"LZ-untestable: run failed ({e}; {p.stderr[-200:]})"


def run_oa_gate(rec, recipe, cave):
    env = clean_env(ENVS.get(("rs", recipe), {}))
    p = subprocess.run(
        [str(PY), str(DECOMP / "cwork/tools/oa_gate_driver.py"),
         rec["address"], str(rec["size"]), rec["rs_source"],
         rec["build"], rec["rs_symbol"], cave],
        capture_output=True, text=True, cwd=WT, env=env,
        timeout=3600)
    for ln in reversed(p.stdout.splitlines()):
        if ln.strip().startswith("{"):
            return json.loads(ln)
    raise RuntimeError(f"oa_gate {rec['address']} {recipe}: "
                       f"{p.stderr[-300:]}")


def gate_of(drv_after, drv_base, drv_before):
    keep, why = nyr.gate(drv_after, drv_base, drv_before)
    return {"keep": keep, "reasons": why,
            "verdict": drv_after["verdict"],
            "comparable": drv_after["comparable"],
            "failures": drv_after["failures"],
            "blocks_covered": drv_after["blocks_covered"],
            "blocks_total": drv_after["blocks_total"],
            "base_comparable": drv_base["comparable"],
            "base_blocks": drv_base["blocks_covered"],
            "base_verdict": drv_base["verdict"]}


def oa_gate_cmp(after, base):
    reasons = []
    if nyr.TIER.get(after["verdict"], 0) < nyr.TIER.get(base["verdict"], 0):
        reasons.append(f"tier {after['verdict']} < {base['verdict']}")
    if after["comparable"] < base["comparable"]:
        reasons.append(f"comparable {after['comparable']} < {base['comparable']}")
    if after["failures"] != 0:
        reasons.append(f"failures {after['failures']} != 0")
    if after["blocks_covered"] < base["blocks_covered"]:
        reasons.append(f"blocks {after['blocks_covered']} < {base['blocks_covered']}")
    return {"keep": not reasons, "reasons": reasons,
            "verdict": after["verdict"],
            "comparable": after["comparable"],
            "failures": after["failures"],
            "blocks_covered": after["blocks_covered"],
            "base_comparable": base["comparable"],
            "base_blocks": base["blocks_covered"],
            "base_verdict": base["verdict"]}


def main():
    sel = {r["address"]: r for r in json.loads(
        (DECOMP / "cwork/ny/pool-sel.json").read_text())}
    # pool-sel.json carries a bogus c_symbol for some NV
    # records ("__attribute__", or a __<addr8>-suffixed name
    # where the source defines the plain name) -- NY's shard
    # sels carried the corrections. Re-derive: parse the
    # source's non-static function definitions; if c_symbol
    # is not one of them, take the single definition, else
    # the one ending with the record's addr8.
    import re as _re
    for _addr, _r in sel.items():
        _src = DECOMP / _r["c_source"]
        if not _src.exists():
            continue
        _lines = _src.read_text(errors="ignore").splitlines()
        _defs = []
        for _i, _ln in enumerate(_lines):
            if _ln.startswith("static"):
                continue
            _m = _re.match(
                r"^[A-Za-z_]\w*(?:[\s\*]+[A-Za-z_]\w*)*"
                r"[\s\*]+([A-Za-z_]\w*)\s*\([^;]*\)\s*(\{.*)?$",
                _ln)
            if not _m:
                continue
            if not _m.group(2) and not (
                    _i + 1 < len(_lines)
                    and _lines[_i + 1].startswith("{")):
                continue
            if _m.group(1) not in ("if", "while", "for",
                                    "return", "sizeof"):
                _defs.append(_m.group(1))
        if _r["c_symbol"] in _defs or not _defs:
            continue
        _suf = [d for d in _defs if d.endswith(_addr[2:])]
        if len(_suf) == 1:
            _r["c_symbol"] = _suf[0]
        elif len(_defs) == 1:
            _r["c_symbol"] = _defs[0]
    classify = json.loads((HERE / "classify.json").read_text())
    caves = {}
    for f in ("oa-rescue-44.json", "oa-rescue-45.json"):
        for e in json.loads((DECOMP / f"tools/jv4/{f}").read_text()):
            caves[e["entry"]] = e["cave"]
    prog = json.loads(PROG.read_text()) if PROG.exists() else {}

    def save(addr):
        cur = json.loads(PROG.read_text()) if PROG.exists() else {}
        cur[addr] = prog[addr]
        PROG.write_text(json.dumps(cur, indent=1))
        prog[addr] = cur[addr]
    only = sys.argv[1].split(",") if len(sys.argv) > 1 else None
    for addr in sorted(classify):
        if only and addr not in only:
            continue
        if prog.get(addr, {}).get("decision"):
            continue
        try:
            process(addr, sel, classify, caves, prog, save)
        except Exception as e:
            st = prog.setdefault(addr, {})
            st["error"] = f"{type(e).__name__}: {e}"[:400]
            save(addr)
            print(f"{addr} ERROR {st['error']}", flush=True)
    print("GATE-DONE", flush=True)


def process(addr, sel, classify, caves, prog, save):
        if True:
            rec = sel[addr]
            cl = classify[addr]
            cave = caves.get(addr) if cl["group"] in ("rescue", "tier2") else None
            st = prog.setdefault(addr, {})
            t0 = time.time()
            # candidate sets per language
            cand = {}
            for lang in ("rs", "c"):
                if cl[lang]["snap_valid"]:
                    cand[lang] = [cl[lang]["snap_recipe"]]
                else:
                    cand[lang] = ["json", "o3"] if lang == "rs" else ["o2", "o3"]
            # ny_run runs A/B as needed
            need_runs = {}
            for lang, recipes in cand.items():
                for r in recipes:
                    need_runs.setdefault(RUN_OF[(lang, r)], []).append((lang, r))
            rows = {}
            for tag, pairs in sorted(need_runs.items()):
                if st.get("runs", {}).get(tag):
                    rows[tag] = st["runs"][tag]
                    continue
                legs = ["c-before", "rs-before"]
                if any(l == "c" for l, _ in pairs):
                    legs.append("c-after")
                if any(l == "rs" for l, _ in pairs):
                    legs.append("rs-after")
                row = run_ny(rec, tag, legs, f"_jv4{tag}")
                st.setdefault("runs", {})[tag] = row
                rows[tag] = row
                save(addr)
            if not rows:  # both from progress
                rows = st["runs"]
            # standing baseline drv (any run's before legs)
            any_row = next(iter(rows.values()))
            base_c = any_row["drv"]["c_before"]
            base_rs = any_row["drv"]["rs_before"]
            # evaluate candidates
            ev = {}
            for lang in ("rs", "c"):
                ev[lang] = {}
                for r in cand[lang]:
                    row = rows[RUN_OF[(lang, r)]]
                    drv_after = row["drv"][f"{lang}_after"]
                    drv_before = row["drv"][f"{lang}_before"]
                    g = gate_of(drv_after, base_c, drv_before)
                    lzk = f"{lang}:{r}"
                    if st.get("lz", {}).get(lzk) is None:
                        st.setdefault("lz", {})[lzk] = run_lz(
                            rec, lang, r, cave if lang == "rs" else None)
                        save(addr)
                    lz = st["lz"][lzk]
                    e = {"gate": g, "lz": lz,
                         "after_insns": row.get(f"{lang}_after_insns"),
                         "before_insns": row.get(f"{lang}_before_insns"),
                         "orig_insns": row.get("orig_insns"),
                         "keep": g["keep"] and lz == "IDENTICAL"}
                    if lang == "rs" and cave:
                        oak = f"oa:{r}"
                        if st.get("oa", {}).get("standing") is None:
                            st.setdefault("oa", {})["standing"] = \
                                run_oa_gate(rec, "standing", cave)
                            save(addr)
                        if st["oa"].get(oak) is None:
                            st["oa"][oak] = run_oa_gate(rec, r, cave)
                            save(addr)
                        og = oa_gate_cmp(st["oa"][oak], st["oa"]["standing"])
                        e["oa_gate"] = og
                        e["keep"] = e["keep"] and og["keep"]
                    ev[lang][r] = e
            # standing gate numbers (for fallback record + counting)
            st["standing_gate"] = {
                "c": gate_of(base_c, base_c, base_c),
                "rs": gate_of(base_rs, base_c, base_rs)}
            st["standing_counts"] = {
                "c": any_row.get("c_before_insns"),
                "rs": any_row.get("rs_before_insns"),
                "orig": any_row.get("orig_insns")}
            if cave and st.get("oa", {}).get("standing") is None:
                st.setdefault("oa", {})["standing"] = \
                    run_oa_gate(rec, "standing", cave)
            # decide per language: lowest after_insns among keeps,
            # tie -> TIE_PREF order; none -> standing + LZ standing.
            dec = {}
            for lang in ("rs", "c"):
                keeps = [(r, ev[lang][r]) for r in cand[lang]
                         if ev[lang][r]["keep"]]
                if keeps:
                    keeps.sort(key=lambda kv: (
                        kv[1]["after_insns"],
                        TIE_PREF[lang].index(kv[0])))
                    r, e = keeps[0]
                    dec[lang] = {"recipe": r,
                                 "provenance": "snapshot6"
                                 if cl[lang]["snap_valid"] else "derived",
                                 "after_insns": e["after_insns"],
                                 "before_insns": e["before_insns"]}
                else:
                    lzk = f"{lang}:standing"
                    if st.get("lz", {}).get(lzk) is None:
                        st.setdefault("lz", {})[lzk] = run_lz(
                            rec, lang, "standing",
                            cave if lang == "rs" else None)
                        save(addr)
                    dec[lang] = {"recipe": "standing",
                                 "provenance": "fallback",
                                 "after_insns": st["standing_counts"][lang],
                                 "before_insns": st["standing_counts"][lang],
                                 "standing_lz": st["lz"][lzk]}
            st["eval"] = ev
            st["decision"] = dec
            st["secs"] = round(time.time() - t0, 1)
            save(addr)
            print(f"{addr} rs={dec['rs']['recipe']}({dec['rs']['provenance']}) "
                  f"c={dec['c']['recipe']}({dec['c']['provenance']}) "
                  f"{st['secs']}s", flush=True)


if __name__ == "__main__":
    main()
