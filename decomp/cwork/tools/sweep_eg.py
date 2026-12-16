#!/usr/bin/env python3
"""Task EG regression sweep for two harness/generator
changes (DY/DZ precedent: no promoted verdict may change):

  1. gen_band zero-bound: candidates now zero only
     _frame[0, FRAME_PAD); the caller-memory region at
     and above FRAME_PAD keeps harness/poked content.
     Exposure (sub-sweep A): a C-semantic record whose
     generated candidate references _frame + N, N >= 1024.
     Re-run: full verify_dz.run_unit, fresh.
  2. ArrivalTracker callee abstraction (itstate_fix):
     in-window callee visits are abstracted only on call
     arrivals. Exposure (sub-sweep B): the original span
     contains a bl/blx whose target lies inside its own
     span, or an adjudication entry records
     window_callees. Re-run: the standard corpus under
     the itstate_sweep construction (candidate built
     from the generated render, or from the ledger's
     fixed source where the render does not apply).

Outputs adjudication-eg-sweep.json (A) and
adjudication-eg-sweep-b.json (B); resumable.
"""
import importlib.util
import json
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))


def _load(name):
    spec = importlib.util.spec_from_file_location(
        name, HERE / f"{name}.py")
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m


veg = _load("verify_eg")
vdz = veg.vdz
vdy = _load("verify_dy")
vdn = vdz.vdn
ae2 = vdz.ae2
gdp = vdz.gdp
import cprobe  # noqa: E402
import gen_band  # noqa: E402

LO_ALL = {**getattr(vdy, "LO", {}), **vdz.LO}
CAPS_ALL = {**getattr(vdy, "STD_CAPS", {}), **vdz.STD_CAPS}
REL_ALL = set(getattr(vdy, "RELATIVIZE", ())) | \
    set(getattr(vdz, "RELATIVIZE", ()))
for k, v in LO_ALL.items():
    vdz.LO.setdefault(k, v)
for k, v in CAPS_ALL.items():
    vdz.STD_CAPS.setdefault(k, v)
vdz.RELATIVIZE |= REL_ALL

OUT_A = DECOMP / "cwork" / "adjudication-eg-sweep.json"
OUT_B = DECOMP / "cwork" / "adjudication-eg-sweep-b.json"
POP = DECOMP / "cwork" / "sweep-eg-population.json"
LEDGER = json.loads((DECOMP / "ledger.json").read_text())
OFF_RE = re.compile(r"_frame \+ (\d+)\)")


def promoted():
    return sorted(a for a, r in LEDGER.items()
                  if ((r.get("c_conversion") or {})
                      .get("form") or "").startswith("C-"))


def prev_uncovered():
    prev = {}
    for f in sorted((DECOMP / "cwork").glob("adjudication-*.json")):
        if f.name.startswith("adjudication-eg"):
            continue
        try:
            data = json.loads(f.read_text())
        except Exception:
            continue
        for a, e in (data.items() if isinstance(data, dict)
                     else []):
            if isinstance(e, dict) and "uncovered" in e:
                prev.setdefault(a, set(e["uncovered"]))
    return prev


def window_callees_known():
    known = set()
    for f in sorted((DECOMP / "cwork").glob("adjudication-*.json")):
        if f.name.startswith("adjudication-eg-sweep"):
            continue
        try:
            data = json.loads(f.read_text())
        except Exception:
            continue
        for a, e in (data.items() if isinstance(data, dict)
                     else []):
            if isinstance(e, dict) and e.get("window_callees"):
                known.add(a)
    return known


def in_window_callee(addr, span, orig):
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB)
    for insn in md.disasm(orig, addr):
        if insn.mnemonic in ("bl", "blx") and \
                insn.op_str.startswith("#"):
            tgt = int(insn.op_str[1:], 0)
            if addr <= tgt < addr + span:
                return True
    return False


def scan():
    wc = window_callees_known()
    pop = {"A": {}, "B": {}}
    img = cprobe.IMAGE.read_bytes()
    for a in promoted():
        addr = int(a, 16)
        span = vdz.span_of(a)
        orig = img[addr - cprobe.FLASH_OF_RAW0:
                   addr - cprobe.FLASH_OF_RAW0 + span]
        form = (LEDGER[a].get("c_conversion") or {})["form"]
        if in_window_callee(addr, span, orig) or a in wc:
            pop["B"][a] = "window_callees" if a in wc else \
                "in-window-callee"
        if form.startswith("C-semantic"):
            try:
                src = gdp.gen(addr, span, lo=LO_ALL.get(a))
            except gen_band.Unsupported:
                continue
            offs = [int(x) for x in
                    OFF_RE.findall(Path(src).read_text())]
            if offs and max(offs) >= 1024:
                pop["A"][a] = f"max _frame offset {max(offs)}"
    POP.write_text(json.dumps(pop, indent=1))
    print(json.dumps({k: len(v) for k, v in pop.items()}))
    print("A:", sorted(pop["A"]))
    print("B:", sorted(pop["B"]))


def run_a():
    pop = json.loads(POP.read_text())["A"]
    prev = prev_uncovered()
    vdz.OUT = OUT_A
    done = json.loads(OUT_A.read_text()) if OUT_A.exists() else {}
    for a in sorted(pop):
        if a in done:
            continue
        entry = json.loads(json.dumps(
            vdz.run_unit(a, bespoke=True)))
        unc = set(entry.get("uncovered") or [])
        ok = entry.get("std") == "PASS" and \
            unc <= prev.get(a, set())
        for k in ("gen", "gen2", "bespoke"):
            v = entry.get(k)
            if isinstance(v, dict) and v.get("fail"):
                ok = False
        entry["sweep_unchanged"] = ok
        entry["sweep_why"] = pop[a]
        done[a] = entry
        OUT_A.write_text(json.dumps(done, indent=1))
        print(a, "UNCHANGED" if ok else "CHANGED", flush=True)
    print("A changed:", [a for a, e in done.items()
                         if not e.get("sweep_unchanged")])


def run_b():
    pop = json.loads(POP.read_text())["B"]
    done = json.loads(OUT_B.read_text()) if OUT_B.exists() else {}
    img = cprobe.IMAGE.read_bytes()
    for a in sorted(pop):
        if a in done:
            continue
        addr = int(a, 16)
        span = vdz.span_of(a)
        orig = img[addr - cprobe.FLASH_OF_RAW0:
                   addr - cprobe.FLASH_OF_RAW0 + span]
        conv = LEDGER[a].get("c_conversion") or {}
        try:
            gdp.gen(addr, span, lo=LO_ALL.get(a))
            src = f"cwork/dp/func_{addr:08x}__{addr:08x}.c"
        except gen_band.Unsupported:
            src = conv.get("source")
        cand = vdn.build_cand(f"func_{addr:08x}", src,
                              addr, span, False)
        if cand is None:
            done[a] = {"verdict": "NOCAND", "why": pop[a]}
            OUT_B.write_text(json.dumps(done, indent=1))
            print(a, "NOCAND", flush=True)
            continue
        env = vdz.ENV_MODEL.get(a) or \
            getattr(vdy, "ENV_MODEL", {}).get(a)
        verdict, detail = ae2.semantic_check_vma(
            orig, cand, addr, cases=128, returns_value=True,
            cap=CAPS_ALL.get(a, 40000), lo=LO_ALL.get(a),
            relativize_frame=a in REL_ALL, call_model=env,
            env_advance=vdz.ENV_ADVANCE.get(a)
            or getattr(vdy, "ENV_ADVANCE", {}).get(a))
        done[a] = {"verdict": verdict, "detail": detail[:200],
                   "why": pop[a]}
        OUT_B.write_text(json.dumps(done, indent=1))
        print(a, verdict, flush=True)
    print("B non-PASS:", [a for a, e in done.items()
                          if e.get("verdict") != "PASS"])


if __name__ == "__main__":
    {"scan": scan, "a": run_a, "b": run_b}[sys.argv[1]]()
