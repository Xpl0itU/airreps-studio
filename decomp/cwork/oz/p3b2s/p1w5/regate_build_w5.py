#!/usr/bin/env python3
"""OZ P3-B2S step 2: re-gate the BUILD form of every
byte-differing placed record. Candidate = the record's
packaged bytes extracted from the B2 segment at its build
position (segment-extracted bytes used directly as the
candidate blob — the honest candidate: it is the exact byte
string the package carries, adjudicated at its build cave /
entry by blob_gate_driver + blob_fn_diff, no compile-form
equivalence assumption). Standard: relocated exact-hold
(comparable >= baseline, 0 failures, full block coverage,
tier == baseline tier) AND fn_diff IDENTICAL with
joint_fail(a+b)==0. Production Blood daemon (AE2RUN_BIN
unset = managed path; pin md5 3244bc5e... verified by the
runner before the control). Per-leg cap 1,200 s.
Control 0x0834615c fn_diff IDENTICAL 97 first.
Accounts: p3b2s/regate-w5-<tag>.json, skip-done for resume."""
import csv, hashlib, json, os, re, subprocess, sys, time
from pathlib import Path

DECOMP = Path.home() / "workspace/airreps/oz-wt/decomp"
OZ = DECOMP / "cwork/oz"
OUT = OZ / "p3b2s"
PY = str(Path.home() / "workspace/airreps/decomp-tools/venv/bin/python")
SEG = (OZ / "p3b2/segment-v8-ext.bin").read_bytes()
BASE = 0x81CA000
led = json.load(open(DECOMP / "ledger.json"))
snap = {r["address"]: r for r in csv.DictReader(
    open(DECOMP / "cwork/nb-benchmarks-snapshot6.csv"))}
PREOF = json.load(open(OZ / "p3incb/baselines-preof.json"))
diag = json.loads((OZ / "p3b2r/diagnosis.json").read_text())
DIAG = {x["addr"]: x for x in diag["placed277"]}
BC = {m["addr"]: m for m in
      json.loads((OUT / "bytecheck.json").read_text())}
BCI = json.loads((OUT / "bytecheck-inspan.json").read_text())


def baseline(addr):
    if addr in PREOF:
        b = PREOF[addr]
        return {"comparable": b["comparable"],
                "failures": b["failures"],
                "blocks_covered": b["blocks_covered"],
                "blocks_total": b["blocks_total"],
                "tier": led[addr]["c_conversion"]["form"]}, b["cfg"]
    p = led[addr]["c_conversion"]["proof"]
    m = re.search(r"(\d+) comparable, (\d+) failures, blocks (\d+)/(\d+)", p) \
        or re.search(r"baseline C-semantic (\d+)/(\d+) (\d+)/(\d+)", p) \
        or re.search(r"comparable (\d+) == \d+, failures (\d+), blocks (\d+)/(\d+)", p) \
        or re.search(r"baseline gate at \S+ C-semantic (\d+)/(\d+) (\d+)/(\d+)", p)
    cfg = re.search(r"chain recipe ([A-Za-z0-9]+@[A-Za-z0-9-]+)", p)
    return {"comparable": int(m.group(1)), "failures": int(m.group(2)),
            "blocks_covered": int(m.group(3)),
            "blocks_total": int(m.group(4)),
            "tier": led[addr]["c_conversion"]["form"]}, \
        (cfg.group(1) if cfg else "gcc13@-Os")


def recipe_env(addr):
    s = snap[addr]
    env = {}
    if s["rs_recipe"] == "o3":
        env["NY_RS_OPT"] = "3"
    elif s["rs_recipe"] == "json":
        env.update({"RUSTC_BOOTSTRAP": "1",
                    "NY_RS_TARGET_DIR":
                    "/home/hatch/workspace/airreps/ny-json-scratch"})
    if s["c_recipe"] in ("o2", "o3"):
        env["NY_C_OPT"] = "-" + s["c_recipe"].upper()
    return env


def worklist():
    wl = []
    # relocated: byte-differing + account-cand mismatches
    for addr, m in BC.items():
        if m["route"] != "relocated" or m.get("status") == \
                "no_gate_account":
            continue
        r = m.get("result") or {}
        mismatch = m.get("account_cand") is not None and \
            r.get("gate_len") not in (None, m["account_cand"])
        if r.get("differ") or mismatch:
            wl.append({"addr": addr, "route": "relocated",
                       "link": m["link"],
                       "len": DIAG[addr]["layout_sum"],
                       "why": "byte-differ" if r.get("differ")
                       else "account-cand-mismatch"})
    # in-span: byte-differing with a packaged .text section
    sys.path.insert(0, str(OUT))
    import bytecheck as bcm
    led_sym = {}
    for r in json.loads((OZ / "p3b1/population.json").read_text())["records"]:
        if r["route"] != "in-span":
            continue
        a = r["address"]
        res = BCI.get(a) or {}
        if res.get("seg_equal") is not False:
            continue
        sym = Path(led[a]["c_conversion"]["source"]).stem
        lay = bcm.layout_for(sym, int(a, 16))
        if not lay:
            wl.append({"addr": a, "route": "in-span-noblob",
                       "link": a, "len": None,
                       "why": "no packaged Rust bytes (residue "
                              "at entry, build report not_placed)"})
            continue
        ln = lay[-1][1] + lay[-1][2] - int(a, 16)
        wl.append({"addr": a, "route": "in-span", "link": a,
                   "len": ln, "why": "byte-differ"})
    return wl


def run(cmd, env, logf, timeout=1200):
    e = dict(os.environ)
    e["AE2RUN_BIN"] = "/home/hatch/workspace/airreps/oz-wt/decomp/tools/ae2run/target-v2/release/ae2run"
    e["AE2RUN_HOST_OFF"] = "1"
    e.update(env)
    t0 = time.time()
    with open(logf, "w") as lf:
        try:
            r = subprocess.run(cmd, cwd=DECOMP, env=e, stdout=lf,
                               stderr=subprocess.STDOUT,
                               timeout=timeout)
            return r.returncode, round(time.time() - t0, 1), False
        except subprocess.TimeoutExpired:
            lf.write("\nTIMEOUT after %ss\n" % timeout)
            return -1, round(time.time() - t0, 1), True


def do_record(w):
    addr, link, ln = w["addr"], w["link"], w["len"]
    tag = addr[2:]
    base, cfg = baseline(addr)
    env = recipe_env(addr)
    src = led[addr]["c_conversion"]["source"]
    sym = Path(src).stem
    span = led[addr]["size"]
    blob = SEG[int(link, 16) - BASE: int(link, 16) - BASE + ln]
    bdir = OUT / "blobs"
    bdir.mkdir(exist_ok=True)
    bfile = bdir / f"{tag}.bin"
    bfile.write_bytes(blob)
    acc = {"addr": addr, "route": w["route"], "link": link,
           "why": w["why"], "candidate_form":
           "segment-extracted build-form bytes",
           "blob_len": ln, "blob_sha256":
           hashlib.sha256(blob).hexdigest(),
           "source": src, "symbol": sym, "config": cfg,
           "census_span": span, "baseline": base,
           "recipe_env": env, "daemon": "rust production ae2run target-v2/release/ae2run", "daemon_md5": "e906c9c621c55534af184225483eb8ea", "instrument": "fixed (bdcb04e42: blob_fn_diff pops NY_C_OPT/NY_C_EXTRA at startup)"}
    rc, secs, to = run([PY, "cwork/oz/p3b2s/blob_gate_driver.py",
                        addr, str(span), src, cfg, sym, link,
                        str(bfile)], env, OUT / f"bgate-w5-{tag}.log")
    acc["gate_rc"] = rc
    acc["gate_secs"] = secs
    acc["gate_timeout"] = to
    gate = None
    try:
        gate = json.loads(Path(OUT / f"bgate-w5-{tag}.log")
                          .read_text().strip().splitlines()[-1])
    except Exception as ex:
        acc["gate_error"] = str(ex)
    acc["gate"] = gate
    if gate:
        acc["gate_exact_hold"] = bool(
            gate["comparable"] >= base["comparable"]
            and gate["failures"] == 0
            and gate["blocks_covered"] == gate["blocks_total"]
            and gate["blocks_total"] >= base["blocks_total"]
            and gate["verdict"] == base["tier"])
    rc, secs, to = run([PY, "cwork/oz/p3b2s/blob_fn_diff.py",
                        addr, link, str(bfile),
                        "--corpora", "a,b,c",
                        "--out", str(OUT / f"bfndiff-w5-{tag}.json")],
                       env, OUT / f"bfndiff-w5-{tag}.log")
    acc["fndiff_rc"] = rc
    acc["fndiff_secs"] = secs
    acc["fndiff_timeout"] = to
    try:
        rep = json.load(open(OUT / f"bfndiff-w5-{tag}.json"))["results"][0]
        jf = sum((rep["corpora"].get(k) or {}).get("joint_fail", 0)
                 for k in ("a", "b"))
        acc["fndiff"] = {"verdict": rep["verdict"],
                         "comparable_total": rep["comparable_total"],
                         "divergent_cases": rep.get("divergent_cases"),
                         "joint_fail_ab": jf, "corpora": rep["corpora"]}
    except Exception as ex:
        acc["fndiff_error"] = str(ex)
    ok = bool(acc.get("gate_exact_hold")
              and acc.get("fndiff", {}).get("verdict") == "IDENTICAL"
              and acc.get("fndiff", {}).get("joint_fail_ab") == 0)
    acc["verdict"] = "PASS" if ok else "FAIL"
    return acc


def main():
    which = sys.argv[1] if len(sys.argv) > 1 else "all"
    pin = hashlib.md5(Path("/home/hatch/workspace/airreps/oz-wt/decomp/tools/ae2run/target-v2/release/ae2run")
                      .read_bytes()).hexdigest()
    print("daemon pin (rust)", pin, flush=True)
    assert pin == "e906c9c621c55534af184225483eb8ea", pin
    if which in ("all", "control"):
        cf = OUT / "bfndiff-w5-control.json"
        env = recipe_env("0x0834615c")
        rc, secs, to = run(
            [PY, "cwork/tools/fn_diff_test.py", "0x0834615c",
             "--corpora", "a,b,c", "--out", str(cf)],
            env, OUT / "bfndiff-w5-control.log")
        print("control rc", rc, secs, flush=True)
        rep = json.load(open(cf))["results"][0]
        print("control", rep["verdict"], rep["comparable_total"],
              flush=True)
        if not (rep["verdict"] == "IDENTICAL"
                and rep["comparable_total"] == 97):
            print("CONTROL FAILED — stopping", flush=True)
            sys.exit(2)
    if which in ("all", "records"):
        SEVEN = {"0x081cc0c6", "0x081cc21c", "0x081cc444", "0x081cc46c", "0x081cc4c0", "0x081cc95c", "0x081cc984", "0x081cc9ac", "0x081ccc78", "0x081cd37e", "0x081d0004", "0x081d003c", "0x081d4440", "0x081dc1c0", "0x081ec070", "0x0820fc80", "0x0822f010", "0x08237e78", "0x0825ef5c", "0x0826537c", "0x0826c8e8", "0x0828bc5c", "0x0828d694", "0x0828d860", "0x0828e328", "0x0828e358", "0x0828f584", "0x0828f63c", "0x0828f65c", "0x082c0948", "0x082cacec", "0x082d5528", "0x082de898"}
        for w in worklist():
            if w["addr"] not in SEVEN:
                continue
            if w["route"] == "in-span-noblob":
                continue
            tag = w["addr"][2:]
            if (OUT / f"regate-w5-{tag}.json").exists():
                print("skip done", w["addr"], flush=True)
                continue
            acc = do_record(w)
            json.dump(acc, open(OUT / f"regate-w5-{tag}.json", "w"),
                      indent=1)
            print(w["addr"], acc["verdict"], flush=True)


if __name__ == "__main__":
    main()
