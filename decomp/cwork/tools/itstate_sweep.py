#!/usr/bin/env python3
"""Task EA: regression sweep for the ITSTATE guard.

Re-runs the standard corpus (ae2, 128 seeded cases, cap
40000 — the same runner and candidate construction the
promotions were proven with: gen_dp generation at the
record's span, verify_dn build, the record's registered
environment model if any) for every promoted record
(ledger c_conversion form C-byte / C-semantic) whose
original span decodes with at least one IT block, with
the guard active (it rides inside ae2._run_vma /
verify_dn / verify_dp since itstate_fix landed). The DY
precedent: no promoted verdict may change. Writes the
full table to cwork/adjudication-ea-sweep.json;
resumable (records already in the file are skipped).
"""
import importlib.util
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))


def _load(name):
    spec = importlib.util.spec_from_file_location(
        name, HERE / f"{name}.py")
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


vdz = _load("verify_dz")
vdy = _load("verify_dy")
vdn = vdz.vdn
ae2 = vdz.ae2
gdp = vdz.gdp
isf = _load("itstate_fix")
import cprobe  # noqa: E402

# Task EB: the re-run must construct each record exactly as
# its promotion did. EA's first pass omitted the lo /
# std-cap / relativize registries (kept across verify_dw /
# verify_dy / verify_dz), which produced construction
# artefacts on the divider cluster (all five LO records
# FAILed at lo=None) -- those entries were purged and are
# re-run under this corrected construction.
LO_ALL = {**getattr(vdy, "LO", {}), **vdz.LO}
CAPS_ALL = {**getattr(vdy, "STD_CAPS", {}), **vdz.STD_CAPS}
REL_ALL = set(getattr(vdy, "RELATIVIZE", ())) | \
    set(getattr(vdz, "RELATIVIZE", ()))

LEDGER = json.loads((DECOMP / "ledger.json").read_text())
OUT = DECOMP / "cwork" / "adjudication-ea-sweep.json"


def main():
    results = {}
    if OUT.exists():
        results = json.loads(OUT.read_text())
    todo = []
    for key, rec in sorted(LEDGER.items()):
        conv = rec.get("c_conversion") or {}
        form = conv.get("form") or ""
        if not form.startswith("C-"):
            continue
        if key in results:
            continue
        addr = int(key, 16)
        span = vdz.SPAN.get(key, rec["size"])
        orig = vdz.IMG[addr - cprobe.FLASH_OF_RAW0:
                       addr - cprobe.FLASH_OF_RAW0 + span]
        if not isf.it_arm_addresses(orig, addr):
            results[key] = {"it": False}
            continue
        todo.append((key, addr, span, orig, conv))
    OUT.write_text(json.dumps(results, indent=1))
    print(f"IT-bearing promoted to re-run: {len(todo)}",
          flush=True)
    flips = []
    for key, addr, span, orig, conv in todo:
        lo = LO_ALL.get(key)
        gdp.gen(addr, span, lo=lo)
        cand = vdn.build_cand(
            f"func_{addr:08x}",
            f"cwork/dp/func_{addr:08x}__{addr:08x}.c",
            addr, span, False)
        if cand is None:
            results[key] = {"it": True, "verdict": "NOCAND"}
            OUT.write_text(json.dumps(results, indent=1))
            continue
        env = vdz.ENV_MODEL.get(key) or \
            getattr(vdy, "ENV_MODEL", {}).get(key)
        verdict, detail = ae2.semantic_check_vma(
            orig, cand, addr, cases=128, returns_value=True,
            cap=CAPS_ALL.get(key, 40000), lo=lo,
            relativize_frame=key in REL_ALL, call_model=env,
            env_advance=vdz.ENV_ADVANCE.get(key)
            or getattr(vdy, "ENV_ADVANCE", {}).get(key))
        was = conv.get("reason") or ""
        results[key] = {"it": True, "verdict": verdict,
                        "detail": detail[:200],
                        "was": was[:100]}
        if verdict != "PASS":
            flips.append(key)
        OUT.write_text(json.dumps(results, indent=1))
        print(f"{key}: {verdict} {detail[:70]}", flush=True)
    print("NON-PASS:", flips, flush=True)


if __name__ == "__main__":
    main()
