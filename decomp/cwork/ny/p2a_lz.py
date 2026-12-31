#!/usr/bin/env python3
"""LZ fn_diff runner for shard A: per (record, language,
chosen recipe) run fn_diff_test.py with only that
language's recipe env; attribute the verdict per language
from the divergent cases' c_status/r_status. Resumable:
p2a-lz.json updated per run."""
import json
import os
import subprocess
from pathlib import Path

WT = Path.home() / "workspace/airreps/ny-p2a-wt"
NY = WT / "decomp/cwork/ny"
PY = Path.home() / "workspace/airreps/decomp-tools/venv/bin/python3"
DAEMON = "/home/hatch/workspace/airreps/ny-p2a-daemon/ae2run"
ENVS = {
    ("c", "o2"): {"NY_C_OPT": "-O2"},
    ("c", "o3"): {"NY_C_OPT": "-O3"},
    ("rs", "o3"): {"NY_RS_OPT": "3"},
    ("rs", "json"): {"RUSTC_BOOTSTRAP": "1",
                     "NY_RS_TARGET_DIR":
                     "/home/hatch/workspace/airreps/ny-json-scratch"},
}


def verdict_for(res, lang):
    if res["verdict"] == "UNTESTABLE":
        return "LZ-untestable: " + res.get("reason", "?")
    if res.get("comparable_total", 0) == 0:
        return "LZ-untestable: no comparable case in any corpus"
    if res["verdict"] == "IDENTICAL":
        return "IDENTICAL"
    # DIVERGENT: attribute by side
    key = "c_status" if lang == "c" else "r_status"
    other = "r_status" if lang == "c" else "c_status"
    mine = [d for d in res.get("divergent_cases", [])
            if d.get(key) != "pass" and d.get(other) == "pass"]
    if mine:
        return f"DIVERGENT ({len(mine)} case(s), e.g. {mine[0].get('case')})"
    return "IDENTICAL"


def main():
    work = json.loads((NY / "p2a-lz-work.json").read_text())
    out_p = NY / "p2a-lz.json"
    out = json.loads(out_p.read_text()) if out_p.exists() else {}
    for addr, lang, recipe in work:
        if out.get(addr, {}).get(lang):
            continue
        env = dict(os.environ)
        for k in list(env):
            if k.startswith("NY_C_") or k.startswith("NY_RS_") or \
                    k == "RUSTC_BOOTSTRAP":
                del env[k]
        env.update(ENVS[(lang, recipe)])
        env["AE2RUN_BIN"] = DAEMON
        tmp = NY / "p2a-lz-one.json"
        p = subprocess.run(
            [str(PY), str(WT / "decomp/cwork/tools/fn_diff_test.py"),
             addr, "--out", str(tmp)],
            capture_output=True, text=True, cwd=WT, env=env)
        try:
            res = json.loads(tmp.read_text())["results"][0]
            v = verdict_for(res, lang)
        except Exception as e:
            v = f"LZ-untestable: fn_diff run failed ({e})"
        out.setdefault(addr, {})[lang] = v
        out_p.write_text(json.dumps(out, indent=1))
        print(addr, lang, recipe, "->", v, flush=True)
    print("LZ-DONE", flush=True)


if __name__ == "__main__":
    main()
