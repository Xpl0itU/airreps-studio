#!/usr/bin/env python3
"""gh_readjudicate — Task GH re-adjudication of the 54 GE
candidate-nontermination records under the fixed machinery.

Stages (each checkpointed):
  P  probe: ae2.probe_fn (with the Task GH linked-build retry)
     over each record's GE candidate source. 0x0833fa94 is
     regenerated first under the FP_HARD declaration (its GE
     source is the soft-float render whose __aeabi libcalls
     no build here can bind); 0x082f81a0 is probed at the
     corrected 92-byte reachable span (GE adjudicated 78).
  V  verify: verify_band.py (128 cases + block coverage,
     with its own Task GH linked retry) over the probe file.
  S  steer: fq_steer.py per coverage-partial record.
  F  formed: the FT/FW/FY/FZ formed chain (ge_formed_run
     configuration) for records the std chain leaves
     no-comparable or coverage-partial.
  X  declared-model verdicts at the same bar (128 cases +
     full coverage) for records needing per-record
     declarations the std drivers do not carry:
       - 0x082355bc: Task EB callees declaration (in-span
         cluster-internal ext_ targets) + Task DY frame
         relativization;
       - the three walk records whose linked candidates
         complete only above the 40,000 cap: Task DW
         raised-cap (300,000) re-verdicts.

Usage: gh_readjudicate.py [--stage P|V|S|F|X]
Run with the decomp-tools venv python; TMPDIR must be the
workspace; PATH must carry the llvm-et toolchain bin.
"""
import argparse
import importlib.util
import json
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))
PY = sys.executable


def _load(name, fname):
    spec = importlib.util.spec_from_file_location(name, HERE / fname)
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m


def load(p, default=None):
    p = Path(p)
    return json.loads(p.read_text()) if p.exists() else default


CLS = load(CW / "gh-classify.json")
GE = load(CW / "adjudication-ge.json")
LED = load(DECOMP / "ledger.json")
PROBE_OUT = CW / "results-gh-probe.json"
VERIFY_OUT = CW / "adjudication-gh-verify-raw.json"
STEER_OUT = CW / "adjudication-gh-steer.json"
FORMED_OUT = CW / "adjudication-gh-formed-raw.json"
X_OUT = CW / "adjudication-gh-x.json"

SPAN_OVERRIDE = {"0x082f81a0": 92}
WALK = ["0x081d9b34", "0x081f6eb4", "0x08284584"]
DECLARED = {"0x082355bc": {"callees": [0x08235620, 0x082357f0],
                           "relativize_frame": True}}
FP_REC = "0x0833fa94"


def size_of(addr_s):
    if addr_s in SPAN_OVERRIDE:
        return SPAN_OVERRIDE[addr_s]
    return CLS[addr_s]["size"]


def stage_p():
    ae2 = _load("ae2_probe", "ae2_probe.py")
    gen_band = ae2.gen_band
    merged = load(PROBE_OUT, {"functions": {}})["functions"]
    # FP record: regenerate candidates with FP_HARD declared
    fp_entries = {}
    if FP_REC not in merged:
        fp_probe = _load("fp_probe", "fp_probe.py")
        from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, \
            CS_MODE_MCLASS
        md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
        md.detail = True
        pop_a = load(CW / "population-ge-a.json")["functions"]
        row = next(r for r in pop_a if r["address"] == FP_REC)
        gen_band.FP_HARD.add(int(FP_REC, 16))
        cands, err = fp_probe.gen_candidates(
            dict(row), DECOMP / "cwork/fp-band1", md)
        if err:
            print(f"{FP_REC}: regeneration failed: {err}", flush=True)
        for ent in cands:
            ent["fp_hard"] = True
            fp_entries[ent["source"]] = ent
    for addr_s in sorted(CLS):
        if addr_s in merged:
            continue
        e = GE[addr_s]
        size = size_of(addr_s)
        if addr_s == FP_REC and fp_entries:
            best = None
            for ent in fp_entries.values():
                res, _, _ = ae2.probe_fn(ent, 32)
                if best is None or \
                        {"C-byte": 3, "C-semantic": 2, "asm": 1,
                         }.get(res["tier"], 0) > \
                        {"C-byte": 3, "C-semantic": 2, "asm": 1,
                         }.get(best["tier"], 0):
                    best = res
                if best["tier"] == "C-byte":
                    break
            merged[addr_s] = best
        else:
            fn = {"address": addr_s,
                  "symbol": f"fn_{int(addr_s, 16):08x}",
                  "size": size, "leaf": True,
                  "returns_value": CLS[addr_s]["returns_value"],
                  "source": e["probe_source"],
                  "group": e.get("ge_population")}
            res, _, _ = ae2.probe_fn(fn, 32)
            merged[addr_s] = res
        PROBE_OUT.write_text(json.dumps({"functions": merged},
                                        indent=1))
        r = merged[addr_s]
        print(f"{addr_s}: {r['tier']} "
              f"({r.get('semantic_build', r.get('tier_detail', ''))})",
              flush=True)
    print(f"stage P: {len(merged)} records")


def stage_v():
    (CW / "gh-dispositions.json").write_text("{}")
    r = subprocess.run(
        [PY, str(HERE / "verify_band.py"),
         "--merged", str(PROBE_OUT), "--out", str(VERIFY_OUT),
         "--dispositions", "cwork/gh-dispositions.json"],
        cwd=DECOMP, capture_output=True, text=True)
    print(r.stdout[-1500:])
    if r.returncode != 0:
        print("verify_band stderr:", r.stderr[-800:])


def stage_s():
    probe = load(PROBE_OUT)["functions"]
    verify = load(VERIFY_OUT, {"adjudications": {}})["adjudications"]
    partials = []
    for addr_s, v in sorted(verify.items()):
        if v["extended_verdict"] == "PASS" and \
                v["blocks_uncovered"]:
            partials.append(addr_s)
    done = set(load(STEER_OUT, {"adjudications": {}})
               ["adjudications"])
    for addr_s in partials:
        if addr_s in done:
            continue
        r = subprocess.run(
            [PY, str(HERE / "fq_steer.py"), "--merged",
             str(PROBE_OUT), "--addr", addr_s,
             "--out", str(STEER_OUT)],
            cwd=DECOMP, capture_output=True, text=True)
        tail = (r.stdout.strip().splitlines() or [""])[-1]
        print(f"{addr_s}: rc={r.returncode} {tail[:140]}",
              flush=True)
        if r.returncode != 0:
            print("  stderr:", r.stderr[-300:])
    print(f"stage S: {len(partials)} coverage-partials steered")


def stage_f():
    import fw_readjudicate as fwr  # noqa: F401  (sets FW fixes)
    import gc_formed
    ft = fwr.ft
    ft.FRAME_RELATIVIZE = True
    ft.ENTRY_APSR = 0
    ft.JOINT_STEERING = True
    gc_formed.ft.BUILD_EXTRA_FLAGS = [
        "-fno-isolate-erroneous-paths-dereference",
        "-fno-delete-null-pointer-checks"]
    gc_formed.ft.PREFIX_MOD4_2 = True
    gc_formed.ft.VMA_LINK = True
    MD = fwr.MD
    img = ft.cprobe.IMAGE.read_bytes()
    probe = load(PROBE_OUT)["functions"]
    verify = load(VERIFY_OUT, {"adjudications": {}})["adjudications"]
    steer = load(STEER_OUT, {"adjudications": {}})["adjudications"]
    out = load(FORMED_OUT, {})
    for addr_s in sorted(CLS):
        if addr_s in out or addr_s in DECLARED or addr_s in WALK:
            continue
        e = probe.get(addr_s) or {}
        v = verify.get(addr_s)
        s = steer.get(addr_s)
        disp = None
        if s:
            disp = "confirmed" if s["adjudication"].startswith(
                "confirmed") else "partial"
        elif v:
            if v["adjudication"].startswith("confirmed"):
                disp = "confirmed"
            elif v["extended_verdict"] != "PASS":
                disp = "extended-fail"
            else:
                disp = "partial"
        elif e.get("tier") in ("C-semantic", "C-byte"):
            disp = "partial"
        if disp in ("confirmed",):
            continue
        if e.get("tier") == "asm" and disp is None:
            # std chain left it unproven; formed takes records
            # it could not compare or could not cover, plus
            # records whose std FAIL came through a VMA-runner
            # retry (the FY compare-environment family lives
            # there: frame-delta / entry-state artefacts the
            # formed chain's relativization cures). A plain
            # pipeline-only comparable-case FAIL is a
            # divergence, not a formed work-set member, unless
            # verify marked it extended-fail (handled above).
            if addr_s == FP_REC:
                continue
            td = e.get("tier_detail") or ""
            if "did not return" not in td and \
                    "0 comparable" not in td and \
                    "no compilable" not in td and \
                    "VMA-runner verdict: FAIL" not in td and \
                    "VMA-runner retry: FAIL" not in td:
                continue
        prior = {"probe_source": e.get("source"),
                 "probe_semantic_build": e.get("semantic_build")
                 or "gcc13@-Os"}
        size = size_of(addr_s)
        is_census = addr_s in LED
        try:
            if is_census:
                res = ft.adjudicate(addr_s, prior, img, MD)
            else:
                res = gc_formed.adjudicate_sized(
                    addr_s, prior, img, MD, size)
        except Exception as ex:
            res = {"address": addr_s,
                   "formed_error": str(ex)[:300]}
        out[addr_s] = res
        FORMED_OUT.write_text(json.dumps(out, indent=1))
        print(f"{addr_s}: formed -> "
              f"{str(res.get('verdict', res.get('formed_error')))[:120]}",
              flush=True)
    print(f"stage F: {len(out)} records")


def stage_x():
    ae2 = _load("ae2_probe", "ae2_probe.py")
    cprobe = _load("cprobe", "cprobe.py")
    ftf = _load("ft_formed", "ft_formed.py")
    vb = _load("verify_band", "verify_band.py")
    gen_band = ae2.gen_band
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, \
        CS_MODE_MCLASS
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    img = cprobe.IMAGE.read_bytes()
    cfg = dict(cprobe.COMPILERS["gcc13"])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(HERE / "ghidra_types.h")]
    out = load(X_OUT, {})
    targets = {a: dict(DECLARED.get(a, {})) for a in WALK}
    targets.update(DECLARED)
    for addr_s, decl in sorted(targets.items()):
        if addr_s in out:
            continue
        addr = int(addr_s, 16)
        size = size_of(addr_s)
        src = DECOMP / GE[addr_s]["probe_source"]
        symbol = f"fn_{addr:08x}"
        obj = cprobe.compile_obj(cfg, src, "-Os", f"ghx_{symbol}")
        cand = ftf._link_extract(cfg, obj, symbol, addr, size,
                                 f"ghx_{symbol}", addr)
        orig = img[addr - cprobe.FLASH_OF_RAW0:
                   addr - cprobe.FLASH_OF_RAW0 + size]
        cap = 300000 if addr_s in WALK else 40000
        verdict, detail = ae2.semantic_check_vma(
            orig, cand, addr, cases=128,
            returns_value=CLS[addr_s]["returns_value"], cap=cap,
            callees={int(a) for a in decl.get("callees", [])}
            or None,
            relativize_frame=bool(decl.get("relativize_frame")))
        fn = gen_band.Func(addr, size, md)
        covered, uncovered, completed = vb.block_coverage(fn, orig)
        out[addr_s] = {
            "address": addr_s, "extended_verdict": verdict,
            "extended_detail": detail,
            "blocks_total": len(fn.blocks),
            "blocks_covered": len(covered),
            "blocks_uncovered": [f"0x{b:08x}" for b in uncovered],
            "coverage_cases_completed": completed,
            "cap": cap, "declarations": decl}
        X_OUT.write_text(json.dumps(out, indent=1))
        print(f"{addr_s}: X {verdict} blocks "
              f"{len(covered)}/{len(fn.blocks)}", flush=True)
    print(f"stage X: {len(out)} records")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--stage", default="all")
    args = ap.parse_args()
    if args.stage in ("P", "all"):
        stage_p()
    if args.stage in ("V", "all"):
        stage_v()
    if args.stage in ("S", "all"):
        stage_s()
    if args.stage in ("F", "all"):
        stage_f()
    if args.stage in ("X", "all"):
        stage_x()


if __name__ == "__main__":
    main()
