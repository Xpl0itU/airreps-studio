#!/usr/bin/env python3
"""PW-P1 driver: Kuna decompile -> mechanical adapt ->
fn_diff gate (gi_formed.adjudicate_sized via
fn_diff_test.adjudicate) on the production Rust daemon
(resolver default). Controls also gate the standing
candidate in the same process/session.
Usage: pw_gate.py <addr> [addr...]   (results appended to
results.jsonl next to this file; rerun-safe per address
only if --force)."""
import json, re, subprocess, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
TOOLS = DECOMP / "cwork" / "tools"
sys.path.insert(0, str(TOOLS)); sys.path.insert(0, str(DECOMP / "tools"))
KUNA = Path.home() / "workspace/tools/src/kuna-release/kuna-v1.1025-linux-x86_64/kuna"
IMAGE = Path.home() / "workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw"
BASE = 0x08122000
import adapt as AD  # noqa: E402
import fn_diff_test as fdt  # noqa: E402

sample = {r["address"]: r for r in
          json.loads((HERE / "sample.json").read_text())["records"]}
reg = fdt.registry(); led = fdt.ledger()
OUT = HERE / "results.jsonl"
done = set()
if OUT.exists():
    for ln in OUT.read_text().splitlines():
        if ln.strip():
            done.add(json.loads(ln)["address"])

def verdict(res):
    if res is None: return "UNGATED"
    comp = res.get("comparable", 0)
    if comp == 0: return "UNTESTABLE-no-comparable-cases"
    if res.get("fail_detail"): return "DIVERGENT"
    if res.get("blocks_covered", 0) >= res.get("blocks_total", 0):
        return "IDENTICAL"
    return f"PASS-coverage-partial-{res['blocks_covered']}/{res['blocks_total']}"

def gate(addr, src_rel, build):
    t0 = time.time()
    try:
        res = fdt.adjudicate(addr, led[f"0x{addr:08x}"]["size"],
                             src_rel, build)
        return {"verdict": verdict(res),
                "comparable": res.get("comparable"),
                "blocks": [res.get("blocks_covered"),
                           res.get("blocks_total")],
                "fail_detail": (res.get("fail_detail") or "")[:300],
                "gate_seconds": round(time.time() - t0, 2)}
    except Exception as e:
        msg = f"{type(e).__name__}: {e}"[:300]
        cls = "gate-error"
        if "is not an ext_" in msg or "undefined symbol" in msg:
            cls = "link-bind-fail-undefined-symbol"
        elif "error:" in msg or "Error" in msg:
            cls = "compile-fail"
        return {"verdict": f"UNTESTABLE-{cls}", "comparable": 0,
                "blocks": [0, 0], "fail_detail": msg,
                "gate_seconds": round(time.time() - t0, 2)}

for a_s in sys.argv[1:]:
    addr = int(a_s, 0)
    key = f"0x{addr:08x}"
    if key in done and "--force" not in sys.argv:
        print("SKIP done", key); continue
    meta = sample.get(key, {})
    rec_out = {"address": key, "class": meta.get("class"),
               "size": led[key]["size"],
               "standing_comparable_ledger": meta.get("standing_comparable"),
               "standing_blocks_ledger": meta.get("standing_blocks")}
    # 1. Kuna
    t0 = time.time()
    kp = subprocess.run(
        [str(KUNA), "decompile", str(IMAGE), f"{addr | 1:#x}",
         "--raw-image", "--target", "ARM:LE:32:v8:default",
         "--base", f"{BASE:#x}", "--isa", "thumb"],
        capture_output=True, text=True, timeout=900)
    rec_out["kuna_seconds"] = round(time.time() - t0, 2)
    raw = kp.stdout
    (HERE / "kuna").mkdir(exist_ok=True)
    (HERE / "kuna" / f"{addr:08x}.c").write_text(
        raw or kp.stderr)
    if kp.returncode != 0 or not raw.strip():
        rec_out["kuna_verdict"] = "UNTESTABLE-kuna-no-output"
        rec_out["kuna_error"] = (kp.stderr or "")[:300]
        with OUT.open("a") as f: f.write(json.dumps(rec_out) + "\n")
        print(key, rec_out["kuna_verdict"]); continue
    # 2. adapt
    cand, fail, notes = AD.adapt(raw, addr)
    rec_out["adapt_notes"] = notes
    if cand is None:
        rec_out["kuna_verdict"] = f"UNTESTABLE-{fail}"
        with OUT.open("a") as f: f.write(json.dumps(rec_out) + "\n")
        print(key, rec_out["kuna_verdict"]); continue
    (HERE / "cand").mkdir(exist_ok=True)
    rel = f"cwork/pw/cand/kuna_{addr:08x}.c"
    (DECOMP / rel).write_text(cand)
    # build discipline: the record's chain recipe if the
    # ledger names one, else the standing default
    rec = fdt.resolve_record(addr, reg, led)
    build = rec.get("build", "gcc13@-Os")
    # 3. gate Kuna candidate
    g = gate(addr, rel, build)
    rec_out.update({f"kuna_{k}": v for k, v in g.items()})
    rec_out["kuna_verdict"] = g["verdict"]
    # 4. controls: standing candidate, same session
    if meta.get("class") == "control":
        if rec.get("c_src"):
            gs = gate(addr, rec["c_src"], build)
            rec_out.update({f"standing_{k}": v for k, v in gs.items()})
            rec_out["standing_verdict"] = gs["verdict"]
            rec_out["standing_src"] = rec["c_src"]
        else:
            rec_out["standing_verdict"] = "UNTESTABLE-no-c-src"
    with OUT.open("a") as f: f.write(json.dumps(rec_out) + "\n")
    print(key, rec_out.get("kuna_verdict"),
          "standing:", rec_out.get("standing_verdict"), flush=True)
print("BATCH DONE")
