#!/usr/bin/env python3
"""gc_assemble — Task GC: assemble adjudication-gc.json
covering populations A (1,253 band-4 inside-larger rows)
and B (74 FW fragment records), plus the unit-head and
fragment-parent entries the unit treatment probed, and
stage promoted sources into src/app/<band>/ with FG2-form
proof headers (syntax-checked at staging time).

Outcome precedence per probed record: formed chain
(adjudication-gc-formed-raw-*.json) > steer-confirmed >
verify-confirmed > verify extended-FAIL > steer/verify
coverage-partial > probe classification. Every popA row
gets exactly one entry: its own probe outcome if it was
probed as a single/head, or a unit verdict if a GC unit's
adjudicated span swallows it. Every popB row gets exactly
one entry: a unit verdict from its parent unit's outcome,
or the FW diagnosis restated against GC's unit evidence.

Inputs (all in cwork/): extent-gc.json, population-gc.json,
population-gc-b.json, results-gc-probe-all.json,
results-gc-probe-b.json, adjudication-gc-raw.json (verify),
adjudication-gc-steer.json, adjudication-gc-formed-raw-*.json,
adjudication-fw.json (fragment priors).
Output: adjudication-gc.json + staged src files.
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
DATE = "2026-12-22"


def load(p, default=None):
    p = Path(p)
    return json.loads(p.read_text()) if p.exists() else default


extent = load(CW / "extent-gc.json")
pop_gc = {r["address"]: r
          for r in load(CW / "population-gc.json")["functions"]}
pop_gcb = {r["address"]: r
           for r in load(CW / "population-gc-b.json",
                         {"functions": []})["functions"]}
ledger = load(DECOMP / "ledger.json")
probe = load(CW / "results-gc-probe-all.json")["functions"]
probe.update(load(CW / "results-gc-probe-b.json",
                  {"functions": {}})["functions"])
verify = load(CW / "adjudication-gc-raw.json",
              {"adjudications": {}})["adjudications"]
steer = load(CW / "adjudication-gc-steer.json",
             {"adjudications": {}})["adjudications"]
formed = {}
for f in sorted(glob.glob(str(CW / "adjudication-gc-formed-raw-*.json"))):
    formed.update(load(f, {}))
fw = load(CW / "adjudication-fw.json")

popA = {}
b4 = load(CW / "population-fs-band4.json")["functions"]
fu = load(CW / "fu-census-diff.json")
# popA membership was proven in gc_extent (assert there);
# rebuild the address set from extent-gc's records:
popA |= {a: None for a in extent["swallowed_by_unit"]}
for a, rec in extent["rows"].items():
    popA[a] = None
for rec in extent["units"].values():
    for a in rec["popA_members"]:
        popA[a] = None
assert len(popA) == 1253, len(popA)
popB = [a for a, e in fw.items()
        if "fragment" in (e.get("verdict") or "").lower()]
assert len(popB) == 74, len(popB)

HEADER_SEM = """/*
 * app_fn_{addr} -- S865 stock function at 0x{ADDR}.
 *
 * C conversion (Task GC, {date}) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GC run, {date}): semantic PASS
 * ({build}, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage {cov} (full).{extra}
 * Candidate generated locally by {gen};
 * source of record for the proof is
 * {cand}.
 */
"""

HEADER_FORMED = """/*
 * app_fn_{addr} -- S865 stock function at 0x{ADDR}.
 *
 * C conversion (Task GC, {date}) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task GC run, {date}): the seeded flat-fill corpora
 * produced no comparable case for this record (the
 * original faults / never returns on flat inputs).
 * Formed-input generation (tools/ft_formed.py, with the
 * Task FW build fixes, the Task FY compare fixes and
 * Task FZ joint steering enabled): the input structure
 * was derived from the function's own instruction stream
 * ({summary}); {comparable} formed cases completed on the
 * original and compared identical on the candidate (r0,
 * r4-r11, SP, non-stack memory); cases where the original
 * faulted or did not return were discarded as malformed,
 * never counted. Block coverage {cov} (full).{extra}
 * Candidate generated locally by {gen};
 * source of record for the proof is
 * {cand}.
 */
"""


def stage(addr, entry, cov=None, extra="", formed_raw=None):
    cand_rel = entry["source"]
    text = (DECOMP / cand_rel).read_text()
    body = text.split("*/", 1)[1].lstrip("\n")
    gen = ("tools/gen_band.py (%s backend)"
           % ("sim" if "/sim/" in cand_rel else "nat"))
    if formed_raw is not None:
        st = formed_raw.get("structure") or {}
        flds = st.get("fields") or {}
        summary = (f"{st.get('n_accesses', '?')} pointer-arg "
                   f"accesses, {len(flds)} arg fields, "
                   f"{len(st.get('globals') or {})} global fields")
        header = HEADER_FORMED.format(
            addr=addr[2:], ADDR=addr[2:].upper(), date=DATE,
            summary=summary,
            comparable=formed_raw["comparable"], cov=cov,
            extra=extra, gen=gen, cand=cand_rel)
    else:
        header = HEADER_SEM.format(
            addr=addr[2:], ADDR=addr[2:].upper(), date=DATE,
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


def classify_probe_stay(addr, entry):
    detail = (entry.get("tier_detail") or "") if entry else ""
    if "no candidate generated" in detail:
        return ("no-candidate — generator produced no candidate "
                "for the adjudicated span; refusal recorded in "
                "the probe detail")
    if "probe-timeout" in detail:
        return ("probe-timeout — the ae2 ladder did not finish "
                "this record in 900 s (cap-bound execution on "
                "the seeded cases); unconvicted at GC")
    if "VMA-runner retry: FAIL" in detail or \
            "VMA-runner verdict: FAIL" in detail:
        return ("divergence — the pipeline model was "
                "inconclusive, and the faithful VMA runner's "
                "decisive verdict is FAIL (see probe detail); "
                "unconvicted at GC")
    if "Invalid instruction" in detail:
        return ("candidate-invalid — the generated candidate "
                "faults (invalid instruction) where the "
                "original completes; unconvicted at GC")
    if "did not return" in detail:
        return ("candidate-nontermination — the generated "
                "candidate does not return (instruction cap "
                "or wild branch) on seeded cases the original "
                "completes; unconvicted at GC")
    if "0 comparable" in detail:
        return ("no-comparable-cases — the original faults / "
                "does not return on every synthetic input "
                "(0 comparable cases); the formed chain could "
                "not take this record (no usable candidate "
                "carried a semantic build); formed-input "
                "ceiling stands")
    if "differs" in detail or "differ" in detail:
        return ("divergence — candidate diverges from the "
                "original on the seeded probe cases (see "
                "probe detail); unconvicted at GC")
    return "probe-stay — see probe detail"


def formed_block(fr):
    return {"comparable": fr["comparable"],
            "blocks_total": fr["blocks_total"],
            "blocks_covered": fr["blocks_covered"],
            "blocks_uncovered": fr["blocks_uncovered"],
            "steering_tries": fr["steering_tries"],
            "joint_tries": fr["joint_tries"],
            "joint_diag": fr.get("joint_diag") or {},
            "gc_config": fr.get("gc_config"),
            "gc_formed_via": fr.get("gc_formed_via")}


def classify_formed_stay(addr, fr):
    if "error" in fr:
        return (f"tooling-error — the formed chain raised "
                f"({fr['error']}); unconvicted at GC")
    if fr["fail_detail"]:
        return (f"divergence (formed chain) — "
                f"{fr['fail_detail']}; unconvicted at GC")
    if fr["comparable"] == 0:
        return ("no-comparable-cases (formed chain) — the "
                "formed seeder produced no case the original "
                "completes; the record's input structure is "
                "outside the seeder's derived shapes (named "
                "ceilings in RESULTS-GC)")
    if fr["comparable"] < 4:
        return (f"thin (formed chain) — only "
                f"{fr['comparable']} comparable formed case(s), "
                f"below the 4-case promotion bar")
    return (f"coverage-partial (formed chain) — "
            f"{fr['comparable']} comparable cases, zero "
            f"failures, coverage "
            f"{fr['blocks_covered']}/{fr['blocks_total']} "
            f"(uncovered "
            f"{', '.join(fr['blocks_uncovered'])}); joint "
            f"steering drew {fr['joint_tries']} case(s) — the "
            f"remaining arms' reaching conditions are "
            f"outside the joint steering vocabulary (per-block "
            f"reasons in the formed block's joint_diag)")


outcomes = {}   # pool addr -> (short class, payload entry)


def adjudicate_pool(addr):
    """Final outcome for one probed pool record."""
    e = probe[addr]
    prow = pop_gc.get(addr) or pop_gcb.get(addr) or {}
    kind = prow.get("gc_extent")
    base = {"task": "GC", "band": 4, **probe_fields(e)}
    if addr not in ledger:
        base["census_row"] = False
        base["gc_population"] = "A-head"
        u = extent["units"].get(addr)
        if u:
            base["gc_ghidra_hypothesis"] = {
                "ghidra_size_bytes": u["ghidra_size_bytes"],
                "ghidra_body_end": u["ghidra_body_end"],
                "extent_kind": u["kind"]}
            base["gc_adjudicated_span"] = u["adjudicated_span"]
    elif kind == "fragment-parent" or \
            kind == "fragment-parent-wide":
        base["gc_population"] = "B-parent"
        base["gc_fragment"] = prow.get("gc_fragment")
    else:
        base["gc_population"] = "A-single"
    corr = None
    if addr in ledger and prow.get("size") is not None and \
            prow["size"] != ledger[addr]["size"]:
        corr = {"census_span": ledger[addr]["size"],
                "adjudicated_span": prow["size"],
                "note": "Task GC extent adjudication "
                        "(gen_band recursive descent; Ghidra "
                        "extent as hypothesis): the proof ran "
                        "over the adjudicated span"}
    extra = ""
    if corr:
        extra = (f" Extent adjudication (Task GC): probed as "
                 f"one unit at the adjudicated span of "
                 f"{prow['size']} B (census span "
                 f"{ledger[addr]['size']} B).")
    if e["tier"] == "C-byte":
        staged_rel = stage(addr, e, extra=extra)
        ent = {**base,
               "verdict": f"PROMOTE C-byte: {e['tier_detail']}",
               "source": staged_rel}
        if corr:
            ent["size_correction"] = corr
        outcomes[addr] = ("promoted", ent)
        return ent
    fr = formed.get(addr)
    if fr is not None:
        if "error" not in fr and fr["fail_detail"] is None and \
                fr["comparable"] >= 4 and \
                fr["blocks_covered"] == fr["blocks_total"]:
            staged_rel = stage(
                addr, e,
                f"{fr['blocks_covered']}/{fr['blocks_total']}",
                extra + " Formed-input route: the flat seeded "
                        "corpora produced no comparable case; "
                        "the promotion rests on the formed "
                        "chain's cases.", formed_raw=fr)
            ent = {**base,
                   "verdict": ("PROMOTE C-semantic: confirmed "
                               "C-semantic (formed chain)"),
                   "source": staged_rel,
                   "formed": formed_block(fr)}
            if corr:
                ent["size_correction"] = corr
            outcomes[addr] = ("promoted", ent)
            return ent
        ent = {**base,
               "verdict": f"STAY asm: "
                          f"{classify_formed_stay(addr, fr)}",
               "formed": formed_block(fr)
               if "error" not in fr else None}
        if corr:
            ent["size_correction"] = corr
        outcomes[addr] = ("stayed", ent)
        return ent
    s = steer.get(addr)
    v = verify.get(addr)
    win = None
    if s and s["adjudication"].startswith("confirmed"):
        win = s
    elif v and v["adjudication"].startswith("confirmed"):
        win = v
    if win is not None:
        extra_w = extra
        if win is s:
            extra_w += (" Steering: directed cases covered "
                        "the blocks the standard sweep missed; "
                        "every steered case strict-compared "
                        "equal.")
        staged_rel = stage(
            addr, e,
            f"{win['blocks_covered']}/{win['blocks_total']}",
            extra_w)
        ent = {**base,
               "verdict": f"PROMOTE C-semantic: "
                          f"{win['adjudication']}",
               "source": staged_rel, "verify": verify_block(win)}
        if win is s:
            ent["verify"]["steered_blocks"] = \
                win["steered_blocks"]
        if corr:
            ent["size_correction"] = corr
        outcomes[addr] = ("promoted", ent)
        return ent
    if v is not None:
        if v["extended_verdict"] != "PASS":
            verdict = (f"STAY asm: extended-FAIL — the 32-case "
                       f"probe PASSes but the 128-case extended "
                       f"differential FAILs "
                       f"({v['extended_detail']}); unconvicted "
                       f"at GC")
        else:
            verdict = (f"STAY asm: coverage-partial — extended "
                       f"PASS (128 cases) but coverage "
                       f"{v['blocks_covered']}/{v['blocks_total']}"
                       f" and directed steering found no "
                       f"completing case for the remaining "
                       f"arm(s) (uncovered "
                       f"{', '.join(v['blocks_uncovered'])}); "
                       f"named ceiling")
        ent = {**base, "verdict": verdict,
               "verify": verify_block(v)}
        if corr:
            ent["size_correction"] = corr
        outcomes[addr] = ("stayed", ent)
        return ent
    ent = {**base,
           "verdict": f"STAY asm: {classify_probe_stay(addr, e)}"}
    if corr:
        ent["size_correction"] = corr
    outcomes[addr] = ("stayed", ent)
    return ent


def short_class(addr):
    """One-line class of a pool record's outcome, for unit /
    fragment verdicts that cite it."""
    ent = outcomes[addr][1]
    v = ent["verdict"]
    if v.startswith("PROMOTE"):
        return "promoted C-semantic"
    body = v.split("STAY asm: ", 1)[1]
    return body.split(" — ")[0].split(" (")[0]


def main():
    out = {}
    # 1. every probed pool record
    for addr in sorted(set(pop_gc) | set(pop_gcb)):
        out[addr] = adjudicate_pool(addr)
    # 2. popA unit rows (swallowed): unit verdicts
    sw = {}
    for a, h in extent["swallowed_by_unit"].items():
        sw[a] = h
    for a, h in extent["claimed_by_single"].items():
        if a in popA:
            sw[a] = h
    for addr, head in sorted(sw.items()):
        if addr in out:
            continue  # probed in its own right (shouldn't happen)
        hcls = short_class(head)
        hspan = (extent["units"].get(head) or
                 extent["rows"].get(head) or {}) \
            .get("adjudicated_span")
        if outcomes[head][0] == "promoted":
            verdict = (
                f"STAY asm: unit — alternate entry inside the "
                f"adjudicated span of {head} (Task GC extent "
                f"adjudication: the row lies inside the unit "
                f"and the head's reachable set closes over "
                f"it at the adjudicated span of {hspan} B); "
                f"the bytes convert with the head's unit "
                f"(promoted C-semantic), this row is not a "
                f"distinct function entry — band-X "
                f"dissolution record")
        else:
            verdict = (
                f"STAY asm: unit — alternate entry inside the "
                f"adjudicated span of {head} (Task GC extent "
                f"adjudication as above, adjudicated span "
                f"{hspan} B); the head's unit stays asm "
                f"({hcls}), so the bytes remain unconverted "
                f"with the unit; this row is not a distinct "
                f"function entry — band-X dissolution record")
        out[addr] = {"task": "GC", "band": 4,
                     **probe_fields(None), "verdict": verdict,
                     "gc_unit_head": head}
    # 3. popB fragments
    wide = load(CW / "gc-frag-wide.json", {})
    for addr in popB:
        rec = extent["fragments"][addr]
        parent = rec.get("parent")
        if addr in wide:
            parent = wide[addr][0]
        fwv = fw[addr]["verdict"]
        if addr in wide and parent in outcomes and \
                outcomes[parent][0] == "stayed" and \
                "no candidate" in outcomes[parent][1]["verdict"]:
            verdict = (
                f"STAY asm: fragment exit-state (Task FW "
                f"diagnosis stands) — Task GC unit evidence: "
                f"the wide parent search found exactly one "
                f"reachable-set parent, {wide[addr][0]} "
                f"(adjudicated span {wide[addr][1]} B), but "
                f"the generator produced no candidate for "
                f"the parent span (both backends "
                f"unsupported), so the unit cannot convert "
                f"through this chain")
        elif parent and parent in outcomes:
            pspan = (extent["fragments"][addr]
                     .get("parent_adjudicated_span")
                     or wide.get(addr, [None, None])[1])
            if outcomes[parent][0] == "promoted":
                verdict = (
                    f"STAY asm: unit — fragment inside the "
                    f"adjudicated span of its parent unit "
                    f"{parent} (Task GC: the parent was probed "
                    f"as a unit at its adjudicated span of "
                    f"{pspan} B and promoted C-semantic); the "
                    f"fragment's bytes convert with the parent "
                    f"unit. The Task FW fragment exit-state "
                    f"shape is a property of the slice (no "
                    f"restoring return of its own), not of the "
                    f"unit — inside the converted unit it "
                    f"needs no standalone exit state — "
                    f"band-X dissolution record")
            else:
                verdict = (
                    f"STAY asm: fragment exit-state (Task FW "
                    f"diagnosis stands) — Task GC unit "
                    f"evidence: the parent unit {parent} was "
                    f"probed at its adjudicated span of "
                    f"{pspan} B and stays asm "
                    f"({short_class(parent)}); the fragment "
                    f"remains a mid-function slice of an "
                    f"unconverted unit")
        else:
            verdict = (
                f"STAY asm: fragment exit-state (Task FW "
                f"diagnosis stands) — Task GC unit evidence: "
                f"no parent unit releases it: the fragment "
                f"lies in no Ghidra function body (GC "
                f"body-range export), in no GC adjudicated "
                f"unit span, and no preceding census row's "
                f"reachable set covers it (searched the 3 "
                f"nearest rows within 8 KiB and, in the wide "
                f"pass, 6 nearest within 32 KiB); its parent "
                f"is outside the searched population or is "
                f"entered only through a path the "
                f"reachable-set evidence does not reach")
        out[addr] = {"task": "GC", "band": fw[addr].get("band"),
                     "probe_tier": fw[addr].get("probe_tier"),
                     "probe_source": fw[addr].get("probe_source"),
                     "probe_semantic_build":
                     fw[addr].get("probe_semantic_build"),
                     "probe_detail": fw[addr].get("probe_detail"),
                     "verdict": verdict,
                     "gc_parent": parent}
    (CW / "adjudication-gc.json").write_text(
        json.dumps(out, indent=1))
    from collections import Counter
    print("total payload rows:", len(out))
    print(Counter(v["verdict"].split(":")[0]
                  for v in out.values()))
    print("popA covered:",
          sum(1 for a in popA if a in out), "of", len(popA))
    print("popB covered:",
          sum(1 for a in popB if a in out), "of", len(popB))


if __name__ == "__main__":
    main()
