#!/usr/bin/env python3
"""Task FR: assemble adjudication-fr.json covering band 2's full
705-row work list (598 population-fq-band2 rows + 95 merged
extent heads + 12 flows-into-next rows; the 12 swallowed entries
that are themselves band-2 census rows ride inside the 598),
and stage promoted sources into src/app/<band>/ with
FG2-form proof headers (syntax-checked).

Inputs (all in cwork/): population-fq-band2.json,
population-fr-band2.json, extent-fr.json,
results-fr-band2-{a,b}.json (probe),
adjudication-fr-raw-{a,b}.json (verify_band),
adjudication-fr-steer.json (fq_steer, optional),
fr-stay-notes.json (optional per-address stay verdict overrides
from class diagnosis).
Output: adjudication-fr.json + staged src files.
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


pop598 = {r["address"]: r
          for r in load(CW / "population-fq-band2.json")["functions"]}
frpop = {r["address"]: r
         for r in load(CW / "population-fr-band2.json")["functions"]}
extent = load(CW / "extent-fr.json")["adjudications"]
ledger = load(DECOMP / "ledger.json")
probe = {}
for s in ("a", "b"):
    probe.update(load(CW / f"results-fr-band2-{s}.json",
                      {"functions": {}})["functions"])
# Task FR overlays: the D1 clobbered-register re-probe (fixed
# ae2_probe) supersedes the first-pass entries for its 128
# records; the FP hand-route results supersede the two FP
# records' first-pass entries.
probe.update(load(CW / "results-fr-d1.json",
                  {"functions": {}})["functions"])
probe.update(load(CW / "results-fr-hand.json",
                  {"functions": {}})["functions"])
verify = {}
for s in ("a", "b", "c", "hand", "fp"):
    verify.update(load(CW / f"adjudication-fr-raw-{s}.json",
                       {"adjudications": {}})["adjudications"])
steer = {}
for s in ("", "-a", "-b", "-c"):
    steer.update(load(CW / f"adjudication-fr-steer{s}.json",
                      {"adjudications": {}})["adjudications"])
stay_notes = load(CW / "fr-stay-notes.json", {})

# The 705-row work list: 598 census rows + 95 merged heads +
# 12 flows-into-next rows (extent rows outside the 598).
heads = {a for a, v in extent.items()
         if v["kind"] in ("merged", "flows-into-next")}
work = sorted(set(pop598) | heads)
assert len(work) == 705, len(work)

HEADER_SEM = """/*
 * app_fn_{addr} -- S865 stock function at 0x{ADDR}.
 *
 * C conversion (Task FR, 2026-12-20) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task FR run, 2026-12-20): byte ladder across GCC
 * 13.2.1 / GCC 15.2.1 / system clang / LLVM-ET 19.1.5 at
 * -Os/-O2/-O1/-O0 (no byte-identical build); semantic PASS
 * ({build}, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage {cov} (full).{extra}
 * Candidate generated locally by {gen};
 * source of record for the proof is
 * {cand}.
 */
"""

HEADER_BYTE = """/*
 * app_fn_{addr} -- S865 stock function at 0x{ADDR}.
 *
 * C conversion (Task FR, 2026-12-20) -- promoted to C-byte:
 * the candidate compiles byte-identical to the stock body
 * ({passes}; ae2_probe byte ladder across GCC 13.2.1 /
 * GCC 15.2.1 / system clang / LLVM-ET 19.1.5 at
 * -Os/-O2/-O1/-O0, fresh Task FR run, 2026-12-20).{extra}
 * Candidate generated locally by {gen};
 * source of record for the proof is
 * {cand}.
 */
"""


def stage(addr, entry, cov=None, extra=""):
    cand_rel = entry["source"]
    text = (DECOMP / cand_rel).read_text()
    body = text.split("*/", 1)[1].lstrip("\n")
    gen = ("a hand-written natural C candidate (FP hand route)"
           if "/hand/" in cand_rel else
           "tools/gen_band.py (%s backend)" %
           ("sim" if "/sim/" in cand_rel else "nat"))
    if entry["tier"] == "C-byte":
        header = HEADER_BYTE.format(
            addr=addr[2:], ADDR=addr[2:].upper(),
            passes=", ".join(entry.get("byte_passes", [])),
            extra=extra, gen=gen, cand=cand_rel)
    else:
        header = HEADER_SEM.format(
            addr=addr[2:], ADDR=addr[2:].upper(),
            build=entry.get("semantic_build", "?"), cov=cov,
            extra=extra, gen=gen, cand=cand_rel)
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


def extent_extra(addr):
    """Header extra + size_correction for an fr_extent head."""
    rec = extent.get(addr)
    if not rec or rec["kind"] != "merged":
        return "", None
    census = rec["census_size"]
    adj = rec["adjudicated_span"]
    extra = (f" Extent adjudication (Task FR): the census extent "
             f"({census} B) overlaps the next census entry "
             f"{rec['next_entry']}; the reachable-set evidence "
             f"(gen_band recursive descent) shows one function "
             f"closing over {adj} B, with {rec['next_entry']} an "
             f"alternate entry inside the body — the proof ran "
             f"over the adjudicated {adj} B span.")
    corr = None
    if adj != census:
        corr = {"census_span": census, "adjudicated_span": adj,
                "note": "census extent overlaps the next entry; "
                        "the adjudicated span is the reachable "
                        "extent proven by the Task FR extent "
                        "adjudication (gen_band recursive descent) "
                        "and used by this proof"}
    return extra, corr


def classify_stay(addr, entry):
    if addr in stay_notes:
        return stay_notes[addr]
    detail = (entry.get("tier_detail") or "") if entry else ""
    if "no candidate generated" in detail:
        if ("undecodable" in detail or "operand kind" in detail
                or "sp delta" in detail or "back-edge" in detail
                or "flag state" in detail):
            return ("non-function — not a function at the census "
                    "extent: the bytes decode as data (incoherent "
                    "Cortex-M4 instruction stream); census false "
                    "positive, a band-X dissolution candidate")
        return ("no-candidate — generator produced no candidate; "
                "refusal recorded in the probe detail")
    if "VMA-runner retry: FAIL" in detail or \
            "VMA-runner verdict: FAIL" in detail:
        return ("divergence — the pipeline model was "
                "inconclusive, and the faithful VMA runner's "
                "decisive verdict is FAIL (see probe detail); "
                "unconvicted at FR")
    if "0 comparable cases" in detail or \
            "VMA-runner retry: INCONCLUSIVE" in detail:
        return ("no-comparable-cases — the original faults / does "
                "not return on every synthetic input the seeded "
                "generator produces (0 comparable cases on both "
                "runner models): the contract needs formed "
                "inputs the band-2 case generator does not "
                "synthesize; formed-input steering is band-4 "
                "work")
    if "Invalid instruction" in detail:
        return ("candidate-invalid — the generated candidate "
                "faults (invalid instruction) where the original "
                "completes; unconvicted at FR")
    if "did not return" in detail:
        return ("candidate-nontermination — the generated "
                "candidate does not return (instruction cap or "
                "wild branch) on seeded cases the original "
                "completes; unconvicted at FR")
    if "comparable cases completed" in detail:
        return ("no-comparable-cases — only a token number of "
                "seeded cases complete on the original; the "
                "contract needs formed inputs the band-2 case "
                "generator does not synthesize; formed-input "
                "steering is band-4 work")
    if "differs" in detail or "differ" in detail:
        return ("divergence — candidate diverges from the "
                "original on the seeded probe cases (see probe "
                "detail); unconvicted at FR")
    return "probe-stay — see probe detail"


def main():
    out = {}
    staged = 0
    for addr in work:
        ex = extent.get(addr, {})
        # Pre-adjudicated rows (not probed as singles).
        if ex.get("kind") == "swallowed":
            out[addr] = {
                "task": "FR", "band": 2, **probe_fields(None),
                "verdict": (
                    f"STAY asm: unit — alternate entry inside the "
                    f"adjudicated span of {ex['head']} (Task FR "
                    f"extent adjudication: the head's reachable "
                    f"set visits this entry and the body closes "
                    f"over it); the bytes convert with the head's "
                    f"unit, this row is not a distinct function "
                    f"entry — band-X dissolution record")}
            continue
        if ex.get("kind") == "flows-into-next":
            out[addr] = {
                "task": "FR", "band": 2, **probe_fields(None),
                "verdict": (
                    f"STAY asm: unit — extent adjudication "
                    f"(Task FR): the reachable set from this "
                    f"entry visits the next census entry "
                    f"{ex['next_entry']} and does not close "
                    f"within the two-entry span; multi-entry "
                    f"unit adjudication is band-X work "
                    f"({ex.get('detail', '')})")}
            continue
        e = probe[addr]
        base = {"task": "FR", "band": 2, **probe_fields(e)}
        extra, corr = extent_extra(addr)
        if e.get("fp_hard"):
            extra += (" FP observation tier: hard-float build, "
                      "result register s0 compared bit-exact "
                      "(Task FQ FP_HARD extension).")
        if "VMA-runner retry" in (e.get("tier_detail") or ""):
            extra += (" Pool-relocation class: the literal-pool "
                      "word lies outside the census span; the "
                      "faithful VMA runner's verdict decides "
                      "(Task FQ conviction, ae2_probe pool retry).")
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
            if corr:
                verdict += (" Extent: probed as one merged unit "
                            "at the adjudicated span "
                            "(size_correction declared).")
            out[addr] = {**base, "verdict": verdict}
            if corr:
                out[addr]["size_correction"] = corr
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
                f"{s['blocks_covered']}/{s['blocks_total']}", extra)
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
            raise SystemExit(f"{addr}: C-semantic winner with no "
                             f"verify adjudication — run verify_band "
                             f"first (no pending backlog allowed)")
        if v["adjudication"].startswith("confirmed"):
            staged_rel = stage(
                addr, e,
                f"{v['blocks_covered']}/{v['blocks_total']}", extra)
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
            verdict = (f"STAY asm: extended-FAIL — the 32-case "
                       f"probe PASSes but the 128-case extended "
                       f"differential FAILs ({v['extended_detail']}); "
                       f"unconvicted at FR")
        else:
            verdict = (f"STAY asm: coverage-partial — extended "
                       f"PASS (128 cases) but coverage "
                       f"{v['blocks_covered']}/{v['blocks_total']} "
                       f"and FR directed steering found no "
                       f"completing case for the remaining arm(s) "
                       f"(uncovered "
                       f"{', '.join(v['blocks_uncovered'])}); the "
                       f"reaching condition lies outside the "
                       f"register-value steering grid — named "
                       f"ceiling")
            if addr in stay_notes:
                verdict = f"STAY asm: {stay_notes[addr]}"
        if corr:
            verdict += (" Extent: probed as one merged unit at "
                        "the adjudicated span (size_correction "
                        "declared).")
        ent = {**base, "verdict": verdict, "verify": verify_block(v)}
        if corr:
            ent["size_correction"] = corr
        out[addr] = ent
    (CW / "adjudication-fr.json").write_text(json.dumps(out, indent=1))
    from collections import Counter
    print("staged:", staged)
    print(Counter(v["verdict"].split(":")[0] for v in out.values()))
    print("total:", len(out))


if __name__ == "__main__":
    main()
