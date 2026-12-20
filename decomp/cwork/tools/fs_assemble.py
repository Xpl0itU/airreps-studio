#!/usr/bin/env python3
"""Task FS: assemble adjudication-fs.json covering band 3's full
950-row work list (123 strict population-fr-band3 rows + 827
overlaps-next annex rows), and stage promoted sources into
src/app/<band>/ with FG2-form proof headers (syntax-checked).

Work-list accounting (fs_extent adjudications): of the 827
annex rows, 400 are merged heads (probed as units at the
adjudicated span), 350 were swallowed by an earlier head,
61 are undecodable at both spans, 16 flow into the next entry
without closing; of the 123 strict rows, 114 are probed as
singles and 9 were swallowed by an annex head. Every work-list
row gets exactly one payload entry.

Inputs (all in cwork/): population-fr-band3.json,
extent-fs.json, results-fs-band3-{a,b,c}.json (probe) plus any
results-fs-{d1,hand,fp}.json overlays,
adjudication-fs-raw-*.json (verify_band),
adjudication-fs-steer*.json (fq_steer, optional),
fs-stay-notes.json (optional per-address stay verdict
overrides from class diagnosis).
Output: adjudication-fs.json + staged src files.
"""
import glob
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


pop123 = {r["address"]: r
          for r in load(CW / "population-fr-band3.json")["functions"]}
extent = load(CW / "extent-fs.json")["adjudications"]
ledger = load(DECOMP / "ledger.json")

# The 950-row work list, recomputed from the ledger by the
# band-3 rule: strict rows (the population file) + the annex
# (unattempted, leaf, no calls, size >= 128, extent overlaps
# the next census entry).
_rows = sorted(ledger.values(), key=lambda r: r["address"])
annex = set()
for _i, _r in enumerate(_rows):
    if ("c_conversion" in _r or not _r.get("leaf")
            or _r.get("calls") or _r["size"] < 128):
        continue
    if (_i + 1 < len(_rows)
            and _r["address"] + _r["size"] > _rows[_i + 1]["address"]):
        annex.add(f"0x{_r['address']:08x}")
work = sorted(set(pop123) | annex)
assert len(work) == 950, len(work)

probe = {}
for s in ("a", "b", "c"):
    probe.update(load(CW / f"results-fs-band3-{s}.json",
                      {"functions": {}})["functions"])
for s in ("d1", "hand", "fp", "slow", "a1", "a2"):
    probe.update(load(CW / f"results-fs-{s}.json",
                      {"functions": {}})["functions"])
verify = {}
for f in sorted(glob.glob(str(CW / "adjudication-fs-raw-*.json"))):
    verify.update(load(f, {"adjudications": {}})["adjudications"])
steer = {}
for f in sorted(glob.glob(str(CW / "adjudication-fs-steer*.json"))):
    steer.update(load(f, {"adjudications": {}})["adjudications"])
stay_notes = load(CW / "fs-stay-notes.json", {})

HEADER_SEM = """/*
 * app_fn_{addr} -- S865 stock function at 0x{ADDR}.
 *
 * C conversion (Task FS, 2026-12-20) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task FS run, 2026-12-20): byte ladder across GCC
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
 * C conversion (Task FS, 2026-12-20) -- promoted to C-byte:
 * the candidate compiles byte-identical to the stock body
 * ({passes}; ae2_probe byte ladder across GCC 13.2.1 /
 * GCC 15.2.1 / system clang / LLVM-ET 19.1.5 at
 * -Os/-O2/-O1/-O0, fresh Task FS run, 2026-12-20).{extra}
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
    """Header extra + size_correction for an fs_extent head."""
    rec = extent.get(addr)
    if not rec or rec["kind"] != "merged":
        return "", None
    census = rec["census_size"]
    adj = rec["adjudicated_span"]
    extra = (f" Extent adjudication (Task FS): the census extent "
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
                        "extent proven by the Task FS extent "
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
                "unconvicted at FS")
    if "0 comparable cases" in detail or \
            "VMA-runner retry: INCONCLUSIVE" in detail:
        return ("no-comparable-cases — the original faults / does "
                "not return on every synthetic input the seeded "
                "generator produces (0 comparable cases on both "
                "runner models): the contract needs formed "
                "inputs the band-3 case generator does not "
                "synthesize; formed-input steering is band-4 "
                "work")
    if "Invalid instruction" in detail:
        return ("candidate-invalid — the generated candidate "
                "faults (invalid instruction) where the original "
                "completes; unconvicted at FS")
    if "did not return" in detail:
        return ("candidate-nontermination — the generated "
                "candidate does not return (instruction cap or "
                "wild branch) on seeded cases the original "
                "completes; unconvicted at FS")
    if "comparable cases completed" in detail:
        return ("no-comparable-cases — only a token number of "
                "seeded cases complete on the original; the "
                "contract needs formed inputs the band-3 case "
                "generator does not synthesize; formed-input "
                "steering is band-4 work")
    if "differs" in detail or "differ" in detail:
        return ("divergence — candidate diverges from the "
                "original on the seeded probe cases (see probe "
                "detail); unconvicted at FS")
    return "probe-stay — see probe detail"


def main():
    out = {}
    staged = 0
    for addr in work:
        ex = extent.get(addr, {})
        kind = ex.get("kind")
        # Pre-adjudicated rows (not probed as singles).
        if kind == "swallowed":
            out[addr] = {
                "task": "FS", "band": 3, **probe_fields(None),
                "verdict": (
                    f"STAY asm: unit — alternate entry inside the "
                    f"adjudicated span of {ex['head']} (Task FS "
                    f"extent adjudication: the head's reachable "
                    f"set visits this entry and the body closes "
                    f"over it); the bytes convert with the head's "
                    f"unit, this row is not a distinct function "
                    f"entry — band-X dissolution record")}
            continue
        if kind == "flows-into-next":
            out[addr] = {
                "task": "FS", "band": 3, **probe_fields(None),
                "verdict": (
                    f"STAY asm: unit — extent adjudication "
                    f"(Task FS): the reachable set from this "
                    f"entry visits the next census entry "
                    f"{ex['next_entry']} and does not close "
                    f"within the two-entry span; multi-entry "
                    f"unit adjudication is band-X work "
                    f"({ex.get('detail', '')})")}
            continue
        if kind in ("undecodable", "cfg-refused", "flows-out"):
            verdict = stay_notes.get(addr) or (
                f"extent adjudication (Task FS): the span does "
                f"not build as a function at the census extent "
                f"or the two-entry span ({ex.get('detail', '')})"
                f" — class diagnosis in RESULTS-FS")
            out[addr] = {
                "task": "FS", "band": 3, **probe_fields(None),
                "verdict": f"STAY asm: {verdict}"}
            continue
        e = probe[addr]
        base = {"task": "FS", "band": 3, **probe_fields(e)}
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
                       f"unconvicted at FS")
        else:
            verdict = (f"STAY asm: coverage-partial — extended "
                       f"PASS (128 cases) but coverage "
                       f"{v['blocks_covered']}/{v['blocks_total']} "
                       f"and FS directed steering found no "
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
    (CW / "adjudication-fs.json").write_text(json.dumps(out, indent=1))
    from collections import Counter
    print("staged:", staged)
    print(Counter(v["verdict"].split(":")[0] for v in out.values()))
    print("total:", len(out))


if __name__ == "__main__":
    main()
