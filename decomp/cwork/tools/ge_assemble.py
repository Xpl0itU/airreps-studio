#!/usr/bin/env python3
"""ge_assemble — Task GE: assemble adjudication-ge.json
covering population A (717 band-4 census rows Ghidra
does not see) and population B (367 Ghidra-only app-
segment entries), and stage promoted sources into
src/app/<band>/ with FG2-form proof headers
(syntax-checked at staging time). The gc_assemble
pattern.

Outcome precedence per probed record: formed chain >
steer-confirmed > verify-confirmed > verify
extended-FAIL > steer/verify coverage-partial > probe
classification. Population-A records whose chain
produced nothing AND that ge_dissolution flags get a
DISSOLUTION-CANDIDATE verdict (a flag for the
maintainer's decision — GE dissolves nothing).
Population-B records not probed (sub-16 B entries,
mid-size non-whole entries) get classification
verdicts from ge_classify; the 20 B entries GC
already adjudicated as unit heads carry GC's verdict
forward verbatim.

Inputs (all in cwork/): population-ge-a.json,
population-ge-b.json, population-ge-b-big.json,
ge-classify-b.json, ge-dissolution.json,
results-ge-probe-{a,b}-all.json,
adjudication-ge-raw-{a,b}.json,
adjudication-ge-steer-{a,b}.json,
adjudication-ge-formed-raw-*.json,
adjudication-gc.json.
Output: adjudication-ge.json + staged src files.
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


ledger = load(DECOMP / "ledger.json")
popA = {r["address"]: r for r in
        load(CW / "population-ge-a.json")["functions"]}
popB = {r["address"]: r for r in
        load(CW / "population-ge-b.json")["functions"]}
poolB = {r["address"]: r for r in
         load(CW / "population-ge-b-big.json")["functions"]}
classB = load(CW / "ge-classify-b.json")
diss = load(CW / "ge-dissolution.json", {})
gc = load(CW / "adjudication-gc.json")


def merged_probe(pop):
    out = {}
    for f in sorted(glob.glob(
            str(CW / f"results-ge-probe-{pop}-*.json"))):
        if f.endswith("-all.json"):
            continue
        out.update(load(f)["functions"])
    return out


probe = {"a": merged_probe("a"), "b": merged_probe("b")}
verify = {p: load(CW / f"adjudication-ge-raw-{p}.json",
                  {"adjudications": {}})["adjudications"]
          for p in "ab"}
steer = {p: load(CW / f"adjudication-ge-steer-{p}.json",
                 {"adjudications": {}})["adjudications"]
         for p in "ab"}
formed = {}
for f in sorted(glob.glob(
        str(CW / "adjudication-ge-formed-raw-*.json"))):
    formed.update(load(f, {}))

HEADER_SEM = """/*
 * app_fn_{addr} -- S865 stock function at 0x{ADDR}.{oc}
 *
 * C conversion (Task GE, {date}) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe ladder + verify_band coverage adjudication,
 * fresh Task GE run, {date}): semantic PASS
 * ({build}, 32 seeded cases, probe) and
 * extended differential PASS (128 seeded cases); block
 * coverage {cov} (full).{extra}
 * Candidate generated locally by {gen};
 * source of record for the proof is
 * {cand}.
 */
"""

HEADER_FORMED = """/*
 * app_fn_{addr} -- S865 stock function at 0x{ADDR}.{oc}
 *
 * C conversion (Task GE, {date}) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task GE run, {date}): the seeded flat-fill corpora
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


HEADER_BYTE = """/*
 * app_fn_{addr} -- S865 stock function at 0x{ADDR}.{oc}
 *
 * C conversion (Task GE, {date}) -- promoted to C-byte:
 * byte-identical: {passes}.
 * Proof (ae2_probe ladder, fresh Task GE run, {date}):
 * the compiled candidate reproduces the original bytes
 * exactly under every listed build; acceptance is the
 * byte compare, stronger than the behavioural gate.
 * Candidate generated locally by {gen};
 * source of record for the proof is
 * {cand}.
 */
"""


def stage(addr, entry, cov=None, extra="", formed_raw=None,
          out_of_census=False):
    cand_rel = entry["source"]
    text = (DECOMP / cand_rel).read_text()
    body = text.split("*/", 1)[1].lstrip("\n")
    gen = ("tools/gen_band.py (%s backend)"
           % ("sim" if "/sim/" in cand_rel else "nat"))
    oc = (" Not a census row: a Ghidra-only entry in the "
          "CM4 app segment, adjudicated as an out-of-census "
          "candidate." if out_of_census else "")
    if entry.get("tier") == "C-byte":
        header = HEADER_BYTE.format(
            addr=addr[2:], ADDR=addr[2:].upper(), date=DATE,
            oc=oc, passes=", ".join(entry.get("byte_passes")
                                    or []),
            gen=gen, cand=cand_rel)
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
            raise SystemExit(
                f"syntax check failed for {addr}:\n"
                f"{r.stderr[:400]}")
        return f"src/app/{band}/app_fn_{addr[2:]}.c"
    if formed_raw is not None:
        st = formed_raw.get("structure") or {}
        flds = st.get("fields") or {}
        summary = (f"{st.get('n_accesses', '?')} pointer-arg "
                   f"accesses, {len(flds)} arg fields, "
                   f"{len(st.get('globals') or {})} global fields")
        header = HEADER_FORMED.format(
            addr=addr[2:], ADDR=addr[2:].upper(), date=DATE,
            oc=oc, summary=summary,
            comparable=formed_raw["comparable"], cov=cov,
            extra=extra, gen=gen, cand=cand_rel)
    else:
        header = HEADER_SEM.format(
            addr=addr[2:], ADDR=addr[2:].upper(), date=DATE,
            oc=oc, build=entry.get("semantic_build", "?"),
            cov=cov, extra=extra, gen=gen, cand=cand_rel)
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
                "probe_semantic_build": None,
                "probe_detail": None}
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


def classify_probe_stay(entry):
    detail = (entry.get("tier_detail") or "") if entry else ""
    if "no candidate generated" in detail:
        return ("no-candidate — generator produced no "
                "candidate for the span; refusal recorded "
                "in the probe detail")
    if "probe-timeout" in detail:
        return ("probe-timeout — the ae2 ladder did not "
                "finish this record in 900 s (cap-bound "
                "execution on the seeded cases); "
                "unconvicted at GE")
    if "VMA-runner retry: FAIL" in detail or \
            "VMA-runner verdict: FAIL" in detail:
        return ("divergence — the pipeline model was "
                "inconclusive, and the faithful VMA "
                "runner's decisive verdict is FAIL (see "
                "probe detail); unconvicted at GE")
    if "Invalid instruction" in detail:
        return ("candidate-invalid — the generated "
                "candidate faults (invalid instruction) "
                "where the original completes; "
                "unconvicted at GE")
    if "did not return" in detail:
        return ("candidate-nontermination — the generated "
                "candidate does not return (instruction "
                "cap or wild branch) on seeded cases the "
                "original completes; unconvicted at GE")
    if "0 comparable" in detail:
        return ("no-comparable-cases — the original "
                "faults / does not return on every "
                "synthetic input (0 comparable cases); "
                "the formed chain could not take this "
                "record (no usable candidate carried a "
                "semantic build); formed-input ceiling "
                "stands")
    if "differs" in detail or "differ" in detail:
        return ("divergence — candidate diverges from "
                "the original on the seeded probe cases "
                "(see probe detail); unconvicted at GE")
    return "probe-stay — see probe detail"


def formed_block(fr):
    return {"comparable": fr["comparable"],
            "blocks_total": fr["blocks_total"],
            "blocks_covered": fr["blocks_covered"],
            "blocks_uncovered": fr["blocks_uncovered"],
            "steering_tries": fr["steering_tries"],
            "joint_tries": fr["joint_tries"],
            "joint_diag": fr.get("joint_diag") or {},
            "ge_config": fr.get("ge_config"),
            "ge_formed_via": fr.get("ge_formed_via")}


def classify_formed_stay(fr):
    if "error" in fr:
        return (f"tooling-error — the formed chain "
                f"raised ({fr['error']}); unconvicted "
                f"at GE")
    if fr["fail_detail"]:
        return (f"divergence (formed chain) — "
                f"{fr['fail_detail']}; unconvicted at GE")
    if fr["comparable"] == 0:
        return ("no-comparable-cases (formed chain) — "
                "the formed seeder produced no case the "
                "original completes; the record's input "
                "structure is outside the seeder's "
                "derived shapes (named ceilings in "
                "RESULTS-GE)")
    if fr["comparable"] < 4:
        return (f"thin (formed chain) — only "
                f"{fr['comparable']} comparable formed "
                f"case(s), below the 4-case promotion bar")
    return (f"coverage-partial (formed chain) — "
            f"{fr['comparable']} comparable cases, zero "
            f"failures, coverage "
            f"{fr['blocks_covered']}/{fr['blocks_total']} "
            f"(uncovered "
            f"{', '.join(fr['blocks_uncovered'])}); joint "
            f"steering drew {fr['joint_tries']} case(s) — "
            f"the remaining arms' reaching conditions are "
            f"outside the joint steering vocabulary "
            f"(per-block reasons in the formed block's "
            f"joint_diag)")


outcomes = {}


def adjudicate_probed(pop, addr):
    """Final outcome for one probed record (pop a|b)."""
    e = probe[pop][addr]
    ooc = pop == "b"
    base = {"task": "GE", "band": 4, **probe_fields(e)}
    if ooc:
        base["census_row"] = False
        base["ge_population"] = "B"
        base["ge_class"] = classB["classes"][addr]["class"]
    else:
        base["ge_population"] = "A"
    prow = (popA.get(addr) if pop == "a" else poolB.get(addr)) \
        or {}
    corr = None
    if pop == "b" and prow.get("size") is not None:
        corr = {"census_span": None,
                "adjudicated_span": prow["size"],
                "ghidra_body_bytes": prow.get("ge_ghidra_size"),
                "note": "Task GE extent adjudication "
                        "(gen_band reachable set; Ghidra "
                        "extent as hypothesis): the proof "
                        "ran over the adjudicated span"}
    extra = ""
    if e["tier"] == "C-byte":
        staged_rel = stage(addr, e, extra=extra,
                           out_of_census=ooc)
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
                extra + " Formed-input route: the flat "
                        "seeded corpora produced no "
                        "comparable case; the promotion "
                        "rests on the formed chain's cases.",
                formed_raw=fr, out_of_census=ooc)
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
                          f"{classify_formed_stay(fr)}",
               "formed": formed_block(fr)
               if "error" not in fr else None}
        if corr:
            ent["size_correction"] = corr
        outcomes[addr] = ("stayed", ent)
        return ent
    s = steer[pop].get(addr)
    v = verify[pop].get(addr)
    win = None
    if s and s["adjudication"].startswith("confirmed"):
        win = s
    elif v and v["adjudication"].startswith("confirmed"):
        win = v
    if win is not None:
        extra_w = extra
        if win is s:
            extra_w += (" Steering: directed cases covered "
                        "the blocks the standard sweep "
                        "missed; every steered case "
                        "strict-compared equal.")
        staged_rel = stage(
            addr, e,
            f"{win['blocks_covered']}/{win['blocks_total']}",
            extra_w, out_of_census=ooc)
        ent = {**base,
               "verdict": f"PROMOTE C-semantic: "
                          f"{win['adjudication']}",
               "source": staged_rel,
               "verify": verify_block(win)}
        if win is s:
            ent["verify"]["steered_blocks"] = \
                win["steered_blocks"]
        if corr:
            ent["size_correction"] = corr
        outcomes[addr] = ("promoted", ent)
        return ent
    if v is not None:
        if v["extended_verdict"] != "PASS":
            verdict = (f"STAY asm: extended-FAIL — the "
                       f"32-case probe PASSes but the "
                       f"128-case extended differential "
                       f"FAILs ({v['extended_detail']}); "
                       f"unconvicted at GE")
        else:
            verdict = (f"STAY asm: coverage-partial — "
                       f"extended PASS (128 cases) but "
                       f"coverage "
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
           "verdict": f"STAY asm: {classify_probe_stay(e)}"}
    if corr:
        ent["size_correction"] = corr
    outcomes[addr] = ("stayed", ent)
    return ent


def dissolution_verdict(addr, stay_ent):
    """Replace a no-output A stay with a
    DISSOLUTION-CANDIDATE verdict when ge_dissolution
    flags the record. Returns the entry to emit."""
    d = diss.get(addr)
    if not d or not d.get("dissolution_candidate"):
        return stay_ent
    v = stay_ent["verdict"]
    if "no-candidate" not in v and "no-comparable" not in v:
        return stay_ent
    nb = d["neighbourhood"]
    ev = (f"decode incoherent at the census span of "
          f"{d['size']} B: gen_band reachable set refused "
          f"({d['reachable']['error']}); linear sweep "
          f"consumed {d['linear_sweep']['bytes_consumed']} "
          f"of {d['size']} B before desync; census "
          f"confidence {d['confidence']}, evidence "
          f"{d['evidence']}, caller_count "
          f"{d['caller_count']}; neighbourhood (±8 census "
          f"rows): {nb['in_c']} in C, {nb['dissolved']} "
          f"dissolved, {nb['asm_or_other']} other stays; "
          f"Ghidra holds no entry and no true body range "
          f"here (FU not-seen class)")
    ent = dict(stay_ent)
    ent["verdict"] = (f"DISSOLUTION-CANDIDATE: {ev} — "
                      f"flagged for the maintainer's "
                      f"decision under the FS evidence "
                      f"standard; GE dissolves nothing. "
                      f"Chain outcome before this flag: "
                      f"{v}")
    ent["ge_dissolution"] = d
    return ent


def class_verdict_b(addr):
    row = popB[addr]
    c = classB["classes"][addr]
    cls = c["class"]
    tgts = c.get("targets") or []
    base = {"task": "GE", "band": 4, **probe_fields(None),
            "census_row": False, "ge_population": "B",
            "ge_class": cls, "ge_classify": c}
    if cls == "thunk":
        verdict = (f"STAY asm: classification — thunk: the "
                   f"whole body is a single unconditional "
                   f"branch deflecting to "
                   f"{', '.join(tgts) or 'an indirect target'}"
                   f" (Ghidra thunk flag "
                   f"{row['thunk']}); no code of its own to "
                   f"convert")
    elif cls == "tail":
        verdict = (f"STAY asm: classification — tail: the "
                   f"body does its work and exits only by "
                   f"branching to "
                   f"{', '.join(tgts) or 'an indirect target'}"
                   f" with no return of its own; a "
                   f"tail-continuation of the target, not "
                   f"a standalone function entry")
    elif cls == "case-body":
        inter = c.get("interior_targets") or []
        fall = c.get("fall_into")
        where = (f"branching into the interior of "
                 f"{', '.join(f'{t} (in {o})' for t, o in inter)}"
                 if inter else
                 f"falling through into {fall}"
                 if fall else
                 "a switch-dispatch exit")
        verdict = (f"STAY asm: classification — case-body: "
                   f"no return of its own; the body exits "
                   f"by {where}; a switch-case / shared-body "
                   f"fragment of its dispatcher, not a "
                   f"standalone function entry")
    elif cls == "whole":
        verdict = (f"STAY asm: classification — whole "
                   f"function by structure (a return is "
                   f"reachable inside the body: "
                   f"{c['returns']} return site(s), "
                   f"{c['n_insns']} instructions walked), "
                   f"but at {row['size']} B it sits below "
                   f"the size floor this tranche "
                   f"adjudicates; classification only, no "
                   f"chain run")
    else:
        verdict = (f"STAY asm: classification — "
                   f"undecodable: the body bytes do not "
                   f"decode as a coherent Thumb stream "
                   f"from the entry "
                   f"({c.get('detail', 'no return and no exit decoded')}); "
                   f"Ghidra's entry here is not borne out "
                   f"by the bytes")
    return {**base, "verdict": verdict}


def main():
    out = {}
    # 1. population A: every row probed
    for addr in sorted(popA):
        ent = adjudicate_probed("a", addr)
        out[addr] = dissolution_verdict(addr, ent)
    # 2. population B: GC-carried, probed, classified
    for addr in sorted(popB):
        row = popB[addr]
        if row["ge_prior_gc"]:
            ent = dict(gc[addr])
            ent["ge_note"] = ("adjudicated by Task GC as "
                              "a unit head (out-of-census); "
                              "verdict carried forward "
                              "unchanged by Task GE")
            ent["ge_population"] = "B"
            out[addr] = ent
        elif addr in poolB:
            out[addr] = adjudicate_probed("b", addr)
        else:
            out[addr] = class_verdict_b(addr)
    (CW / "adjudication-ge.json").write_text(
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
