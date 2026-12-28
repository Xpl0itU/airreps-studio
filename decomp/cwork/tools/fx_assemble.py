#!/usr/bin/env python3
"""fx_assemble — Task FX: assemble adjudication-fx.json
from the fx_run shard raw files, stage promotions (FG2
layout, FX proof headers noting the formed-input
provenance), and classify stays:
  * no-fail stays reuse ft_assemble.classify_stay (its
    zero-comparable branch names the seeder ceiling
    shapes; coverage-partial and thin shapes unchanged);
  * fail stays first get the FW fragment exit-state
    check (pure / +stack component) from the fx_diag
    diagnostics — a mid-function slice is extent-merger
    material, not a divergence;
  * remaining fails are formed-input divergences with
    the first-failure detail, unconvicted.
Promotion bar (standing): >=4 comparable formed cases,
zero failures, full block coverage after steering."""
import json
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))

import ft_formed as ft  # noqa: E402
import ft_assemble as fta  # noqa: E402

PROMOTE_BAR = 4

HEADER = """/*
 * app_fn_{addr:08X} -- S865 stock function at 0x{addr:08X}.
 *
 * C conversion (Task FX, 2026-12-21) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task FX run, 2026-12-21): this record was one of the
 * 2,552 band-4 rows whose original faulted / never
 * returned on the flat synthetic inputs of Task FV's
 * dual-source probe (no-comparable-cases). Formed-input
 * generation (tools/ft_formed.py, Task FT's mechanism at
 * stratum scale): the input structure was derived from
 * the function's own instruction stream
 * ({structure_summary}); pointer arguments were seeded
 * with self-consistent formed buffers (pointer fields at
 * formed sub-buffers, scalar/count fields at small
 * profile values, counts matching touched extents,
 * global state fields seeded by absolute pokes where the
 * function's contract reads them). The candidate was
 * built with the Task FW fixes enabled
 * (-fno-isolate-erroneous-paths-dereference and
 * -fno-delete-null-pointer-checks, so GCC does not trap
 * a rendered dereference it can prove invalid; the
 * 2-mod-4 literal-pool prefix surgery where the address
 * requires it; and the VMA link build, so relocations
 * are applied instead of silently dropped by unlinked
 * section extraction). {comparable} formed cases
 * completed on the original and compared identical on
 * the candidate (r0, r4-r11, SP, non-stack memory);
 * cases where the original faulted or did not return
 * were discarded as malformed, never counted. Block
 * coverage {covered}/{total} (full).
 * Candidate of record from Task FV's dual-source probe
 * (winning source: {won_by}); source of record for the
 * proof is {probe_source}.
 */"""


def stage_fx(addr_s, raw, prior):
    addr = int(addr_s, 16)
    src = DECOMP / prior["probe_source"]
    body = src.read_text()
    if body.startswith("/*"):
        body = body[body.index("*/") + 2:].lstrip("\n")
    flds = raw["structure"]["fields"]
    summary = (f"{raw['structure']['n_accesses']} pointer-arg "
               f"accesses, {len(flds)} arg fields, "
               f"{len(raw['structure']['globals'])} global fields")
    header = HEADER.format(
        addr=addr, structure_summary=summary,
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


def classify_fail(addr_s, raw):
    """Fail stays: fragment exit-state first (FW §shape 4),
    then per-record divergence."""
    fd = raw["fail_detail"]
    diag = raw.get("fw_diag", {}) or {}
    span = raw.get("fw_span", {}) or {}
    diffs = diag.get("diffs") or []
    # fragment + stack component
    if diag.get("sp_diff") and not diag.get("mem_diff") \
            and diffs and all(x.startswith("r") and
                              4 <= int(x[1:]) <= 11
                              for x in diffs) \
            and diag.get("orig_sp") and diag.get("cand_sp"):
        o_sp = int(diag["orig_sp"], 16)
        c_sp = int(diag["cand_sp"], 16)
        if o_sp < c_sp and (c_sp - o_sp) % 4 == 0:
            return (
                f"formed-input divergence convicted as the "
                f"fragment exit-state shape with a stack "
                f"component — the adjudicated span is a "
                f"mid-function slice: register diffs are "
                f"confined to candidate-restored callee-saved "
                f"registers ({', '.join(diffs)}), memory "
                f"compares equal, and the original exits "
                f"with SP {c_sp - o_sp} bytes below the "
                f"candidate's — the slice pushes "
                f"{(c_sp - o_sp) // 4} word(s) it never pops, "
                f"because its continuation outside the census "
                f"span owns the frame. A standalone compiled "
                f"AAPCS candidate cannot express either "
                f"component. Not convertible standalone; the "
                f"record belongs to its parent function's "
                f"extent. Unpromoted by shape, not by "
                f"candidate defect.")
    # pure fragment exit-state
    mreg = re.search(r"r(\d+) differs", fd or "")
    if diag.get("abiexit") and not diag.get("mem_diff") \
            and (mreg is None or
                 f"r{mreg.group(1)}" in diffs):
        vals = diag.get("orig_exit_r4_11", [])
        ent = diag.get("entry_r4_11", [])
        pairs = []
        for rn in diffs:
            i = int(rn[1:]) - 4
            if 0 <= i < len(vals):
                pairs.append(f"{rn}: entry {ent[i]} -> exit "
                             f"{vals[i]}")
        ret = span.get("has_restoring_return")
        shape = ("the span contains no restoring return "
                 "(pop {..pc} / bx lr) — its exits are "
                 "out-of-span branches or fall-through"
                 if ret is False else
                 "the changed registers are not restored on "
                 "the exit path the formed cases take")
        return (
            f"formed-input divergence convicted as the "
            f"fragment exit-state shape — the adjudicated "
            f"span is a mid-function slice: {shape}; under "
            f"the runner's callee abstraction its exit "
            f"state carries callee-saved register writes "
            f"({'; '.join(pairs)}) that a standalone "
            f"compiled AAPCS candidate cannot express (it "
            f"restores callee-saved registers to entry at "
            f"return; the candidate's render is otherwise "
            f"faithful — the formed cases differ ONLY in "
            f"those registers). Not convertible standalone; "
            f"the record belongs to its parent function's "
            f"extent. Unpromoted by shape, not by candidate "
            f"defect.")
    if diag.get("diffs") == ["r0"] and not diag.get("mem_diff") \
            and not diag.get("sp_diff"):
        return (f"formed-input divergence — return-value "
                f"shape: on the diagnostic formed case the "
                f"candidate and the original agree on "
                f"memory, SP and the callee-saved registers "
                f"and differ only in r0, the return value "
                f"({fd}): unconvicted")
    if "Invalid instruction" in (fd or ""):
        sub = "candidate faults (invalid instruction)"
    elif "did not return" in (fd or ""):
        sub = "candidate does not return at the raised cap"
    else:
        sub = "state differs"
    return (f"formed-input divergence — a formed case "
            f"completes on the original and the candidate "
            f"diverges ({sub}): {fd}: unconvicted")


def classify_stay(addr_s, raw):
    if "error" in raw:
        if "per-record timeout" in raw["error"]:
            return (f"probe-timeout — the formed-input "
                    f"adjudication did not finish on the "
                    f"per-record timeout ({raw['error']}): "
                    f"cap-bound execution inside the "
                    f"adjudication, not candidate size; "
                    f"unconvicted")
        if "undefined symbol" in raw["error"]:
            return (f"candidate-build ceiling — the "
                    f"candidate references a compiler-runtime "
                    f"helper symbol the VMA link build does "
                    f"not bind ({raw['error']}; only "
                    f"ext_<addr> callees and the record's own "
                    f"func_ self-call are bound), so no "
                    f"candidate bytes could be built and no "
                    f"formed adjudication was possible: a "
                    f"named tooling ceiling, not a candidate "
                    f"defect")
        if "UcError" in raw["error"]:
            return (f"tooling error during formed "
                    f"adjudication ({raw['error']}): the "
                    f"emulator raised inside the adjudication "
                    f"path; deterministic on re-run; "
                    f"unconvicted, re-run owed")
        return (f"tooling error during formed adjudication "
                f"({raw['error']}): unconvicted, re-run owed")
    if raw["fail_detail"]:
        return classify_fail(addr_s, raw)
    return fta.classify_stay(addr_s, raw)


def main():
    raw = {}
    for k in range(3):
        p = HERE.parent / f"adjudication-fx-raw-{k}.json"
        if p.exists():
            raw.update(json.loads(p.read_text()))
    fv = json.loads((HERE.parent / "adjudication-fv.json")
                    .read_text())
    cls = {}
    cp = HERE.parent / "fx-classify.json"
    if cp.exists():
        cls = json.loads(cp.read_text())
    cov = {}
    cvp = HERE.parent / "fx-cov.json"
    if cvp.exists():
        cov = json.loads(cvp.read_text())
    out = {}
    for addr_s in sorted(raw):
        r = raw[addr_s]
        prior = dict(fv[addr_s])
        if not prior.get("probe_semantic_build"):
            prior["probe_semantic_build"] = "gcc13@-Os"
        entry = {"task": "FX", "band": "4-formed",
                 "probe_tier": prior.get("probe_tier"),
                 "probe_source": prior.get("probe_source"),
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
            entry["fx"] = {
                "ceiling_shape":
                    cls.get(addr_s, {}).get("ceiling_shape"),
                "fragment_risk":
                    cls.get(addr_s, {}).get("fragment_risk"),
                "diag": r.get("fw_diag"),
                "span": r.get("fw_span")}
        promote = ("error" not in r and not r["fail_detail"]
                   and r["comparable"] >= PROMOTE_BAR
                   and r["blocks_covered"] == r["blocks_total"])
        if promote:
            entry["verdict"] = ("PROMOTE C-semantic: confirmed "
                                "C-semantic (formed-input)")
            entry["source"] = stage_fx(addr_s, r, prior)
        else:
            entry["verdict"] = "STAY asm: " + classify_stay(
                addr_s, r)
            if "coverage-partial" in entry["verdict"] \
                    and addr_s in cov:
                cv = cov[addr_s]
                entry["verdict"] += (
                    f" Static reachability (tools/fx_cov.py): "
                    f"{cv['reachable_in_span']}/"
                    f"{cv['uncovered']} uncovered blocks are "
                    f"reachable in-span — the ceiling is "
                    f"steering reach (the steering sweep "
                    f"varies one input at a time), not dead "
                    f"code; {cv['static_unreachable']} "
                    f"statically unreachable in-span.")
            if "error" in r and \
                    not fv[addr_s].get("probe_semantic_build"):
                entry["verdict"] = (
                    "STAY asm: candidate-invalid — the "
                    "candidate of record from Task FV does "
                    "not compile under the Task FW fixed "
                    "build either (compiler error in the "
                    "raw entry), so no formed adjudication "
                    "was possible")
        out[addr_s] = entry
        print(f"{addr_s}: {entry['verdict'][:90]}", flush=True)
    (HERE.parent / "adjudication-fx.json").write_text(
        json.dumps(out, indent=1))
    prom = sum(1 for e in out.values()
               if e["verdict"].startswith("PROMOTE"))
    print(f"total {len(out)}: {prom} PROMOTE, "
          f"{len(out) - prom} STAY")


if __name__ == "__main__":
    main()
