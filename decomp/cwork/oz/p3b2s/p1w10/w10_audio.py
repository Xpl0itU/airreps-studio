#!/usr/bin/env python3
"""PR-P1-W8 leg 8: NC audio census (135) against packaged v9,
span-correct packaged fn_diff (the leg PC Phase 4 owed).
Candidate = exact packaged bytes sliced at the record's CORRECT
span: in-span records at their build change_set span (entry),
relocated records at their cave_span (cave). NOT census size
(OY's truncation manufactured 10 false divergences, PC P4).
Instrument: blob_fn_diff (production daemon, pin asserted,
control 0x0834615c IDENTICAL 97 first). Records whose packaged
bytes equal stock are identical-bytes (no run). Non-placed
differing records get a containment check vs the change set.
Resumable: per-record accounts audio-<tag>.json, skip-done."""
import hashlib, json, sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
P3 = HERE.parent
DECOMP = P3.parent.parent.parent
OUT = HERE
sys.path.insert(0, str(P3 / "p1w7"))
from regate_w7 import run, recipe_env  # noqa: E402

pin = hashlib.md5(Path(
    "/home/hatch/workspace/airreps/oz-wt/decomp/tools/ae2run/"
    "target-v2/release/ae2run").read_bytes()).hexdigest()
assert pin == "e906c9c621c55534af184225483eb8ea", pin
PY = "/home/hatch/workspace/airreps/decomp-tools/venv/bin/python"
BASE = 0x81CA000
seg = (P3 / "segment-w9.bin").read_bytes()
stock = (Path("/home/hatch/workspace/airreps/ov-wt/decomp/cwork/ov/"
              "runs/stock/segment.bin").read_bytes())
census = json.loads((Path("/home/hatch/workspace/airreps/ov-wt/decomp/"
                          "cwork/nc/nc-audio-census.json")).read_text())
placed = json.loads((P3 / "placed-w9.json").read_text())
report = json.loads((P3 / "report-w9.json").read_text())
inspan = {e["addr"].lower() for e in placed["in_span"]}
reloc = {e["addr"].lower(): e for e in placed["relocated"]}
chg_span = {}
declared = []
for e in report["change_set"]:
    k = "0x%08x" % int(e["addr"], 16)
    declared.append((int(e["addr"], 16), int(e["addr"], 16) + e["span"]))
    if e["class"] == "source-rust":
        chg_span[k] = max(chg_span.get(k, 0), e["span"])

cf = OUT / "w10-control-audio.json"
if not cf.exists():
    env, _b = recipe_env("0x0834615c")
    run([PY, "cwork/tools/fn_diff_test.py", "0x0834615c",
         "--corpora", "a,b,c", "--out", str(cf)], env,
        OUT / "w10-control-audio.log")
rep = json.load(open(cf))["results"][0]
assert rep["verdict"] == "IDENTICAL" and rep["comparable_total"] == 97, rep
print("control IDENTICAL 97", flush=True)

(OUT / "ablobs").mkdir(exist_ok=True)
summary = {}
for key, row in sorted(census.items()):
    if row.get("verdict") != "AUDIO":
        continue
    a = int(key, 16)
    size = row["size"]
    tag = key[2:]
    accf = OUT / f"audio-{tag}.json"
    if accf.exists():
        summary[key] = json.load(open(accf))
        continue
    orig = stock[a - BASE: a - BASE + size]
    cand = seg[a - BASE: a - BASE + size]
    acc = {"addr": key, "class": row.get("class"), "census_size": size}
    if orig == cand:
        acc["verdict"] = "identical-bytes"
    elif key.lower() in reloc:
        e = reloc[key.lower()]
        cave = int(e["cave"], 16)
        blob = seg[cave - BASE: cave - BASE + e["cave_span"]]
        bf = OUT / "ablobs" / f"{tag}.bin"
        bf.write_bytes(blob)
        acc.update({"route": "relocated", "cave": e["cave"],
                    "span_used": e["cave_span"]})
        env, _b = recipe_env(key.lower())
        rc, secs, to = run([PY, "cwork/oz/p3b2s/blob_fn_diff.py", key,
                            e["cave"], str(bf), "--corpora", "a,b,c",
                            "--out", str(OUT / f"afndiff-{tag}.json")],
                           env, OUT / f"afndiff-{tag}.log")
        acc["fndiff_rc"] = rc
        try:
            r = json.load(open(OUT / f"afndiff-{tag}.json"))["results"][0]
            jf = sum((r["corpora"].get(k) or {}).get("joint_fail", 0)
                     for k in ("a", "b"))
            acc["fndiff"] = {"verdict": r["verdict"],
                             "comparable_total": r["comparable_total"],
                             "divergent_cases": r.get("divergent_cases"),
                             "joint_fail_ab": jf}
            acc["verdict"] = ("IDENTICAL" if r["verdict"] == "IDENTICAL"
                              and jf == 0 else "DIVERGENT")
        except Exception as ex:
            acc["verdict"] = "ERROR"
            acc["error"] = str(ex)
    elif key.lower() in inspan:
        span = chg_span[key.lower()]
        blob = seg[a - BASE: a - BASE + span]
        bf = OUT / "ablobs" / f"{tag}.bin"
        bf.write_bytes(blob)
        acc.update({"route": "in-span", "span_used": span})
        env, _b = recipe_env(key.lower())
        rc, secs, to = run([PY, "cwork/oz/p3b2s/blob_fn_diff.py", key,
                            key, str(bf), "--corpora", "a,b,c",
                            "--out", str(OUT / f"afndiff-{tag}.json")],
                           env, OUT / f"afndiff-{tag}.log")
        acc["fndiff_rc"] = rc
        try:
            r = json.load(open(OUT / f"afndiff-{tag}.json"))["results"][0]
            jf = sum((r["corpora"].get(k) or {}).get("joint_fail", 0)
                     for k in ("a", "b"))
            acc["fndiff"] = {"verdict": r["verdict"],
                             "comparable_total": r["comparable_total"],
                             "divergent_cases": r.get("divergent_cases"),
                             "joint_fail_ab": jf}
            acc["verdict"] = ("IDENTICAL" if r["verdict"] == "IDENTICAL"
                              and jf == 0 else "DIVERGENT")
        except Exception as ex:
            acc["verdict"] = "ERROR"
            acc["error"] = str(ex)
    else:
        # differing, not placed: containment of every diff byte
        idx = [i for i in range(size) if orig[i] != cand[i]]
        outside = [i for i in idx
                   if not any(s0 <= a + i < e0 for s0, e0 in declared)]
        acc.update({"route": "not-placed", "diff_bytes": len(idx),
                    "diff_bytes_outside_change_set": len(outside)})
        acc["verdict"] = ("attributed-contained" if not outside
                          else "DIVERGENT-unattributed")
    accf.write_text(json.dumps(acc, indent=1))
    summary[key] = acc
    print(key, acc["verdict"], flush=True)
(OUT / "w10-audio-summary.json").write_text(json.dumps(summary, indent=1))
from collections import Counter
print(Counter(v["verdict"] for v in summary.values()), flush=True)
print("DONE", flush=True)
