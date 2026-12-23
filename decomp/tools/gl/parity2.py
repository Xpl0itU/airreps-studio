#!/usr/bin/env python3
"""GL parity part 2: adversarial + option-path A/B checks.
- mutated candidates (both runners must FAIL identically)
- relativize_frame=True, cand_sp_shift, std_pokes option paths
Reuses parity.py's recorder + daemon. Run with venv python."""
import json
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import parity as P  # noqa: E402
import ae2_probe as ae2  # noqa: E402
import itstate_fix  # noqa: E402
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS  # noqa: E402


def run_pair(rec, orig, cand, label, **opts):
    addr = int(rec["address"], 16)
    P._pending.clear()
    P._case_outcomes.clear()
    P._cmp_regs.clear()
    rv = opts.get("returns_value", True)
    P._cmp_regs.extend(([0] if rv else []) + list(range(4, 12)))
    P._observe_s0 = False
    P._sp_shift = opts.get("cand_sp_shift", 0)
    t0 = time.perf_counter()
    verdict, detail = ae2.semantic_check_vma(orig, cand, addr, cases=128,
                                             **opts)
    py_s = time.perf_counter() - t0
    py_cases = P.reconstruct(orig, cand, rv, False)
    job = {"id": label, "orig": orig.hex(), "cand": cand.hex(),
           "addr": addr, "cases": 128, "trace": True,
           "returns_value": rv,
           "relativize_frame": opts.get("relativize_frame", False),
           "cand_sp_shift": opts.get("cand_sp_shift", 0),
           "it_arms_orig": sorted(itstate_fix.it_arm_addresses(orig, addr)),
           "it_arms_cand": sorted(itstate_fix.it_arm_addresses(cand, addr))}
    if opts.get("std_pokes"):
        job["std_pokes"] = {f"0x{a:08x}": bytes(d).hex()
                            for a, d in opts["std_pokes"].items()}
    r = daemon.job(job)
    mism = []
    if verdict != r["verdict"]:
        mism.append("verdict")
    if detail != r["detail"]:
        mism.append(f"detail: {detail!r} vs {r['detail']!r}")
    rc = r.get("cases", [])
    if len(py_cases) != len(rc):
        mism.append(f"case-count {len(py_cases)} vs {len(rc)}")
    else:
        for a, b in zip(py_cases, rc):
            for k in ("case", "outcome", "o_regs", "c_regs", "o_sp",
                      "c_sp", "mem_diff_keys"):
                if a[k] != b[k]:
                    mism.append(f"case {a['case']} field {k}")
                    break
    print(f"{label}: {verdict} vs {r['verdict']} mism={mism} "
          f"py={py_s:.1f}s rs={r['elapsed_ms']:.0f}ms", flush=True)
    return {"label": label, "py_verdict": verdict,
            "rs_verdict": r["verdict"], "mismatches": mism,
            "py_detail": detail, "rs_detail": r["detail"],
            "py_s": py_s, "rs_ms": r["elapsed_ms"]}


daemon = P.Daemon()
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
md.detail = True
sample = P.build_sample(14)
by_addr = {r["address"]: r for r in sample}
results = []

# mutations: corrupt one instruction word in the candidate copy
mut_addrs = ["0x081cb500", "0x081cba16", "0x081cb512",
             "0x081cf04e", "0x081fca60", "0x081cc8e0"]
for a in mut_addrs:
    rec = by_addr.get(a)
    if rec is None:
        continue
    orig, cand, rv, _ = P.build_cand(rec, md)
    bad = bytearray(cand)
    bad[len(bad) // 2] ^= 0xFF
    results.append(run_pair(rec, orig, bytes(bad), f"mut {a}",
                            returns_value=rv))

# relativize_frame on three records
for a in ["0x081cb500", "0x081cba16", "0x081cf29c"]:
    rec = by_addr.get(a)
    if rec is None:
        continue
    orig, cand, rv, _ = P.build_cand(rec, md)
    results.append(run_pair(rec, orig, cand, f"relframe {a}",
                            returns_value=rv, relativize_frame=True))

# cand_sp_shift on two records
for a in ["0x081cb512", "0x081cbca4"]:
    rec = by_addr.get(a)
    if rec is None:
        continue
    orig, cand, rv, _ = P.build_cand(rec, md)
    results.append(run_pair(rec, orig, cand, f"spshift {a}",
                            returns_value=rv, cand_sp_shift=8))

# std_pokes on two records (poke a word in the scratch window)
for a in ["0x081cb26c", "0x081cb2d4"]:
    rec = by_addr.get(a)
    if rec is None:
        continue
    orig, cand, rv, _ = P.build_cand(rec, md)
    results.append(run_pair(
        rec, orig, cand, f"pokes {a}", returns_value=rv,
        std_pokes={0x30000100: (0xDEADBEEF).to_bytes(4, "little")}))

(HERE / "parity2-results.json").write_text(json.dumps(results, indent=1))
bad = [r for r in results if r["mismatches"]]
print(f"parity2: {len(results)} checks, {len(bad)} mismatched")
