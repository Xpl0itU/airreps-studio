#!/usr/bin/env python3
"""gi_ab — Task GI A/B regression sweep: a spread of
already-promoted records (FZ/FX/FY/GC/GE/GH payloads)
re-adjudicated through gi_formed with GI_EXT off vs on,
the loop configuration otherwise identical (depth 12,
budget 48). Discipline (FZ's pattern): steering only
adds cases —

  * the non-joint case statuses must be identical
    off vs on;
  * the record must promote under BOTH configurations
    (full coverage, zero failures) on its original case
    set;
  * any joint-case failure under either configuration
    is reported as a divergence lead, never silently
    re-judged.

Checkpointed into gi-ab.json. Run with the decomp-tools
venv python; TMPDIR must be the workspace.
"""
import json
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import fw_readjudicate as fwr  # noqa: E402
import gi_formed  # noqa: E402
import gi_run  # noqa: E402

ft = gi_formed.ft
CW = DECOMP / "cwork"
OUT = CW / "gi-ab.json"


def sample(n_per=8):
    led = json.loads((DECOMP / "ledger.json").read_text())
    out = {}
    for task in ("fz", "fx", "fy", "gc", "ge", "gh"):
        p = CW / f"adjudication-{task}.json"
        if not p.exists():
            continue
        ad = json.loads(p.read_text())
        ad = ad.get("adjudications", ad)
        prom = sorted(
            a for a, e in ad.items()
            if "PROMOTE" in (e.get("verdict") or "")
            and a in led
            and e.get("probe_source")
            and e.get("probe_semantic_build"))
        step = max(1, len(prom) // n_per)
        for a in prom[::step][:n_per]:
            out[a] = {"probe_source": ad[a]["probe_source"],
                      "probe_semantic_build":
                          ad[a]["probe_semantic_build"],
                      "from": task}
    return out


def verdict_of(res):
    return gi_run.verdict_of(res)


def main():
    smp = sample()
    done = {}
    if OUT.exists():
        done = json.loads(OUT.read_text())
    img = ft.IMAGE.read_bytes()
    led = json.loads((DECOMP / "ledger.json").read_text())
    todo = [a for a in sorted(smp) if a not in done]
    print(f"A/B sample: {len(smp)} records, {len(todo)} to run",
          flush=True)
    for n, addr_s in enumerate(todo, 1):
        prior = smp[addr_s]
        size = led[addr_s]["size"]
        sc = prior.get("size_correction")
        if sc:
            size = sc.get("adjudicated_span") or size
        runs = {}
        for ext in (False, True):
            ft.GI_EXT = ext
            t0 = time.time()
            res = gi_formed.adjudicate_sized(
                addr_s, prior, img, fwr.MD, size)
            runs[ext] = {
                "verdict": verdict_of(res),
                "comparable": res["comparable"],
                "fail_detail": res["fail_detail"],
                "blocks_total": res["blocks_total"],
                "blocks_covered": res["blocks_covered"],
                "cases": {c["case"]: c["status"]
                          for c in res["cases"]},
                "joint_fails": [
                    c["case"] for c in res["cases"]
                    if c.get("joint") and c["status"] == "fail"],
                "secs": round(time.time() - t0, 1),
            }
        off, on = runs[False], runs[True]
        nonjoint_off = {k: v for k, v in off["cases"].items()
                        if not k.startswith("joint@")}
        nonjoint_on = {k: v for k, v in on["cases"].items()
                       if not k.startswith("joint@")}
        entry = {"address": addr_s, "from": prior["from"],
                 "off": off, "on": on,
                 "nonjoint_identical":
                     nonjoint_off == nonjoint_on,
                 "both_promote":
                     off["verdict"] == on["verdict"] ==
                     "C-semantic",
                 "violations": []}
        if not entry["nonjoint_identical"]:
            entry["violations"].append(
                "non-joint case statuses differ off vs on")
        if not entry["both_promote"]:
            entry["violations"].append(
                f"verdicts off={off['verdict']} "
                f"on={on['verdict']}")
        if off["joint_fails"] or on["joint_fails"]:
            entry["violations"].append(
                f"joint fails off={off['joint_fails']} "
                f"on={on['joint_fails']}")
        done[addr_s] = entry
        OUT.write_text(json.dumps(done, indent=1))
        print(f"[{n}/{len(todo)}] {addr_s} "
              f"off={off['verdict']} on={on['verdict']} "
              f"violations={len(entry['violations'])}",
              flush=True)
    bad = {a: e for a, e in done.items() if e["violations"]}
    print(f"A/B done: {len(done)} records, "
          f"{len(bad)} with violations", flush=True)


if __name__ == "__main__":
    main()
