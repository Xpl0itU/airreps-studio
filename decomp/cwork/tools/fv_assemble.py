#!/usr/bin/env python3
"""Task FV: assemble adjudication-fv.json covering the 3,048
Ghidra-confirmed band-4 rows, and stage promoted sources into
src/app/<band>/ with FG2-form proof headers naming the winning
candidate source (gen_band or ghidra).

Inputs (all in cwork/): population-fv-band4.json,
fv/results-fv-probe.json (dual-source probe),
adjudication-fv-raw.json (verify_band),
adjudication-fv-steer.json (fq_steer, optional),
fv-stay-notes.json (optional per-address stay verdict
overrides from class diagnosis).
Output: adjudication-fv.json + staged src files.
Mirrors fs_assemble.py's adjudication flow.
"""
import json
import subprocess
from pathlib import Path

HERE = Path(__file__).resolve().parent
CW = HERE.parent
DECOMP = CW.parent
GCC = (DECOMP.parent.parent / "decomp-tools" /
       "arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi" /
       "bin" / "arm-none-eabi-gcc")


def load(p, default=None):
    p = Path(p)
    return json.loads(p.read_text()) if p.exists() else default


pop = {r["address"]: r for r in
       load(CW / "population-fv-band4.json")["functions"]}
work = sorted(pop)
probe = load(CW / "fv/results-fv-probe.json")["functions"]
verify = load(CW / "adjudication-fv-raw.json",
              {"adjudications": {}})["adjudications"]
steer = load(CW / "adjudication-fv-steer.json",
             {"adjudications": {}})["adjudications"]
stay_notes = load(CW / "fv-stay-notes.json", {})

HEADER_SEM = """/*
 * app_fn_{addr} -- S865 stock function at 0x{ADDR}.
 *
 * C conversion (Task FV, 2026-12-20) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task FV run, 2026-12-20): byte ladder across GCC
 * 13.2.1 / GCC 15.2.1 / system clang / LLVM-ET 19.1.5 at
 * -Os/-O2/-O1/-O0 (no byte-identical build); semantic PASS
 * ({build}, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage {cov} (full).{extra}
 * Winning candidate source: {won} — {gen};
 * source of record for the proof is
 * {cand}.
 */
"""

HEADER_BYTE = """/*
 * app_fn_{addr} -- S865 stock function at 0x{ADDR}.
 *
 * C conversion (Task FV, 2026-12-20) -- promoted to C-byte:
 * the candidate compiles byte-identical to the stock body
 * ({passes}; ae2_probe byte ladder across GCC 13.2.1 /
 * GCC 15.2.1 / system clang / LLVM-ET 19.1.5 at
 * -Os/-O2/-O1/-O0, fresh Task FV run, 2026-12-20).{extra}
 * Winning candidate source: {won} — {gen};
 * source of record for the proof is
 * {cand}.
 */
"""

GEN_TEXT = {
    "gen_band": "tools/gen_band.py (%s backend)",
    "ghidra": "Ghidra 11.4.2 decompiler output, mechanically "
              "adapted by tools/fv_adapt.py (FU adapter spec: "
              "FUN_ -> census symbol / ext_ callees, undefinedN "
              "typedefs, DAT_ pool words as memory reads)",
}


def stage(addr, entry, cov=None, extra=""):
    cand_rel = entry["source"]
    text = (DECOMP / cand_rel).read_text()
    body = text.split("*/", 1)[1].lstrip("\n")
    won = entry.get("won_by") or "gen_band"
    if won == "ghidra":
        gen = GEN_TEXT["ghidra"]
    else:
        gen = GEN_TEXT["gen_band"] % (
            "sim" if "/sim/" in cand_rel else "nat")
    if entry["tier"] == "C-byte":
        header = HEADER_BYTE.format(
            addr=addr[2:], ADDR=addr[2:].upper(),
            passes=", ".join(entry.get("byte_passes", [])),
            extra=extra, won=won, gen=gen, cand=cand_rel)
    else:
        header = HEADER_SEM.format(
            addr=addr[2:], ADDR=addr[2:].upper(),
            build=entry.get("semantic_build", "?"), cov=cov,
            extra=extra, won=won, gen=gen, cand=cand_rel)
    band = addr[2:6]
    out_dir = DECOMP / "src" / "app" / band
    out_dir.mkdir(parents=True, exist_ok=True)
    out_path = out_dir / f"app_fn_{addr[2:]}.c"
    out_path.write_text(header + body)
    flags = ["-mcpu=cortex-m4", "-mthumb", "-fsyntax-only",
             "-mfloat-abi=hard" if entry.get("fp_hard")
             else "-mfloat-abi=soft"]
    r = subprocess.run([str(GCC), *flags, str(out_path)],
                       capture_output=True, text=True)
    if r.returncode != 0:
        raise SystemExit(f"syntax check failed for {addr}:\n"
                         f"{r.stderr[:400]}")
    return f"src/app/{band}/app_fn_{addr[2:]}.c"


def probe_fields(e):
    if e is None:
        return {"probe_tier": None, "probe_source": None,
                "probe_semantic_build": None, "probe_detail": None}
    return {"probe_tier": e["tier"],
            "probe_source": e.get("source"),
            "probe_semantic_build": e.get("semantic_build"),
            "probe_detail": e.get("tier_detail")}


def verify_block(v):
    return {"extended_verdict": v["extended_verdict"],
            "extended_detail": v["extended_detail"],
            "blocks_total": v["blocks_total"],
            "blocks_covered": v["blocks_covered"],
            "blocks_uncovered": v["blocks_uncovered"],
            "coverage_cases_completed":
            v["coverage_cases_completed"]}


def verdict_class(detail):
    d = detail or ""
    if "no candidate generated" in d:
        return "no-candidate"
    if "no compilable candidate" in d or "compilation" in d:
        return "compile-fail"
    if "probe error" in d:
        return "probe-error"
    if "probe-timeout" in d:
        return "probe-timeout"
    if "0 comparable cases" in d or "INCONCLUSIVE" in d:
        return "no-comparable/inconclusive"
    if "FAIL" in d:
        return "divergence-FAIL"
    if "PASS" in d:
        return "PASS"
    return "other"


def dual_note(e):
    """Cheap same/different failure note for stays."""
    srcs = e.get("sources") or {}
    g = srcs.get("gen_band") or {}
    h = srcs.get("ghidra") or {}
    if g.get("tier") in (None, "none") or h.get("tier") in (None, "none"):
        return ""
    cg = verdict_class(g.get("tier_detail"))
    ch = verdict_class(h.get("tier_detail"))
    if cg == ch:
        return (f" Dual-source: both sources failed the same way "
                f"({cg}).")
    return (f" Dual-source: the sources failed differently — "
            f"gen_band {cg}, ghidra {ch}.")


def classify_stay(addr, entry):
    if addr in stay_notes:
        return stay_notes[addr]
    detail = (entry.get("tier_detail") or "") if entry else ""
    base = None
    if "probe-timeout" in detail:
        base = ("probe-timeout — the dual-source probe did not "
                "finish on the per-record retry (cap-bound "
                "execution, not candidate size); unconvicted "
                "either way")
    elif "no candidate generated" in detail or \
            detail == "no candidate from either source":
        base = ("no-candidate — neither source produced a "
                "candidate (see per-source detail in the probe "
                "record)")
    elif "no compilable candidate" in detail:
        base = ("candidate-invalid — no candidate from either "
                "source compiled to bytes for the semantic check "
                "(see probe detail)")
    elif "VMA-runner retry: FAIL" in detail or \
            "VMA-runner verdict: FAIL" in detail:
        base = ("divergence — the pipeline model was "
                "inconclusive, and the faithful VMA runner's "
                "decisive verdict is FAIL (see probe detail); "
                "unconvicted at FV")
    elif "0 comparable cases" in detail or \
            "VMA-runner retry: INCONCLUSIVE" in detail:
        base = ("no-comparable-cases — the original faults / "
                "does not return on the synthetic inputs the "
                "seeded generator produces: the contract needs "
                "formed inputs (the FT population's class); "
                "unconvicted at FV")
    elif "Invalid instruction" in detail:
        base = ("candidate-invalid — the winning candidate "
                "faults (invalid instruction) where the "
                "original completes; unconvicted at FV")
    elif "did not return" in detail:
        base = ("candidate-nontermination — the winning "
                "candidate does not return (instruction cap "
                "or wild branch) on seeded cases the original "
                "completes; unconvicted at FV")
    elif "differs" in detail or "differ" in detail:
        base = ("divergence — candidate diverges from the "
                "original on the seeded probe cases (see "
                "probe detail); unconvicted at FV")
    else:
        base = "probe-stay — see probe detail"
    return base + dual_note(entry)


def main():
    out = {}
    staged = 0
    for addr in work:
        e = probe[addr]
        base = {"task": "FV", "band": 4, **probe_fields(e),
                "won_by": e.get("won_by"),
                "source_tiers": {
                    k: (v or {}).get("tier")
                    for k, v in (e.get("sources") or {}).items()}}
        extra = ""
        corr = None
        if e.get("extent_extended"):
            corr = {"census_span": e.get("ledger_size"),
                    "adjudicated_span": e["size"],
                    "note": "gen_band span extension (TBH case "
                            "target past the census extent, "
                            "inside the gap to the next entry); "
                            "the proof ran over the adjudicated "
                            "span"}
            extra += (" Extent: gen_band extended the census "
                      "span for a TBH case target (size "
                      "correction declared).")
        if e.get("fp_hard"):
            extra += (" FP observation tier: hard-float build, "
                      "result register s0 compared bit-exact "
                      "(Task FQ FP_HARD extension).")
        if e["tier"] == "C-byte":
            staged_rel = stage(addr, e, extra=extra)
            staged += 1
            ent = {**base,
                   "verdict": f"PROMOTE C-byte: {e['tier_detail']}",
                   "source": staged_rel}
            if corr:
                ent["size_correction"] = corr
            out[addr] = ent
            continue
        if e["tier"] != "C-semantic":
            verdict = f"STAY asm: {classify_stay(addr, e)}"
            ent = {**base, "verdict": verdict}
            if corr:
                ent["size_correction"] = corr
            out[addr] = ent
            continue
        # C-semantic: verify / steer decide.
        s = steer.get(addr)
        v = verify.get(addr)
        if s and s["adjudication"].startswith("confirmed"):
            extra += (" Steering: directed cases covered the "
                      "blocks the standard sweep missed; every "
                      "steered case strict-compared equal.")
            staged_rel = stage(
                addr, e,
                f"{s['blocks_covered']}/{s['blocks_total']}",
                extra)
            staged += 1
            ent = {**base,
                   "verdict": f"PROMOTE C-semantic: "
                              f"{s['adjudication']}",
                   "source": staged_rel, "verify": verify_block(s)}
            ent["verify"]["steered_blocks"] = s["steered_blocks"]
            if corr:
                ent["size_correction"] = corr
            out[addr] = ent
            continue
        if v is None:
            raise SystemExit(
                f"{addr}: C-semantic winner with no verify "
                f"adjudication — run verify_band first (no "
                f"pending backlog allowed)")
        if v["adjudication"].startswith("confirmed"):
            staged_rel = stage(
                addr, e,
                f"{v['blocks_covered']}/{v['blocks_total']}",
                extra)
            staged += 1
            ent = {**base,
                   "verdict": f"PROMOTE C-semantic: "
                              f"{v['adjudication']}",
                   "source": staged_rel, "verify": verify_block(v)}
            if corr:
                ent["size_correction"] = corr
            out[addr] = ent
            continue
        # Downgraded by verify.
        if v["extended_verdict"] != "PASS":
            verdict = (f"STAY asm: extended-{v['extended_verdict']}"
                       f" — the 32-case probe PASSes but the "
                       f"128-case extended differential does not "
                       f"confirm ({v['extended_detail']}); "
                       f"unconvicted at FV")
        else:
            verdict = (f"STAY asm: coverage-partial — extended "
                       f"PASS (128 cases) but coverage "
                       f"{v['blocks_covered']}/{v['blocks_total']} "
                       f"and FV directed steering found no "
                       f"completing case for the remaining arm(s) "
                       f"(uncovered "
                       f"{', '.join(v['blocks_uncovered'])}); "
                       f"the reaching condition lies outside "
                       f"the register-value steering grid — "
                       f"named ceiling")
            if addr in stay_notes:
                verdict = f"STAY asm: {stay_notes[addr]}"
        ent = {**base, "verdict": verdict,
               "verify": verify_block(v)}
        if corr:
            ent["size_correction"] = corr
        out[addr] = ent
    (CW / "adjudication-fv.json").write_text(json.dumps(out, indent=1))
    from collections import Counter
    print("staged:", staged)
    print(Counter(v["verdict"].split(":")[0] for v in out.values()))
    print("total:", len(out))


if __name__ == "__main__":
    main()
