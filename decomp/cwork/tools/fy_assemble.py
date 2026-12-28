#!/usr/bin/env python3
"""fy_assemble — Task FY: assemble adjudication-fy.json
from adjudication-fy-raw.json, stage promotions (FG2
layout, FY proof headers naming the convicted shape and
the mechanism that carries the record), and classify
stays:
  * coverage-partial PASS stays: the record's convicted
    shape is named; the ceiling is steering reach.
  * the 5 still-failing records carry their individual
    RESULTS-FY diagnoses (fy-notes.json, written from the
    trace evidence in fy-classify.json / fy-diag2.json).
Promotion bar (standing): >=4 comparable formed cases,
zero failures, full block coverage after steering."""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))

PROMOTE_BAR = 4

HEADER = """/*
 * app_fn_{addr:08X} -- S865 stock function at 0x{addr:08X}.
 *
 * C conversion (Task FY, 2026-12-21) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task FY run, 2026-12-21): this record was one of the 84
 * Task FX formed-input divergence stays. Task FY convicted
 * the class (RESULTS-FY) and this record was re-adjudicated
 * under the fixed machinery: the candidate is built with
 * the Task FW fixes (GCC udf-trap suppression flags, the
 * 2-mod-4 literal-pool prefix surgery where the address
 * requires it, and the VMA link build), and the compare
 * runs under the Task FY environment -- {mechanism}
 * Formed-input generation (tools/ft_formed.py): the input
 * structure was derived from the function's own instruction
 * stream ({structure_summary}); {comparable} formed cases
 * completed on the original and compared identical on the
 * candidate under that compare (r0, r4-r11, SP, non-stack
 * memory, with the frame-pointer rule above where it
 * applies); cases where the original faulted or did not
 * return were discarded as malformed, never counted.
 * Block coverage {covered}/{total} (full).
 * Candidate of record from Task FV's dual-source probe
 * (winning source: {won_by}); source of record for the
 * proof is {probe_source}.
 */"""

MECH_FRAME = (
    "the std chain's Task DY frame-pointer relativization "
    "is applied in the formed compare (a case passes iff "
    "SP matches exactly and every differing compared "
    "register / non-stack memory word is a pointer into "
    "the stack window on both sides, translated by one "
    "constant delta), and the entry APSR is declared 0 on "
    "both sides. This record's convicted shape is the "
    "frame-delta shape: in Task FX its exit state differed "
    "from the candidate's only by stack-window pointers "
    "translated by the single delta {delta} (the compiled "
    "candidate's frame sits deeper than the original's); "
    "FX's formed compare never applied the DY rule.")
MECH_APSR = (
    "the entry APSR is declared 0 on both sides (ae2_probe "
    "_run_vma entry_apsr), and the Task DY frame-pointer "
    "relativization is available in the formed compare. "
    "This record's convicted shape is the entry-flag "
    "shape: the original consumes the APSR before setting "
    "it (an IT block after an abstracted call), so under "
    "Unicorn's reset APSR (0x40000000, Z=1) it took the "
    "flag arm the candidate render -- whose simulated "
    "flags initialise to zero, and whose behaviour is "
    "entry-APSR-invariant -- does not take. Declaring the "
    "entry APSR runs the original in the environment the "
    "render models.")
MECH_LR = (
    "the candidate is regenerated with the Task FI "
    "ENTRY_REGS declaration (tools/gen_band.py): the "
    "render seeds lr_ from the runner's entry-register "
    "page, whose tenth word is the entry LR "
    "(VMA_SENTINEL|1), instead of initialising it to 0; "
    "the Task DY frame-pointer relativization is "
    "available in the formed compare and the entry APSR "
    "is declared 0 on both sides. This record's convicted "
    "shape is the entry-LR escape: the function stores "
    "its entry LR into compared memory, where Task FX's "
    "candidate stored its render's zero-initialised lr_ "
    "(stored word 0x70000001 vs 0x00000000 on the "
    "diagnostic case). The regenerated source of record "
    "is {er_source} (the Task FV source was "
    "{orig_source}).")


def stage_fy(addr_s, raw, prior, shape, delta, er_source):
    addr = int(addr_s, 16)
    src = DECOMP / prior["probe_source"]
    body = src.read_text()
    if body.startswith("/*"):
        body = body[body.index("*/") + 2:].lstrip("\n")
    flds = raw["structure"]["fields"]
    summary = (f"{raw['structure']['n_accesses']} pointer-arg "
               f"accesses, {len(flds)} arg fields, "
               f"{len(raw['structure']['globals'])} global fields")
    if shape == "entry-lr":
        mech = MECH_LR.format(er_source=er_source,
                              orig_source=prior["fy_orig_source"])
    elif shape == "apsr":
        mech = MECH_APSR
    else:
        mech = MECH_FRAME.format(delta=delta)
    header = HEADER.format(
        addr=addr, structure_summary=summary, mechanism=mech,
        comparable=raw["comparable"],
        covered=raw["blocks_covered"],
        total=raw["blocks_total"],
        won_by=prior.get("won_by") or "gen_band",
        probe_source=prior["probe_source"])
    out_dir = DECOMP / "src" / "app" / f"{addr >> 16:04x}"
    out_dir.mkdir(parents=True, exist_ok=True)
    out_path = out_dir / f"app_fn_{addr:08x}.c"
    out_path.write_text(header + body)
    return str(out_path.relative_to(DECOMP))


NOTES = {
    "0x081cd740":
        "candidate-placement clobber of an adjacent inline "
        "table — the function loads a 64-bit constant pair "
        "via adr+ldrd from a table sitting past the census "
        "span (0x081cd770 / 0x081cd778); the original reads "
        "the image's table (exit r0 0x6be367ff = the image "
        "word 0x6be36800 at 0x081cd778, minus 1), while the "
        "92-byte compiled candidate (48-byte span) "
        "overwrites that range with its own code and reads "
        "its own bytes back (exit r0 0xd3081eff). A "
        "placement artefact of candidate length, not a "
        "render error and not a compare-rule shape: the "
        "render is faithful wherever the table survives. "
        "Individually diagnosed; stays asm.",
    "0x08237b24":
        "frame-pointer escape at sub-word granularity — "
        "the function stores the low byte of its frame "
        "pointer (add r0, sp, #8 -> 0x20007fb8, byte 0xb8) "
        "through a pool-loaded global pointer into the "
        "0x14000000 window; the candidate stores its own "
        "frame byte (0xb0). The Task DY rule's soundness "
        "conditions work on whole words (both values stack "
        "pointers at one delta) and exclude a byte escape "
        "by design — the other three bytes at that address "
        "are seeded window content, identical on both "
        "sides, so no word-level pointer pair exists. "
        "Individually diagnosed; stays asm.",
    "0x082af7fc":
        "frame-delta-mediated data read — the return value "
        "is a byte loaded through an address computed from "
        "the frame pointer (add r3, sp, #0x18; add.w r4, "
        "r3, r4, lsr #1; ldrsb r0, [r4, #-0x14]) into "
        "demand-seeded memory. The two sides' addresses "
        "differ by the frame delta, so they read different "
        "seeded bytes (original 0x7d, candidate 0x12 on "
        "case arg1=0x0 at its true index). The differing "
        "value is data, not a pointer; the Task DY rule "
        "does not apply and is not extended to data. "
        "Individually diagnosed; stays asm.",
    "0x0821ed08":
        "Task FV Ghidra-backend candidate defect — on the "
        "diagnostic case the original exits r0 = "
        "0x03fffff1 (a pool-loaded constant) while the "
        "adapted Ghidra candidate exits r0 = 0x0821e000 "
        "(the page base of the function's own address: a "
        "DAT_/address artefact of the decompile render). "
        "The candidate of record is FV's Ghidra winner, "
        "not the gen_band render; the defect is in that "
        "candidate, not in the formed chain. Individually "
        "diagnosed; stays asm.",
    "0x082c08c0":
        "Task FV Ghidra-backend candidate defect — the "
        "original's shared exit applies uxth r0, r4 "
        "(traced: ... 0x082c08e0 bl (abstracted), "
        "0x082c0918 uxth r0, r4, pop {r4, pc}), returning "
        "0x3c00 on the diagnostic case; the adapted "
        "Ghidra candidate returns the unmasked "
        "0x30003c00 — its render of the merged exit block "
        "dropped the uxth. The candidate of record is "
        "FV's Ghidra winner; the defect is in that "
        "candidate, not in the formed chain. Individually "
        "diagnosed; stays asm.",
}


def classify_stay(addr_s, raw, shape, delta):
    if "error" in raw:
        return (f"tooling error during FY re-adjudication "
                f"({raw['error']}): unconvicted, re-run owed")
    fd = raw["fail_detail"]
    if fd is None:
        # formed PASS, coverage-partial (or thin)
        shp = {
            "frame": "the frame-delta shape (Task DY "
                     "relativization; FX diag-case delta "
                     f"{delta})",
            "apsr": "the entry-flag shape (declared entry "
                    "APSR 0)",
            "entry-lr": "the entry-LR escape shape (Task FI "
                        "ENTRY_REGS candidate)",
        }.get(shape, shape)
        if raw["comparable"] >= PROMOTE_BAR:
            return (
                f"formed-input divergence convicted as "
                f"{shp}; re-adjudicated under the Task FY "
                f"machinery the record is a formed "
                f"differential PASS ({raw['comparable']} "
                f"comparable cases, zero failures) but "
                f"coverage-partial after steering "
                f"({raw['blocks_covered']}/"
                f"{raw['blocks_total']} blocks; uncovered: "
                f"{', '.join(raw['blocks_uncovered'])}) — "
                f"the ceiling is steering reach (the "
                f"one-change-at-a-time sweep vocabulary), "
                f"not a candidate defect. Stays asm on "
                f"coverage, with the divergence itself "
                f"convicted.")
        return (
            f"formed-input divergence convicted as {shp}; "
            f"re-adjudicated under the Task FY machinery "
            f"the record passes its comparable cases "
            f"({raw['comparable']}, zero failures) but "
            f"below the 4-case promotion bar and/or "
            f"coverage-partial "
            f"({raw['blocks_covered']}/{raw['blocks_total']}"
            f") — thin evidence, recorded as a stay.")
    note = NOTES.get(addr_s)
    if note:
        return ("formed-input divergence — individually "
                "diagnosed (Task FY): " + note)
    return (f"formed-input divergence — still diverges "
            f"after the Task FY fixes: {fd}: unconvicted")


def main():
    raw = json.loads((HERE.parent / "adjudication-fy-raw.json")
                     .read_text())
    fv = json.loads((HERE.parent / "adjudication-fv.json")
                    .read_text())
    fx = json.loads((HERE.parent / "adjudication-fx.json")
                    .read_text())
    cls = json.loads((HERE.parent / "fy-classify.json")
                     .read_text())
    dg2 = json.loads((HERE.parent / "fy-diag2.json")
                     .read_text())
    ENTRY_LR = {"0x0824274c", "0x0833ef0c", "0x0833f2ac",
                "0x08346f84", "0x08347138", "0x083472a4",
                "0x08362428"}
    out = {}
    for addr_s in sorted(raw):
        r = raw[addr_s]
        prior = dict(fv[addr_s])
        if not prior.get("probe_semantic_build"):
            prior["probe_semantic_build"] = "gcc13@-Os"
        shape = cls.get(addr_s, {}).get("shape")
        if addr_s in dg2 and dg2[addr_s].get("shape"):
            shape = dg2[addr_s]["shape"]
        if addr_s in ENTRY_LR:
            shape = "entry-lr"
        delta = cls.get(addr_s, {}).get("frame_delta")
        er_source = r.get("fy_prior_source") \
            if addr_s in ENTRY_LR else None
        entry = {"task": "FY", "band": "4-formed",
                 "probe_tier": prior.get("probe_tier"),
                 "probe_source": (er_source or
                                  prior.get("probe_source")),
                 "probe_semantic_build":
                     prior.get("probe_semantic_build"),
                 "probe_detail": prior.get("probe_detail"),
                 "won_by": prior.get("won_by")}
        if prior.get("size_correction"):
            entry["size_correction"] = prior["size_correction"]
        if "error" not in r:
            entry["verify"] = {"formed": {
                "comparable_cases": r["comparable"],
                "fail_detail": r["fail_detail"],
                "blocks_total": r["blocks_total"],
                "blocks_covered": r["blocks_covered"],
                "blocks_uncovered": r["blocks_uncovered"],
                "steering_tries": r["steering_tries"],
                "n_accesses": r["structure"]["n_accesses"],
                "n_fields": len(r["structure"]["fields"]),
                "n_globals": len(r["structure"]["globals"]),
                "flags": r["structure"]["flags"]}}
            entry["fy"] = {
                "shape": shape,
                "frame_delta": delta,
                "fx_diag": fx[addr_s].get("fx", {}).get("diag"),
                "diag": r.get("fy_diag"),
                "span": r.get("fy_span"),
                "entryregs_source": er_source,
                "orig_probe_source":
                    prior.get("probe_source")
                    if addr_s in ENTRY_LR else None}
        promote = ("error" not in r and not r["fail_detail"]
                   and r["comparable"] >= PROMOTE_BAR
                   and r["blocks_covered"] == r["blocks_total"])
        if promote:
            mech = {"frame": "Task DY frame-pointer "
                             "relativization",
                    "apsr": "declared entry-APSR environment",
                    "entry-lr": "Task FI ENTRY_REGS entry-LR "
                                "model (regenerated candidate)"}[shape]
            entry["verdict"] = (
                "PROMOTE C-semantic: confirmed C-semantic "
                f"(formed-input, Task FY fixed machinery — "
                f"{mech})")
            stage_prior = dict(prior)
            stage_prior["probe_source"] = entry["probe_source"]
            stage_prior["fy_orig_source"] = \
                fv[addr_s].get("probe_source")
            entry["source"] = stage_fy(addr_s, r, stage_prior,
                                       shape, delta, er_source)
        else:
            entry["verdict"] = "STAY asm: " + classify_stay(
                addr_s, r, shape, delta)
        out[addr_s] = entry
        print(f"{addr_s}: {entry['verdict'][:90]}", flush=True)
    (HERE.parent / "adjudication-fy.json").write_text(
        json.dumps(out, indent=1))
    prom = sum(1 for e in out.values()
               if e["verdict"].startswith("PROMOTE"))
    print(f"total {len(out)}: {prom} PROMOTE, "
          f"{len(out) - prom} STAY")


if __name__ == "__main__":
    main()
