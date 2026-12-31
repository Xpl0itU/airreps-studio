#!/usr/bin/env python3
"""P2BCD orchestrator: byte filters -> ny_run legs -> rows.
Slices: B=pool[167:334], C=pool[334:500], D=pool[500:666].
Resumable: per-slice state p2{s}-state.json; rows appended to
p2bcd-rows.jsonl as each record completes."""
import json, os, subprocess, sys, time
from pathlib import Path

WT = Path.home() / "workspace/airreps/ny-p2b-wt"
NY = WT / "decomp/cwork/ny"
TOOLS = WT / "decomp/cwork/tools"
PY = Path.home() / "workspace/airreps/decomp-tools/venv/bin/python3"
DAEMON = WT / "decomp/tools/ae2run/target-v2/release/ae2run"
POOL = NY / "pool-sel.json"
ROWS = NY / "p2bcd-rows.jsonl"
SPECIAL = "0x081e672c"
SLICES = {"b": (167, 334), "c": (334, 500), "d": (500, 666)}

RECIPES = {
    "rs-o3":  {"NY_RS_OPT": "3"},
    "rs-json": {"RUSTC_BOOTSTRAP": "1",
                "NY_RS_TARGET_DIR": "/home/hatch/workspace/airreps/ny-json-scratch"},
    "c-o2": {"NY_C_OPT": "-O2"},
    "c-o3": {"NY_C_OPT": "-O3"},
}
# run A carries c-o2 + rs-o3; run B carries c-o3 + rs-json
RUN_OF = {"c-o2": "A", "rs-o3": "A", "c-o3": "B", "rs-json": "B"}
LANG_RECIPES = {"c": ["c-o2", "c-o3"], "rs": ["rs-o3", "rs-json"]}
TIE_PREF = {"c": ["c-o2", "c-o3"], "rs": ["rs-json", "rs-o3"]}

sys.path.insert(0, str(TOOLS))
import ny_run as nyr  # gate() + TIER, exact chain logic

# Task OC overlap tagging (RESULTS-OC.md s.7): counts stay
# recipe evidence on pre-fix sources; integration excludes.
def load_tags():
    p = NY / "oc-overlap.json"
    tags = {}
    if p.exists():
        d = json.loads(p.read_text())
        for a in d.get("oc60", []):
            tags[a] = "oc-source-changed"
        for a in d.get("pulled", []):
            tags[a] = "pulled-by-oc"
    tags["0x082d4b00"] = "oc-pending-decision"
    return tags


TAGS = load_tags()


def sel_path(s):
    return NY / f"p2{s}-sel.json"


def load_sel(s):
    p = sel_path(s)
    if not p.exists():
        pool = json.loads(POOL.read_text())
        a, b = SLICES[s]
        p.write_text(json.dumps(pool[a:b], indent=1))
    return json.loads(p.read_text())


def state_path(s):
    return NY / f"p2{s}-state.json"


def load_state(s):
    p = state_path(s)
    return json.loads(p.read_text()) if p.exists() else {"done": {}}


def save_state(s, st):
    state_path(s).write_text(json.dumps(st))


def read_jsonl(p):
    rows = {}
    if Path(p).exists():
        for ln in Path(p).read_text().splitlines():
            if ln.strip():
                r = json.loads(ln)
                if "address" in r:
                    rows[r["address"]] = r
    return rows


def byte_filter(s, lang, recipe_name):
    sel = load_sel(s)
    out = NY / f"p2{s}-bytes-{lang}-{recipe_name}.jsonl"
    if out.exists() and sum(1 for _ in out.open()) >= len(sel):
        return out
    env = dict(os.environ)
    for k in list(env):
        if k.startswith("NY_C_") or k.startswith("NY_RS_") or \
                k == "RUSTC_BOOTSTRAP":
            del env[k]
    env.update(RECIPES[recipe_name])
    inp = "\n".join(json.dumps(r) for r in sel)
    with out.open("w") as f:
        p = subprocess.run([str(PY), str(TOOLS / "ny_bytes.py"), lang],
                           input=inp, capture_output=True, text=True,
                           cwd=WT, env=env)
        f.write(p.stdout)
        if p.returncode != 0:
            f.write(json.dumps({"fatal": p.stderr[-500:]}) + "\n")
    return out


def run_capped(argv, env, timeout=3600):
    """subprocess.run with a hard cap: on timeout kill the
    whole process group (ny_run's daemon grandchildren
    otherwise orphan and keep eating the box)."""
    import signal
    proc = subprocess.Popen(argv, stdout=subprocess.PIPE,
                            stderr=subprocess.PIPE, text=True,
                            cwd=WT, env=env, start_new_session=True)
    try:
        out, err = proc.communicate(timeout=timeout)
    except subprocess.TimeoutExpired:
        os.killpg(proc.pid, signal.SIGKILL)
        out, err = proc.communicate()
        out = (out or "") + f"\nTIMEOUT {timeout}s: killed\n"
    class R:
        pass
    r = R()
    r.stdout, r.stderr, r.returncode = out, err, proc.returncode
    return r


def run_legs(s, tag_suffix, env_extra, legs, addr):
    """One ny_run invocation for a single record."""
    out = NY / f"p2{s}-run-{tag_suffix}.jsonl"
    env = dict(os.environ)
    for k in list(env):
        if k.startswith("NY_C_") or k.startswith("NY_RS_") or \
                k in ("RUSTC_BOOTSTRAP", "NY_SUFFIX"):
            del env[k]
    env["NY_DAEMON"] = str(DAEMON)
    env["NY_SUFFIX"] = f"-p2{s}-{tag_suffix}"
    env.update(env_extra)
    p = run_capped([str(PY), str(TOOLS / "ny_run.py"),
                    "--sel", str(sel_path(s)), "--out", str(out),
                    "--legs", ",".join(legs), "--only", addr], env)
    (NY / f"p2{s}-run-{tag_suffix}.log").write_text(
        (p.stdout or "")[-8000:] + "\nSTDERR\n" + (p.stderr or "")[-2000:])
    return out


def cap_map(addr, tag):
    p = NY / "cap" / f"{addr[2:]}_{tag}.json"
    if not p.exists():
        return None
    out = {}
    for e in json.loads(p.read_text()):
        if e["o_insns"] is not None and e["c_insns"] is not None:
            out[e["key"]] = e
    return out


def run_lz(addr, env_extra):
    """fn_diff_test for one record under the given recipe env.
    Returns (verdict, detail_dict)."""
    outp = NY / f"p2bcd-lz-{addr[2:]}.json"
    env = dict(os.environ)
    for k in list(env):
        if k.startswith("NY_C_") or k.startswith("NY_RS_") or \
                k == "RUSTC_BOOTSTRAP":
            del env[k]
    env["AE2RUN_BIN"] = str(DAEMON)
    env.update(env_extra)
    p = run_capped([str(PY), str(TOOLS / "fn_diff_test.py"), addr,
                    "--out", str(outp)], env)
    if not outp.exists():
        return "UNTESTABLE", {"reason": "fn_diff produced no output: " +
                              (p.stderr or p.stdout or "")[-300:]}
    res = json.loads(outp.read_text())["results"][0]
    return res["verdict"], res


def process_record(s, rec, byt, st):
    addr = rec["address"]
    notes = []
    # byte status per recipe: True=changed, False=identical, None=unknown
    changed = {}
    for rn in RECIPES:
        r = byt[rn].get(addr)
        if r is None or r.get("status") != "done":
            changed[rn] = None
            notes.append(f"bytes-{rn}: {r.get('status') if r else 'missing'}")
        else:
            changed[rn] = not r["identical"]
    if addr == SPECIAL:
        mark = any(v for v in changed.values())
        return {"address": addr, "orig_insns": "unmeasured",
                "c_before": "unmeasured", "c_after": "unmeasured",
                "c_recipe": "byte-check-only", "c_gate": "n/a",
                "c_lz": "n/a",
                "rs_before": "unmeasured", "rs_after": "unmeasured",
                "rs_recipe": "byte-check-only", "rs_gate": "n/a",
                "rs_lz": "n/a",
                "notes": ("special: byte-check only; " +
                          ("candidate recipe changes bytes -> "
                           "unmeasured-recipe-changed" if mark else
                           "no recipe changes bytes"))}
    # decide runs
    any_changed = any(changed.values())
    runs = {}  # tag -> ny_run row
    if not any_changed:
        run_legs(s, "base", {}, ["c-before", "rs-before"], addr)
        runs["base"] = read_jsonl(NY / f"p2{s}-run-base.jsonl").get(addr)
    else:
        for run_tag, want in (("A", ("c-o2", "rs-o3")),
                              ("B", ("c-o3", "rs-json"))):
            env, legs = {}, ["c-before", "rs-before"]
            for rn in want:
                if changed[rn]:
                    env.update(RECIPES[rn])
                    legs.append("c-after" if rn.startswith("c")
                                else "rs-after")
            if len(legs) > 2:
                run_legs(s, run_tag, env, legs, addr)
                runs[run_tag] = read_jsonl(
                    NY / f"p2{s}-run-{run_tag}.jsonl").get(addr)
    # caps over unified intersection
    tags = {"base-cb": f"cb-p2{s}-base", "base-rb": f"rb-p2{s}-base",
            "A-cb": f"cb-p2{s}-A", "A-ca": f"ca-p2{s}-A",
            "A-rb": f"rb-p2{s}-A", "A-ra": f"ra-p2{s}-A",
            "B-cb": f"cb-p2{s}-B", "B-ca": f"ca-p2{s}-B",
            "B-rb": f"rb-p2{s}-B", "B-ra": f"ra-p2{s}-B"}
    caps = {k: cap_map(addr, t) for k, t in tags.items()}
    caps = {k: v for k, v in caps.items() if v}
    keys = None
    for m in caps.values():
        keys = set(m) if keys is None else keys & set(m)
    keys = sorted(keys or [])

    def total(capkey):
        if capkey not in caps or not keys:
            return None
        return sum(caps[capkey][k]["c_insns"] for k in keys)

    orig = None
    if caps and keys:
        ref = next(iter(caps.values()))
        orig = sum(ref[k]["o_insns"] for k in keys)
    before = {}
    for lang, pre in (("c", "cb"), ("rs", "rb")):
        v = None
        for run_tag in ("base", "A", "B"):
            v = total(f"{run_tag}-{pre}")
            if v is not None:
                break
        before[lang] = v
    # per-recipe gate + after counts
    cand = {}  # (lang, recipe) -> {insns, keep, reasons}
    for lang in ("c", "rs"):
        for rn in LANG_RECIPES[lang]:
            if not changed[rn]:
                continue
            run_tag = RUN_OF[rn]
            row = runs.get(run_tag)
            after_key = f"{run_tag}-{'ca' if lang == 'c' else 'ra'}"
            insns = total(after_key)
            if row is None or row.get("status") != "done" or \
                    "drv" not in row or insns is None:
                cand[(lang, rn)] = {"insns": None, "keep": False,
                                    "reasons": ["run unavailable"]}
                continue
            keep, why = nyr.gate(row["drv"][f"{lang}_after"],
                                 row["drv"]["c_before"],
                                 row["drv"].get(f"{lang}_before"))
            cand[(lang, rn)] = {"insns": insns, "keep": keep,
                                "reasons": why}
    # choose per language
    chosen = {}  # lang -> (recipe_name or None, status)
    for lang in ("c", "rs"):
        if not any(changed[rn] for rn in LANG_RECIPES[lang]):
            chosen[lang] = (None, "recipe-noop")
            continue
        ok = [(rn, cand[(lang, rn)]) for rn in LANG_RECIPES[lang]
              if cand.get((lang, rn), {}).get("keep")]
        if not ok:
            chosen[lang] = (None, "recipe-rejected")
            rs_ = "; ".join(
                f"{rn}: {', '.join(cand[(lang, rn)]['reasons'])}"
                for rn in LANG_RECIPES[lang] if (lang, rn) in cand)
            notes.append(f"{lang} rejected: {rs_}")
            continue
        pref = {r: i for i, r in enumerate(TIE_PREF[lang])}
        ok.sort(key=lambda x: (x[1]["insns"], pref[x[0]]))
        chosen[lang] = (ok[0][0], "keep")
    # LZ for chosen changed recipes
    lz = {"c": "n/a", "rs": "n/a"}
    need_lz = [lang for lang in ("c", "rs") if chosen[lang][0]]
    if need_lz:
        env = {}
        for lang in need_lz:
            env.update(RECIPES[chosen[lang][0]])
        verdict, detail = run_lz(addr, env)
        if verdict == "IDENTICAL":
            for lang in need_lz:
                lz[lang] = "IDENTICAL"
        elif verdict == "UNTESTABLE":
            for lang in need_lz:
                lz[lang] = ("LZ-untestable: " +
                            detail.get("reason", "unknown"))
        elif verdict == "DIVERGENT":
            div_c = div_rs = False
            for dc in detail.get("divergent_cases", []):
                if dc.get("c_status") != "pass" and \
                        dc.get("r_status") == "pass":
                    div_c = True
                if dc.get("r_status") != "pass" and \
                        dc.get("c_status") == "pass":
                    div_rs = True
            divmap = {"c": div_c, "rs": div_rs}
            for lang in list(need_lz):
                if not divmap[lang]:
                    lz[lang] = "IDENTICAL"
                    continue
                # reject divergent recipe, try fallback
                bad = chosen[lang][0]
                notes.append(f"{lang} LZ DIVERGENT under {bad}")
                alt = [rn for rn in LANG_RECIPES[lang]
                       if rn != bad and cand.get((lang, rn), {})
                       .get("keep")]
                if alt:
                    chosen[lang] = (alt[0], "keep")
                    env2 = {}
                    for l2 in ("c", "rs"):
                        if chosen[l2][0]:
                            env2.update(RECIPES[chosen[l2][0]])
                    v2, d2 = run_lz(addr, env2)
                    if v2 == "IDENTICAL":
                        lz[lang] = "IDENTICAL"
                    elif v2 == "UNTESTABLE":
                        lz[lang] = ("LZ-untestable: " +
                                    d2.get("reason", "unknown"))
                    else:
                        chosen[lang] = (None, "recipe-rejected")
                        lz[lang] = "DIVERGENT"
                        notes.append(
                            f"{lang} fallback {alt[0]} also LZ-failed "
                            f"({v2})")
                else:
                    chosen[lang] = (None, "recipe-rejected")
                    lz[lang] = "DIVERGENT"
        else:
            for lang in need_lz:
                lz[lang] = f"LZ-untestable: verdict {verdict}"
    row = {"address": addr,
           "orig_insns": orig if orig is not None else "unmeasured"}
    for lang in ("c", "rs"):
        rn, status = chosen[lang]
        b = before[lang]
        row[f"{lang}_before"] = b if b is not None else "unmeasured"
        if status == "keep" and rn:
            row[f"{lang}_after"] = cand[(lang, rn)]["insns"]
            row[f"{lang}_recipe"] = rn.split("-", 1)[1]
            row[f"{lang}_gate"] = "keep"
        elif status == "recipe-noop":
            row[f"{lang}_after"] = row[f"{lang}_before"]
            row[f"{lang}_recipe"] = "recipe-noop"
            row[f"{lang}_gate"] = "recipe-noop"
        else:
            row[f"{lang}_after"] = row[f"{lang}_before"]
            row[f"{lang}_recipe"] = "recipe-rejected"
            row[f"{lang}_gate"] = "recipe-rejected"
        row[f"{lang}_lz"] = lz[lang]
    for run_tag, r in runs.items():
        if r and r.get("status") != "done":
            notes.append(f"run {run_tag}: {r.get('status')} "
                         f"{r.get('error', r.get('validation'))}")
    row["notes"] = "; ".join(notes)
    return row


def cmd_bytes(s):
    for lang, rn in [("rs", "rs-o3"), ("rs", "rs-json"),
                     ("c", "c-o2"), ("c", "c-o3")]:
        t0 = time.time()
        f = byte_filter(s, lang, rn)
        rows = read_jsonl(f)
        done = sum(1 for r in rows.values() if r.get("status") == "done")
        err = sum(1 for r in rows.values() if r.get("status") == "error")
        print(f"{s} {lang} {rn}: done={done} err={err} "
              f"{time.time()-t0:.0f}s", flush=True)


def cmd_process(s, start=0, end=None):
    sel = load_sel(s)
    byt = {}
    for rn in RECIPES:
        lang = rn.split("-")[0]
        byt[rn] = read_jsonl(NY / f"p2{s}-bytes-{lang}-{rn}.jsonl")
    st = load_state(s)
    end = len(sel) if end is None else end
    for rec in sel[start:end]:
        addr = rec["address"]
        if addr in st["done"]:
            continue
        t0 = time.time()
        try:
            row = process_record(s, rec, byt, st)
        except Exception as e:
            row = {"address": addr, "orig_insns": "unmeasured",
                   "c_before": "unmeasured", "c_after": "unmeasured",
                   "c_recipe": "error", "c_gate": "error", "c_lz": "n/a",
                   "rs_before": "unmeasured", "rs_after": "unmeasured",
                   "rs_recipe": "error", "rs_gate": "error",
                   "rs_lz": "n/a",
                   "notes": f"process error: {type(e).__name__}: {e}"[:400]}
        if addr in TAGS:
            row["notes"] = (row["notes"] + "; " if row["notes"]
                            else "") + TAGS[addr]
        with ROWS.open("a") as f:
            f.write(json.dumps(row) + "\n")
        st["done"][addr] = row
        save_state(s, st)
        print(f"{s} {addr} orig={row['orig_insns']} "
              f"c={row['c_before']}->{row['c_after']}({row['c_recipe']}) "
              f"rs={row['rs_before']}->{row['rs_after']}"
              f"({row['rs_recipe']}) {time.time()-t0:.0f}s", flush=True)
    print(f"{s} PROCESS-DONE {start}:{end}", flush=True)


if __name__ == "__main__":
    cmd = sys.argv[1]
    if cmd == "bytes":
        cmd_bytes(sys.argv[2])
    elif cmd == "changed":
        s = sys.argv[2]
        for lang, rn in [("rs", "rs-o3"), ("rs", "rs-json"),
                         ("c", "c-o2"), ("c", "c-o3")]:
            rows = read_jsonl(NY / f"p2{s}-bytes-{lang}-{rn}.jsonl")
            ch = [a for a, r in rows.items()
                  if r.get("status") == "done" and not r["identical"]]
            er = [a for a, r in rows.items() if r.get("status") != "done"]
            print(f"{rn}: changed={len(ch)} errors={len(er)}")
            if er:
                print("  ERR", ",".join(er))
    elif cmd == "process":
        s = sys.argv[2]
        start = int(sys.argv[3]) if len(sys.argv) > 3 else 0
        end = int(sys.argv[4]) if len(sys.argv) > 4 else None
        cmd_process(s, start, end)
