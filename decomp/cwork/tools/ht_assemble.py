#!/usr/bin/env python3
"""ht_assemble — Task HT payload + staging.

Builds adjudication-ht.json in the adjudication-hm.json
shape:

- 0x081ca518: PROMOTE C-semantic from ht-raw2.json
  (folded candidate + DIRECTED_REGS directed cases;
  46 comparable, blocks 15/15). Source staged per the
  FG2 layout with an HT proof header. size_correction
  586 -> 596 (the folded unit extent).
- 0x081ca76c: STAY coverage-partial — the HM standing
  verdict (35 comparable, blocks 10/12) restated; the
  HT fold was generated and passed gates A-F but its
  adjudication is REFUSED as chain evidence: traced,
  the original side cannot execute the unit because
  the pair runner's original blob is entry-anchored
  and the unit's shared tails lie below the entry
  (ht-trace-0x081ca76c.json). No size correction: the
  census span stays 348.
- 0x081ca6f4 / 0x081ca8da: the helpers. STAY with
  their GX standings restated + the HT class note
  (mid-frame continuations of the family units; the
  unit rule converts only head rows).
- The 0x08342b1x/2x/3x/48 cluster: STAY
  no-comparable (GE) restated + the HT exclusion
  evidence (exception-dispatch stubs; screen false
  positives, not the family).
"""
import json
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"

HA_CONFIG = {
    "frame_relativize": True,
    "entry_apsr": 0,
    "joint_steering": True,
    "fw_build_fixes": True,
    "gi_ext": True,
    "joint_max_depth": 12,
    "joint_budget": 48,
    "m1": False,
    "ha_ext": True,
    "ha_production": "ha_produce table (as wired)",
    "ht_chain": "gen_band fold (declared per record, "
    "default-off) + ft_formed.DIRECTED_REGS directed "
    "entry-register cases (declared per record, "
    "default-empty)",
    "runner": "ae2run daemon (wired chain, GS/GV); no "
    "Python adjudication (maintainer directive "
    "2026-12-25)",
}

HEADER = """/*
 * app_fn_{addr:08X} -- S865 stock function at 0x{addr:08X}.
 *
 * C conversion (Task HT, 2026-12-27) -- promoted to
 * C-semantic under the no-assembly rule. Acceptance is
 * behavioural equivalence on the emulator differential
 * runner, NOT byte identity.
 * Proof (ae2_probe VMA runner via the wired ae2run
 * daemon, formed-input cases, fresh Task HT run,
 * 2026-12-27): {comparable} formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * {covered}/{total} (full; caller-region blocks of the
 * unit extent — the folded helper's blocks are inside
 * the same proof as internal blocks).
 * Mechanism: {mechanism}
 * Candidate generated locally by tools/gen_band.py
 * (sim backend, fold of the internal helper rendered
 * as internal blocks); source of record for the proof
 * is {probe_source}.
 */
"""

MECH_518 = (
    "Task HT: the record is the soft-float double "
    "multiply of the compiler FP cluster. At "
    "0x081ca534 it calls its own special-case "
    "continuation 0x081ca6f4 (own census row) under a "
    "non-AAPCS contract: the helper returns the "
    "adjusted exponents in callee-saved r4/r5 (and "
    "normalised operands in r0-r3/r6) on its bx lr "
    "path, and exits directly through the caller's "
    "frame (pop {r4,r5,r6,pc}) on the Inf/NaN/zero "
    "paths. The formed chain's AAPCS callee "
    "abstraction cannot produce those outputs — the "
    "candidate consumed drawn r4/r5 instead (traced: "
    "ht-trace-0x081ca518.json; first state divergence "
    "is the register file immediately after the call "
    "returns). The candidate therefore folds the "
    "helper into the unit [0x081ca518, 0x081ca76c) "
    "(gen_band fold, gates A-F in ht_gen.py) and the "
    "special-operand arms the ladder cannot drive "
    "(power-of-two operand, gradual-underflow shift "
    "windows, overflow) are covered by declared "
    "directed entry-register cases "
    "(ft_formed.DIRECTED_REGS). The umlal sites in "
    "the body were exonerated by Task HQ's isolation "
    "control; FP_HARD is not involved (the family is "
    "GP callee-saved state across an abstracted call, "
    "not FP registers or the build ABI).")


def stage(addr_s, prior, comparable, covered, total,
          mechanism):
    addr = int(addr_s, 16)
    src = DECOMP / prior["probe_source"]
    body = src.read_text()
    if body.startswith("/*"):
        body = body[body.index("*/") + 2:].lstrip("\n")
    header = HEADER.format(
        addr=addr, comparable=comparable,
        covered=covered, total=total,
        mechanism=mechanism,
        probe_source=prior["probe_source"])
    out_dir = DECOMP / "src" / "app" / f"{addr >> 16:04x}"
    out_dir.mkdir(parents=True, exist_ok=True)
    out_path = out_dir / f"app_fn_{addr:08x}.c"
    out_path.write_text(header + body)
    return str(out_path.relative_to(DECOMP))


def formed_block(e):
    return {
        "comparable": e.get("comparable"),
        "blocks_total": e.get("blocks_total"),
        "blocks_covered": e.get("blocks_covered"),
        "blocks_uncovered": e.get("blocks_uncovered"),
        "steering_tries": e.get("steering_tries"),
        "joint_tries": e.get("joint_tries"),
        "joint_diag": e.get("joint_diag"),
        "ha_config": HA_CONFIG,
        "ha_formed_via": "gi_formed.adjudicate_sized",
    }


def main():
    pop = {r["address"]: r for r in json.loads(
        (CW / "population-ht.json").read_text()
    )["functions"]}
    raw2 = json.loads((CW / "ht-raw2.json").read_text())
    out = {}

    # --- the promotion --------------------------------
    a = "0x081ca518"
    e = raw2[a]
    prior = pop[a]["prior"]
    entry = {
        "task": "HT",
        "census_row": True,
        "probe_source": prior["probe_source"],
        "probe_semantic_build":
            prior["probe_semantic_build"],
        "formed": formed_block(e),
        "ha_paths": {},
        "size_correction": prior["size_correction"],
        "source": stage(a, prior, e["comparable"],
                        e["blocks_covered"],
                        e["blocks_total"], MECH_518),
        "ha_mechanism": MECH_518,
        "verdict": "PROMOTE C-semantic: confirmed "
        "C-semantic (formed chain, Task HT)",
    }
    out[a] = entry

    # --- 0x081ca76c: fold refused at the chain level --
    a = "0x081ca76c"
    hm = json.loads(
        (CW / "adjudication-hm.json").read_text())[a]
    out[a] = {
        "task": "HT",
        "census_row": True,
        "probe_source": hm["probe_source"],
        "probe_semantic_build":
            hm["probe_semantic_build"],
        "formed": hm["formed"],
        "ha_paths": hm.get("ha_paths", {}),
        "verdict": (
            "STAY asm: coverage-partial (formed chain, "
            "Task HM) — 35 comparable, blocks 10/12. "
            "Task HT: same FP-cluster family as "
            "0x081ca518 (helper 0x081ca8da, non-AAPCS "
            "callee-saved results); a folded candidate "
            "was generated and passed gates A-F, but "
            "its adjudication is refused as evidence: "
            "the unit's shared tails (0x081ca6b4, "
            "0x081ca710, 0x081ca74c, 0x081ca762) lie "
            "BELOW this record's entry, outside the "
            "pair runner's entry-anchored original "
            "blob, so the original side's helper "
            "execution is truncated at the first "
            "below-blob branch and completed by the "
            "callee abstraction while the candidate "
            "executes the true tails (traced: "
            "ht-trace-0x081ca76c.json — the folded run "
            "FAILs 'case arg1=0x0: r0 differs' on "
            "exactly the special-operand cases). The "
            "fold is sound only for entry-anchored "
            "units; the HM standing above remains the "
            "verdict of record and the census span "
            "stays 348."),
    }

    # --- the helpers ----------------------------------
    out["0x081ca6f4"] = {
        "task": "HT",
        "census_row": True,
        "probe_source":
            "cwork/ht-gen/sim/fn_081ca518__081ca518.c",
        "probe_semantic_build": "gcc13@-Os",
        "formed": {"ha_config": HA_CONFIG},
        "ha_paths": {},
        "verdict": (
            "STAY asm: no-comparable (formed chain, "
            "Task GX) — no comparable formed cases; the "
            "standing divergence does not reproduce as "
            "a divergence. Task HT: this row is the "
            "special-case continuation of 0x081ca518 "
            "(its only caller), entered mid-frame under "
            "a non-AAPCS contract; it is exercised as "
            "fold-internal blocks inside 0x081ca518's "
            "unit proof (Task HT promotion) but is not "
            "itself converted — a unit promotion "
            "converts only the head row (the Task GY "
            "rule), and its standalone entry state is "
            "not an AAPCS entry state."),
    }
    out["0x081ca8da"] = {
        "task": "HT",
        "census_row": True,
        "probe_source":
            "cwork/ht-gen/sim/fn_081ca76c__081ca76c.c",
        "probe_semantic_build": "gcc13@-Os",
        "formed": {"ha_config": HA_CONFIG},
        "ha_paths": {},
        "verdict": (
            "STAY asm: coverage-partial (formed chain, "
            "Task GX) — 35 comparable cases, zero "
            "failures, coverage 1/12. Task HT: this row "
            "is the special-case continuation of "
            "0x081ca76c (its only caller), a mid-frame "
            "entry with no bx lr of its own — it "
            "branches into shared tails below the "
            "caller's entry; same family class as "
            "0x081ca6f4, and its unit's fold was refused "
            "at the chain level (see 0x081ca76c)."),
    }

    # --- the excluded exception-stub cluster ----------
    ge = json.loads(
        (CW / "adjudication-ge.json").read_text())
    for a in ("0x08342b10", "0x08342b1e", "0x08342b2c",
              "0x08342b3a", "0x08342b48"):
        g = ge[a]
        out[a] = {
            "task": "HT",
            "census_row": True,
            "probe_source": g["probe_source"],
            "probe_semantic_build":
                g["probe_semantic_build"],
            "formed": {"ha_config": HA_CONFIG},
            "ha_paths": {},
            "verdict": (
                "STAY asm: no-comparable-cases (formed "
                "chain, Task GE) — the formed seeder "
                "produced no case the original completes. "
                "Task HT: screened OUT of the FP-cluster "
                "family with evidence — this row is a "
                "Cortex-M exception-dispatch stub (mov "
                "ip, lr; bl context-save prologue "
                "0x08342a48; mov r1, #code; blx through a "
                "vector); the screen's unsaved-write "
                "signature matched the prologue, but the "
                "operative class is exception entry state "
                "(EXC_RETURN in lr/ip, stacked frame), "
                "which the formed model's entry model "
                "does not form — a different class from "
                "the FP-cluster helper contract."),
        }

    (CW / "adjudication-ht.json").write_text(
        json.dumps(out, indent=1))
    from collections import Counter
    print(len(out), "payload entries;",
          Counter(e["verdict"].split(":")[0]
                  for e in out.values()))


if __name__ == "__main__":
    main()
