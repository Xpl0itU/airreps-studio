#!/usr/bin/env python3
"""JV4 Phase 3c relocated gate for assigned records (NXOA standard).
Per record: oa_gate_driver at assigned cave with the recipes-3b rs
recipe env (or standing env for standing-assigned); keep iff
relocated comparable == Phase 3a in-span comparable at that recipe,
failures == 0, blocks >= in-span, tier >= in-span (oa_gate_cmp);
blob bytes <= assigned cave_len. LZ: oa_fn_diff at cave, verdict
IDENTICAL and joint_fail (a+b) == 0 required.
Resumable progress.json in this dir."""
import json, os, subprocess, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
WT = HERE.parents[3]; DECOMP = WT/"decomp"
sys.path.insert(0, str(DECOMP/"cwork/jv4/recipes"))
import gate_run as gr  # noqa
PY = gr.PY
assign = {("0x%08x" % int(r["addr"],16)): r for r in json.loads((HERE/"assignment.json").read_text())["records"]}
recipes3b = json.loads((DECOMP/"cwork/jv4/recipes-3b.json").read_text())
prog3a = json.loads((DECOMP/"cwork/jv4/recipes/progress.json").read_text())
sel = {r["address"]: r for r in json.loads((DECOMP/"cwork/ny/pool-sel.json").read_text())}
# c_symbol fix not needed: oa_gate uses rs fields only
PROG = HERE/"gate-progress.json"
prog = json.loads(PROG.read_text()) if PROG.exists() else {}

def save():
    PROG.write_text(json.dumps(prog, indent=1))

def lz_reloc(rec, recipe, cave):
    env = gr.clean_env(gr.ENVS.get(("rs", recipe), {}))
    tmp = HERE/f"lz-{rec['address'][2:]}-rs-{recipe}.json"
    p = subprocess.run([str(PY), str(DECOMP/"cwork/tools/oa_fn_diff.py"),
                        rec["address"], cave, "--out", str(tmp)],
                       capture_output=True, text=True, cwd=WT, env=env, timeout=3600)
    res = json.loads(tmp.read_text())["results"][0]
    jf = sum(res["corpora"][c].get("joint_fail", 0) for c in ("a","b"))
    return {"verdict": res["verdict"], "joint_fail_ab": jf,
            "comparable_total": res.get("comparable_total")}

for addr, a in sorted(assign.items()):
    if a["assign"] not in ("recipe", "standing"):
        continue
    if prog.get(addr, {}).get("verdict"):
        continue
    rec = sel[addr]; cave = a["cave"]
    recipe = recipes3b[addr]["rs"] if a["assign"] == "recipe" else "standing"
    base3a = (prog3a[addr]["eval"]["rs"][recipe]["gate"] if a["assign"] == "recipe"
              else prog3a[addr]["standing_gate"]["rs"])
    st = {"assign": a["assign"], "cave": cave, "cave_len": a["cave_len"], "recipe": recipe,
          "inspan": {"comparable": base3a["comparable"], "blocks": base3a["blocks_covered"],
                     "verdict": base3a["verdict"]}}
    try:
        t0 = time.time()
        after = gr.run_oa_gate(rec, recipe, cave)
        st["gate_raw"] = {k: after.get(k) for k in ("verdict","comparable","failures","blocks_covered","blocks_total","cand_blob_bytes")}
        base = {"verdict": base3a["verdict"], "comparable": base3a["comparable"],
                "blocks_covered": base3a["blocks_covered"]}
        cmp_ = gr.oa_gate_cmp(after, base)
        if after["comparable"] != base3a["comparable"]:
            cmp_["keep"] = False; cmp_["reasons"].append(
                f"comparable {after['comparable']} != in-span {base3a['comparable']} (equality required)")
        st["gate_cmp"] = cmp_
        st["blob_ok"] = after.get("cand_blob_bytes", 10**9) <= a["cave_len"]
        if not st["blob_ok"]:
            cmp_["keep"] = False; cmp_["reasons"].append(
                f"blob {after.get('cand_blob_bytes')} > cave_len {a['cave_len']}")
        if cmp_["keep"]:
            st["lz"] = lz_reloc(rec, recipe, cave)
            if st["lz"]["verdict"] != "IDENTICAL" or st["lz"]["joint_fail_ab"] != 0:
                cmp_["keep"] = False; cmp_["reasons"].append(f"LZ {st['lz']}")
        st["verdict"] = "CLEARED" if cmp_["keep"] else "REFUSED-GATE"
        st["secs"] = round(time.time()-t0, 1)
    except Exception as e:
        st["verdict"] = "ERROR"; st["error"] = f"{type(e).__name__}: {e}"[:300]
    prog[addr] = st; save()
    print(addr, st["verdict"], st.get("gate_raw"), flush=True)
print("RELOC-GATE-DONE")
