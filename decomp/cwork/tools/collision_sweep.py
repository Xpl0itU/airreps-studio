#!/usr/bin/env python3
"""Task EB: regression sweep for the callee/window
collision fix (verify_dz.run_unit now computes each
record's external call targets and the Unicorn runners
abstract them even inside the run window).

Static pass over every promoted record (ledger
c_conversion form C-byte / C-semantic): regenerate the
candidate at the record's span, compute the external
callee set from the original decode, and find the
collision subset (callees in [addr+span, addr+len(cand))).
Only records with a non-empty collision subset can change
verdict under the fix; those are re-run on the standard
corpus in the production configuration (ITSTATE guard +
callees, the record's registered environment model /
relativization / cap / lo where the programme has them).
The DY precedent: no promoted verdict may change.
Resumable; full table in adjudication-eb-collision.json.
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
vdn = vdz.vdn
ae2 = vdz.ae2
gdp = vdz.gdp
import cprobe  # noqa: E402
import gen_band  # noqa: E402
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, \
    CS_MODE_MCLASS  # noqa: E402

LEDGER = json.loads((DECOMP / "ledger.json").read_text())
OUT = DECOMP / "cwork" / "adjudication-eb-collision.json"
IMG = vdz.IMG


def ext_callees(addr, span, lo):
    code = IMG[addr - cprobe.FLASH_OF_RAW0:
               addr - cprobe.FLASH_OF_RAW0 + span]
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    fn = gen_band.Func(addr, span, md, lo=lo)
    slo = lo if lo is not None else addr
    return frozenset(
        (i.operands[0].imm & ~1)
        for i in fn.insns.values()
        if i.mnemonic.replace(".w", "") in ("bl", "blx")
        and i.operands and i.operands[0].type == 2
        and not (slo <= (i.operands[0].imm & ~1) < addr + span))


def main():
    results = {}
    if OUT.exists():
        results = json.loads(OUT.read_text())
    todo = []
    for key, rec in sorted(LEDGER.items()):
        conv = rec.get("c_conversion") or {}
        if not (conv.get("form") or "").startswith("C-"):
            continue
        if key in results:
            continue
        todo.append(key)
    print(f"promoted to scan: {len(todo)}", flush=True)
    flips = []
    for key in todo:
        addr = int(key, 16)
        rec = LEDGER[key]
        span = vdz.SPAN.get(key, rec["size"])
        lo = vdz.LO.get(key)
        entry = {}
        try:
            gdp.gen(addr, span, lo=lo)
            cand = vdn.build_cand(
                f"func_{addr:08x}",
                f"cwork/dp/func_{addr:08x}__{addr:08x}.c",
                addr, span, False)
        except Exception as e:  # generator-unsupported etc.
            entry = {"error": f"{type(e).__name__}: {e}"}
            results[key] = entry
            OUT.write_text(json.dumps(results, indent=1))
            continue
        if cand is None:
            results[key] = {"error": "build_cand None"}
            OUT.write_text(json.dumps(results, indent=1))
            continue
        callees = ext_callees(addr, span, lo)
        coll = sorted(t for t in callees
                      if addr + span <= t < addr + len(cand))
        entry["cand_len"] = len(cand)
        entry["window_callees"] = [f"0x{t:08x}" for t in coll]
        if coll:
            orig = IMG[addr - cprobe.FLASH_OF_RAW0:
                       addr - cprobe.FLASH_OF_RAW0 + span]
            verdict, detail = ae2.semantic_check_vma(
                orig, cand, addr, cases=128, returns_value=True,
                cap=vdz.STD_CAPS.get(key, 40000), lo=lo,
                relativize_frame=key in vdz.RELATIVIZE,
                call_model=vdz.ENV_MODEL.get(key),
                env_advance=vdz.ENV_ADVANCE.get(key),
                callees=callees)
            entry["verdict"] = verdict
            entry["detail"] = detail[:200]
            if verdict != "PASS":
                flips.append(key)
            print(f"{key}: collision {[hex(t) for t in coll]}"
                  f" -> {verdict}", flush=True)
        results[key] = entry
        OUT.write_text(json.dumps(results, indent=1))
    print("NON-PASS after fix:", flips, flush=True)


if __name__ == "__main__":
    main()
