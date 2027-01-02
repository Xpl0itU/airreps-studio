#!/usr/bin/env python3
"""PR-P1-W2B census: every record whose fn_diff leg in this
campaign ran under a NY_C_OPT differing from fn_diff's declared
recipe for the record (snapshot-6 c_recipe o2/o3 -> NY_C_OPT
-O2/-O3 vs declared build from fn_diff_test.resolve_record:
ledger 'chain recipe' else gcc13@-Os). Re-run each affected
leg under the FIXED instrument (oa_fn_diff / blob_fn_diff now
pop NY_C_OPT/NY_C_EXTRA), same candidate form, cave and recipe
env as the original leg. Accounts: p1w2b/census/<camp>-<tag>.json
Usage: census.py <shard k>/<n>   (legs sorted, k = idx % n)"""
import csv, json, os, re, subprocess, sys, time
from pathlib import Path

DECOMP = Path.home() / "workspace/airreps/oz-wt/decomp"
OZ = DECOMP / "cwork/oz"
OUT = OZ / "p3b2s/p1w2b/census"
OUT.mkdir(parents=True, exist_ok=True)
PY = str(Path.home() / "workspace/airreps/decomp-tools/venv/bin/python")
led = json.load(open(DECOMP / "ledger.json"))
snap = {r["address"]: r for r in csv.DictReader(
    open(DECOMP / "cwork/nb-benchmarks-snapshot6.csv"))}


def declared(addr):
    cc = (led.get(addr) or {}).get("c_conversion") or {}
    m = re.search(r"chain recipe ([A-Za-z0-9]+@[A-Za-z0-9-]+)",
                  cc.get("proof", ""))
    return m.group(1) if m else "gcc13@-Os"


def affected(addr):
    s = snap[addr]
    ny = "-" + s["c_recipe"].upper() if s["c_recipe"] in ("o2", "o3") else None
    return bool(ny and ny != declared(addr).split("@")[1]), ny


def legs():
    out = []
    # rec190: gate-form oa_fn_diff at recovery caves
    for f in sorted((OZ / "p3b2s").glob("rec190-*.json")):
        a = json.load(open(f))
        addr = a["addr"]
        ok, ny = affected(addr)
        if ok:
            out.append({"camp": "rec190", "addr": addr, "cave": a["cave"],
                        "env": a.get("recipe_env") or {}, "ny": ny,
                        "declared": declared(addr),
                        "old_verdict": (a.get("fndiff") or {}).get("verdict"),
                        "old_joint": (a.get("fndiff") or {}).get("joint_fail_ab"),
                        "form": "oa_fn_diff gate-form"})
    # regate_build: blob-form blob_fn_diff at build link
    for f in sorted((OZ / "p3b2s").glob("regate-*.json")):
        a = json.load(open(f))
        addr = a["addr"]
        camp = "regate_build_rust" if f.name.startswith("regate-rust-") \
            else "regate_build"
        ok, ny = affected(addr)
        if ok:
            out.append({"camp": camp, "addr": addr, "cave": a["link"],
                        "env": a.get("recipe_env") or {}, "ny": ny,
                        "declared": declared(addr),
                        "old_verdict": (a.get("fndiff") or {}).get("verdict"),
                        "old_joint": (a.get("fndiff") or {}).get("joint_fail_ab"),
                        "form": "blob_fn_diff build-form",
                        "blob": str(OZ / "p3b2s/blobs" / f"{addr[2:]}.bin")})
    # p3incb: gate-form oa_fn_diff at ext caves (28 records;
    # account-control 0834615c excluded: control, not population)
    for f in sorted((OZ / "p3incb").glob("account-*.json")):
        a = json.load(open(f))
        addr = a.get("addr")
        if not addr:
            continue
        ok, ny = affected(addr)
        if ok:
            out.append({"camp": "p3incb", "addr": addr, "cave": a["cave"],
                        "env": a.get("recipe_env") or {}, "ny": ny,
                        "declared": declared(addr),
                        "old_verdict": (a.get("fndiff") or {}).get("verdict"),
                        "old_joint": (a.get("fndiff") or {}).get("joint_fail_ab"),
                        "form": "oa_fn_diff gate-form"})
    return out


def run_leg(leg):
    tag = leg["addr"][2:]
    if leg["camp"].startswith("regate_build"):
        cmd = [PY, "cwork/oz/p3b2s/blob_fn_diff.py", leg["addr"], leg["cave"],
               leg["blob"], "--corpora", "a,b,c",
               "--out", str(OUT / f"{leg['camp']}-{tag}.json")]
    else:
        cmd = [PY, "cwork/tools/oa_fn_diff.py", leg["addr"], leg["cave"],
               "--corpora", "a,b,c",
               "--out", str(OUT / f"{leg['camp']}-{tag}.json")]
    e = dict(os.environ)
    # PR-P1-W5a re-point: was pop AE2RUN_BIN (managed path); now pin the
    # production binary directly, same as the gate drivers (W4 pattern).
    e["AE2RUN_BIN"] = "/home/hatch/workspace/airreps/oz-wt/decomp/tools/ae2run/target-v2/release/ae2run"
    e["AE2RUN_HOST_OFF"] = "1"
    e.pop("AE2RUN_DAEMON", None)
    e.update(leg["env"])
    t0 = time.time()
    with open(OUT / f"{leg['camp']}-{tag}.log", "w") as lf:
        try:
            r = subprocess.run(cmd, cwd=DECOMP, env=e, stdout=lf,
                               stderr=subprocess.STDOUT, timeout=1200)
            rc, to = r.returncode, False
        except subprocess.TimeoutExpired:
            rc, to = -1, True
    acc = dict(leg)
    acc["secs"] = round(time.time() - t0, 1)
    acc["rc"] = rc
    acc["timeout"] = to
    try:
        rep = json.load(open(OUT / f"{leg['camp']}-{tag}.json"))["results"][0]
        jf = sum((rep["corpora"].get(k) or {}).get("joint_fail", 0)
                 for k in ("a", "b"))
        acc["new_verdict"] = rep["verdict"]
        acc["new_comparable"] = rep["comparable_total"]
        acc["new_divergent"] = len(rep.get("divergent_cases") or [])
        acc["new_joint"] = jf
        acc["divergent_cases"] = rep.get("divergent_cases")
    except Exception as ex:
        acc["error"] = str(ex)
    acc["flip"] = bool(acc.get("new_verdict")
                       and acc["new_verdict"] != leg["old_verdict"])
    json.dump(acc, open(OUT / f"acc-{leg['camp']}-{tag}.json", "w"), indent=1)
    return acc


def main():
    k, n = (int(x) for x in sys.argv[1].split("/"))
    all_legs = legs()
    mine = [l for i, l in enumerate(all_legs) if i % n == k]
    print(f"shard {k}/{n}: {len(mine)} of {len(all_legs)} legs", flush=True)
    for leg in mine:
        tag = leg["addr"][2:]
        if (OUT / f"acc-{leg['camp']}-{tag}.json").exists():
            print("skip", leg["camp"], leg["addr"], flush=True)
            continue
        acc = run_leg(leg)
        print(leg["camp"], leg["addr"], leg["old_verdict"], "->",
              acc.get("new_verdict"), "flip" if acc["flip"] else "",
              flush=True)


if __name__ == "__main__":
    main()
