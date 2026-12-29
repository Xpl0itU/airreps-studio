#!/usr/bin/env python3
"""mumw_assemble — Task MU-MW: assemble adjudication-mu-mw.json
from mu/mu-mw-raw.json (per-record solver + replay outcomes)
and the enlarged-corpus gate runs (mu/mumw-s0-gate.json,
mu/mumw-s12-gate.json).

Adapted from mu_assemble_final.py (same payload shape, same
staging + syntax check). Classes:
  converted  enlarged corpus (formed gate + Z3 seed cases)
             reaches FULL coverage, zero failures — PROMOTE
  improved   enlarged coverage higher than the standing,
             still partial — STAY asm, figures restated
  fail       a solved seed reaches a previously uncovered
             block and the candidate FAILS there — STAY asm,
             divergence recorded
All other attempted records: no row (standing untouched).
Daemon adjudication only: this script classifies and stages.
"""
import hashlib
import json
import subprocess
from pathlib import Path

HERE = Path(__file__).resolve().parent
CW = HERE.parent
DECOMP = CW.parent
SHARED = DECOMP
GCC = (DECOMP.parent.parent / "decomp-tools" /
       "arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi" /
       "bin" / "arm-none-eabi-gcc")
DATE = "2026-12-29"
CONFIG = {"frame_relativize": True, "entry_apsr": 0,
          "joint_steering": True, "fw_build_fixes": True,
          "gi_ext": True, "joint_max_depth": 12,
          "joint_budget": 48,
          "runner": "ae2run daemon v2 (admitted, gv_admit "
                    "parity 8/8 + fail probe 36/0; LN cross-"
                    "validation digit-exact); no Python "
                    "adjudication (maintainer directive "
                    "2026-12-25)",
          "solver": "Z3 guard-condition solving over the "
                    "record's modelled path condition "
                    "(mw1_solve pattern; generic symbolic "
                    "execution in tools/mumw_solve.py for "
                    "Stages 1-2, hand models in mw1_solve.py "
                    "for Stage 0)"}

HEADER = """/*
 * app_fn_{addr} -- S865 stock function at 0x{ADDR}.
 *
 * C conversion (Task MU-MW, {date}) -- promoted to
 * C-semantic under the no-assembly rule. Acceptance is
 * behavioural equivalence on the emulator differential
 * runner, NOT byte identity.
 * Proof (ae2run daemon, x86-64-v2 build admitted through
 * gv_admit, {date}): this record stood coverage-partial
 * with {nunc} uncovered block(s) after Task MU's sweep
 * (a diagnosed stay of {origin}). Task MU-MW solved the
 * guard condition of each uncovered block with Z3 over
 * the record's modelled path condition (RESULTS-MW
 * Phase 3 adopted route); the solved seeds entered as
 * ordinary ft_formed cases and replayed GREEN through
 * the daemon (run_case), each hitting its target block.
 * The full formed gate was then re-run: {comparable}
 * comparable cases in total (gate cases plus the
 * {nseeds} added seed case(s) — the comparable increase
 * over the Task MU standing is exactly those seed
 * cases), zero failures, block coverage {cov} (full).
 * Candidate generated locally by {gen};
 * source of record for the proof is
 * {cand}.
 */
"""


def stage(addr, run, prior, nseeds, comparable, cov, nunc):
    import ft_formed as ft
    cand_rel = prior["probe_source"]
    src = SHARED / cand_rel
    want = json.loads(
        (CW / "mu" / "borrowed-candidates.json")
        .read_text())[cand_rel]
    got = hashlib.sha256(src.read_bytes()).hexdigest()
    assert got == want, f"candidate hash mismatch {addr}"
    text = src.read_text()
    body = text.split("*/", 1)[1].lstrip("\n")
    gen = ("tools/gen_band.py (%s backend)"
           % ("sim" if "/sim/" in cand_rel else "nat"))
    header = HEADER.format(
        addr=addr[2:], ADDR=addr[2:].upper(), date=DATE,
        origin=run.get("origin_text", ""), nunc=nunc,
        comparable=comparable, nseeds=nseeds, cov=cov,
        gen=gen, cand=cand_rel)
    band = addr[2:6]
    out_dir = DECOMP / "src" / "app" / band
    out_dir.mkdir(parents=True, exist_ok=True)
    out_path = out_dir / f"app_fn_{addr[2:]}.c"
    out_path.write_text(header + body)
    flags = ["-mcpu=cortex-m4", "-mthumb", "-fsyntax-only",
             "-mfloat-abi=soft"]
    r = subprocess.run([str(GCC), *flags, str(out_path)],
                       capture_output=True, text=True)
    if r.returncode != 0:
        raise SystemExit(f"syntax check failed for "
                         f"{addr}:\n{r.stderr[:400]}")
    return f"src/app/{band}/app_fn_{addr[2:]}.c"


def main():
    pop = {e["address"]: e for e in json.loads(
        (CW / "mu" / "mu-mw-population.json").read_text())
        ["functions"]}
    raw = json.loads((CW / "mu" / "mu-mw-raw.json").read_text())
    rows, counts = {}, {}
    for addr, r in sorted(raw.items()):
        e = pop[addr]
        prior = e["prior"]
        gate = r.get("gate")
        enl = r.get("enlarged") or {}
        fails = [a for a in r["attempts"]
                 if a.get("replay") == "fail" and
                 a.get("target_hit")]
        if enl.get("promotion"):
            cls = "converted"
        elif fails:
            cls = "fail"
        elif gate and enl.get("union_covered",
                              0) > gate["covered"] and \
                r.get("scored"):
            cls = "improved"
        else:
            continue
        counts[cls] = counts.get(cls, 0) + 1
        nseeds = len([a for a in r["attempts"]
                      if a.get("seed")])
        npass = len([a for a in r["attempts"]
                     if a.get("replay") == "pass"])
        if cls == "converted":
            comparable = gate["comparable"] + npass
            formed = {
                "comparable": comparable,
                "blocks_total": gate["total"],
                "blocks_covered": gate["total"],
                "blocks_uncovered": [],
                "gate_comparable": gate["comparable"],
                "seed_cases": npass,
                "mumw_config": CONFIG}
            run = dict(gate, origin_text=e["origin"])
            src = stage(addr, run, prior, npass, comparable,
                        f"{gate['total']}/{gate['total']}",
                        len(e["uncovered"]))
            proof = (
                "PROMOTE C-semantic: confirmed C-semantic "
                "(formed chain + Z3 seed cases, Task MU-MW) "
                f"— coverage-partial tail standing "
                f"({e['origin']}, restated by Task MU) "
                f"completed by solved seed cases; "
                f"{comparable} comparable cases (gate "
                f"{gate['comparable']} + {npass} seed), zero "
                f"failures, coverage {gate['total']}/"
                f"{gate['total']}")
            cc = {"by": "Task MU-MW", "date": DATE,
                  "form": "C-semantic", "proof": proof,
                  "source": src}
            if prior.get("size_correction"):
                cc["size_correction"] = prior["size_correction"]
        elif cls == "fail":
            fa = fails[0]
            formed = {
                "comparable": gate["comparable"] if gate
                else e["comparable"],
                "blocks_total": gate["total"] if gate
                else e["blocks_total"],
                "blocks_covered": gate["covered"] if gate
                else e["blocks_covered"],
                "blocks_uncovered": e["uncovered"],
                "seed_target": fa["target"],
                "seed_replay": fa["replay_detail"],
                "mumw_config": CONFIG}
            cc = {"by": "Task MU-MW", "date": DATE,
                  "form": "asm",
                  "reason": "STAY asm: divergence (Z3 seed "
                            "case, Task MU-MW) — solved seed "
                            f"reaches previously uncovered "
                            f"block {fa['target']} and the "
                            f"candidate diverges there "
                            f"({fa['replay_detail']}); defect "
                            f"look owed before any corpus "
                            f"growth can certify this record"}
        else:  # improved
            comparable = gate["comparable"] + npass
            remaining = [u for u in gate["uncovered"]
                         if u not in set(enl["seed_hits"])]
            formed = {
                "comparable": comparable,
                "blocks_total": gate["total"],
                "blocks_covered": enl["union_covered"],
                "blocks_uncovered": remaining,
                "gate_comparable": gate["comparable"],
                "seed_cases": npass,
                "mumw_config": CONFIG}
            unc = ", ".join(f"'{u}'" for u in remaining)
            cc = {"by": "Task MU-MW", "date": DATE,
                  "form": "asm",
                  "reason": "STAY asm: coverage-partial "
                            "(formed chain + Z3 seed cases, "
                            f"Task MU-MW) — {comparable} "
                            f"comparable cases, zero failures, "
                            f"coverage {enl['union_covered']}/"
                            f"{gate['total']} (uncovered "
                            f"[{unc}]); seed case(s) exercised "
                            f"{len(enl['seed_hits'])} further "
                            f"block(s)"}
        rows[addr] = {
            "task": "MU-MW", "census_row": True,
            "probe_source": prior["probe_source"],
            "probe_semantic_build":
                prior["probe_semantic_build"],
            "size_correction": prior.get("size_correction"),
            "formed": formed,
            "mumw_origin": f"Task MU-MW (standing: "
                           f"{e['origin']}, via Task MU)",
            "mumw_class": cls,
            "c_conversion": cc}
    (CW / "adjudication-mu-mw.json").write_text(
        json.dumps(rows, indent=1))
    print("counts:", json.dumps(counts, indent=1))
    print("payload rows:", len(rows))


if __name__ == "__main__":
    main()
