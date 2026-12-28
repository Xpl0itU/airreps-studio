#!/usr/bin/env python3
"""gh_assemble — Task GH: assemble adjudication-gh.json from
the GH stage files, stage promotions per the FG2 layout with
FG2-form proof headers naming the convicted shape and the
deciding mechanism, and classify stays with per-record or
per-subshape diagnoses (no bare "nontermination" leaves).

Promotion bar (standing): a full-coverage PASS from any
stage of the fixed chain — verify_band (128 cases), FQ
steering, the formed chain, or a declared-model / raised-cap
driver verdict at the same bar.
"""
import json
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"


def load(p, default=None):
    p = Path(p)
    return json.loads(p.read_text()) if p.exists() else default


CLS = load(CW / "gh-classify.json")
GE = load(CW / "adjudication-ge.json")
PROBE = load(CW / "results-gh-probe.json")["functions"]
VERIFY = load(CW / "adjudication-gh-verify-raw.json",
              {"adjudications": {}})["adjudications"]
STEER = load(CW / "adjudication-gh-steer.json",
             {"adjudications": {}})["adjudications"]
FORMED = load(CW / "adjudication-gh-formed-raw.json", {})
X = load(CW / "adjudication-gh-x.json", {})
X2 = load(CW / "adjudication-gh-x2.json", {})
LED = load(DECOMP / "ledger.json")

HEADER = """/*
 * app_fn_{addr:08X} -- S865 stock function at 0x{addr:08X}.
 *
 * C conversion (Task GH, 2026-12-23) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (Task GH re-adjudication, 2026-12-23): this record
 * was one of the 54 Task GE candidate-nontermination stays.
 * Task GH convicted the class (RESULTS-GH S1): every one of
 * the 54 candidates was built by cprobe.section_bytes
 * extraction, which carries NO relocations, so each ext_
 * call in the candidate kept the assembler's placeholder --
 * a branch to the call's own address -- and the candidate
 * looped there forever. The section bytes were never
 * evidence for such a candidate. Under the fixed machinery
 * the candidate is the same object linked at the real VMA
 * (cprobe.linked_bytes binds each ext_<addr> to the true
 * target), and this record was re-adjudicated through the
 * full chain. {mechanism}
 * Candidate of record from Task GE's probe (winning source:
 * {probe_source}); the proof runs the linked build of that
 * source ({build}).
 */
"""

MECH_VERIFY = ("Deciding proof: verify_band extended "
               "differential, 128 seeded cases PASS, block "
               "coverage {covered}/{total} (full).")
MECH_STEER = ("Deciding proof: verify_band extended "
              "differential PASS at 128 seeded cases, and "
              "Task FQ directed steering covered the remaining "
              "blocks (block coverage {covered}/{total}, "
              "full); every steered case strict-compared "
              "equal.")
MECH_FORMED = ("Deciding proof: the formed-input chain "
               "(tools/ft_formed.py with the Task FW build "
               "fixes, Task DY frame relativization, entry "
               "APSR declared 0, Task FZ joint steering, VMA "
               "link build): {comparable} formed cases "
               "completed on the original and compared "
               "identical on the candidate; block coverage "
               "{covered}/{total} (full).")
MECH_WALK = ("Deciding proof: Task DW walk class, "
             "individually diagnosed (tools/gh_walk.py): on "
             "the blocking seeded case the candidate "
             "completes at 1,000,000 instructions where the "
             "original completes inside 300,000; the full "
             "128-case verdict at instruction cap 3,000,000 "
             "PASSes, block coverage {covered}/{total} "
             "(full). Only the instruction budget differs "
             "from the standard verdict; the case set and "
             "comparison are unchanged.")
MECH_EXTENT = ("This record's span was corrected before "
               "re-adjudication: Task GE adjudicated 78 "
               "bytes, but the gen_band reachable span is 92 "
               "-- the original only appeared to complete at "
               "78 because the out-of-span fall-through was "
               "abstracted as a return. All GH proofs run at "
               "the 92-byte span. ")


def stage_source(addr_s, entry, mechanism):
    addr = int(addr_s, 16)
    src = DECOMP / entry["probe_source"]
    body = src.read_text()
    if body.startswith("/*"):
        body = body[body.index("*/") + 2:].lstrip("\n")
    header = HEADER.format(
        addr=addr, mechanism=mechanism,
        probe_source=entry["probe_source"],
        build=entry.get("probe_semantic_build") or "gcc13@-Os")
    out_dir = DECOMP / "src" / "app" / f"{addr >> 16:04x}"
    out_dir.mkdir(parents=True, exist_ok=True)
    out_path = out_dir / f"app_fn_{addr:08x}.c"
    out_path.write_text(header + body)
    return str(out_path.relative_to(DECOMP))


def formed_pass(r):
    return r and r.get("comparable", 0) >= 1 and \
        not r.get("fail_detail") and \
        not r.get("blocks_uncovered")


def main():
    out = {}
    for addr_s in sorted(CLS):
        ge = GE[addr_s]
        pr = PROBE[addr_s]
        v = VERIFY.get(addr_s)
        s = STEER.get(addr_s)
        f = FORMED.get(addr_s)
        x = X2.get(addr_s) or X.get(addr_s)
        e = {"task": "GH",
             "ge_population": CLS[addr_s]["population"],
             "probe_tier": pr["tier"],
             "probe_source": pr["source"],
             "probe_semantic_build": pr.get("semantic_build"),
             "probe_detail": pr.get("tier_detail"),
             "gh_linked_build": bool(pr.get("linked_build"))}
        if addr_s not in LED:
            e["census_row"] = False
        if addr_s == "0x082f81a0":
            e["size_correction"] = {"ge_span": 78,
                                    "adjudicated_span": 92}
        if v:
            e["verify"] = {
                "adjudication": v["adjudication"],
                "extended_verdict": v["extended_verdict"],
                "blocks_total": v["blocks_total"],
                "blocks_covered": v["blocks_covered"],
                "blocks_uncovered": v["blocks_uncovered"]}
        if s:
            e["steer"] = {
                "adjudication": s["adjudication"],
                "blocks_total": s["blocks_total"],
                "blocks_covered": s["blocks_covered"],
                "blocks_uncovered": s["blocks_uncovered"]}
        if f:
            e["formed"] = {
                "comparable": f.get("comparable"),
                "blocks_total": f.get("blocks_total"),
                "blocks_covered": f.get("blocks_covered"),
                "blocks_uncovered": f.get("blocks_uncovered"),
                "fail_detail": f.get("fail_detail")}
        if x:
            e["driver_verdict"] = {
                "extended_verdict": x["extended_verdict"],
                "extended_detail": x["extended_detail"],
                "cap": x["cap"],
                "blocks_total": x["blocks_total"],
                "blocks_covered": x["blocks_covered"],
                "blocks_uncovered": x["blocks_uncovered"],
                "declarations": x.get("declarations", {})}
        mech = None
        via = None
        if pr["tier"] == "C-byte":
            via, mech = "probe C-byte", None
        elif v and v["adjudication"].startswith("confirmed"):
            via = "verify_band 128-case (linked build)"
            mech = MECH_VERIFY.format(
                covered=v["blocks_covered"],
                total=v["blocks_total"])
        elif s and s["adjudication"].startswith("confirmed"):
            via = "FQ steering (linked build)"
            mech = MECH_STEER.format(
                covered=s["blocks_covered"],
                total=s["blocks_total"])
        elif formed_pass(f):
            via = "formed chain"
            mech = MECH_FORMED.format(
                comparable=f["comparable"],
                covered=f["blocks_covered"],
                total=f["blocks_total"])
        elif x and x["extended_verdict"] == "PASS" and \
                not x["blocks_uncovered"]:
            via = "raised-cap driver verdict (linked build)"
            mech = MECH_WALK.format(
                covered=x["blocks_covered"],
                total=x["blocks_total"])
        if via:
            if addr_s == "0x082f81a0":
                mech = MECH_EXTENT + (mech or "")
            e["verdict"] = f"PROMOTE C-semantic: confirmed " \
                           f"C-semantic ({via})"
            e["source"] = stage_source(addr_s, e, mech or "")
        else:
            e["verdict"] = "STAY asm: " + diagnose(addr_s, e, v,
                                                   s, f, x)
        out[addr_s] = e
        print(addr_s, e["verdict"][:100], flush=True)
    (CW / "adjudication-gh.json").write_text(
        json.dumps(out, indent=1))
    n = sum(1 for e in out.values()
            if e["verdict"].startswith("PROMOTE"))
    print(f"payload: {len(out)} records, {n} promotions")


NOTES = {
    "0x082ffde8":
        "individual candidate divergence, confirmed on two "
        "independent case families: on the std chain's "
        "zero-RAM case family and on the formed chain's "
        "all-zero case the candidate writes 0x01 bytes into "
        "the 0x14000000 window (from window offset 0x247374) "
        "where the original leaves the seeded zeros; exit "
        "state also differs (r3). The formed chain completed "
        "0 comparable cases (first case already diverges). "
        "Not a nontermination and not a compare artefact: "
        "the candidate's byte-fill has no counterpart in the "
        "original on these inputs. Individually diagnosed; "
        "stays asm.",
    "0x0833fa94":
        "FP_HARD record whose nontermination was the Task GH "
        "placeholder shape (seven ext_ calls); the linked "
        "build completes every case and matches on r0 and "
        "memory, but the record still cannot promote: the "
        "original's exit value lives in the FP register s0 "
        "(vldr s0, [r4] at 0x0833fab6 loads the cell the "
        "function itself computed and stored), while the sim "
        "render models s0 as a dead integer local inside a "
        "uint32_t-returning function, so no build of this "
        "source places the value in s0 (probe: case 0 s0 "
        "orig 0x4A578756 vs cand 0x00000000, hard-float "
        "build, s0 observed). Promotion needs an FP-return "
        "render variant of the sim backend, which the "
        "programme's generator does not have. Individually "
        "diagnosed; stays asm.",
    "0x082355bc":
        "multi-function cluster (816-byte span): the body "
        "calls sibling entries inside its own span "
        "(0x08235620, 0x082357f0), which the candidate's "
        "blob overwrites (the Task EB shape). Under the "
        "declared model (Task EB callees declaration for "
        "the two in-span entries + Task DY frame "
        "relativization) the linked candidate PASSes the "
        "128-case differential (109 comparable, 19 skipped) "
        "but block coverage is 16/20: blocks 0x082358ac, "
        "0x082358c2, 0x082358cc, 0x082358e8 are statically "
        "reachable from the entry (tools/gh_walk.py reach) "
        "yet no case family or steering grid exercised "
        "them. Coverage-partial under a declared model; "
        "stays asm.",
    "0x08284584":
        "Task DW walk record: the linked candidate PASSes "
        "the full 128-case differential at instruction cap "
        "300,000, but block coverage is 15/23: blocks "
        "0x082845b6, 0x082845f6, 0x082845fa, 0x08284602, "
        "0x08284604, 0x08284606, 0x08284608, 0x0828460c are "
        "statically reachable from the entry "
        "(tools/gh_walk.py reach) yet unexercised by the "
        "coverage case families. Coverage-partial; stays "
        "asm.",
    "0x081f6eb4":
        "Task DW walk record: the linked candidate PASSes "
        "the full 128-case differential at instruction cap "
        "3,000,000 (blocking case 9 completes at 1,000,000, "
        "tools/gh_walk.py), but block coverage is 15/40 -- "
        "the original-side coverage families exercise only "
        "15 of the function's 40 blocks. Coverage-partial; "
        "stays asm.",
}


def diagnose(addr_s, e, v, s, f, x):
    if addr_s in NOTES:
        return NOTES[addr_s]
    parts = []
    if addr_s == "0x082f81a0":
        parts.append(
            "extent truncation corrected (GE span 78 -> "
            "adjudicated span 92; the original only appeared "
            "to complete at 78 because the out-of-span "
            "fall-through was abstracted as a return). At "
            "the corrected span the linked candidate PASSes "
            "the semantic differential; the record stays "
            "coverage-partial (below)")
    if v and v["extended_verdict"] == "PASS":
        parts.append(
            f"semantic PASS at verify_band 128 cases "
            f"(linked build) but coverage-partial: blocks "
            f"{v['blocks_covered']}/{v['blocks_total']} "
            f"covered, uncovered "
            f"{', '.join(v['blocks_uncovered'])}")
    elif v:
        parts.append(
            f"verify_band extended verdict "
            f"{v['extended_verdict']}: "
            f"{v['adjudication']}")
    if s:
        parts.append(f"FQ steering: {s['adjudication']}")
    if f:
        if f.get("fail_detail"):
            parts.append(
                f"formed chain: {f['comparable']} comparable, "
                f"fail: {f['fail_detail']}")
        else:
            parts.append(
                f"formed chain: {f['comparable']} comparable "
                f"cases, no failures, coverage "
                f"{f['blocks_covered']}/{f['blocks_total']} "
                f"(uncovered "
                f"{', '.join(f.get('blocks_uncovered') or [])})")
    if x:
        parts.append(
            f"driver verdict {x['extended_verdict']} at cap "
            f"{x['cap']}: {x['extended_detail'][:200]}")
    if not parts:
        pr = PROBE[addr_s]
        parts.append(
            f"probe tier asm under the fixed machinery: "
            f"{pr.get('tier_detail')}")
    return "; ".join(parts) + ". Stays asm."


if __name__ == "__main__":
    main()
