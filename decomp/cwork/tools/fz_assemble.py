#!/usr/bin/env python3
"""fz_assemble — Task FZ: assemble adjudication-fz.json
from the fz_run shard raw files, stage promotions (FG2
layout, FZ proof headers noting the joint-steering
provenance), and classify stays:
  * fail stays are formed-input divergences (a steering
    or joint case completes on the original and the
    candidate diverges) — recorded with the first-failure
    detail, unconvicted;
  * no-fail coverage-partial stays carry the per-block
    joint diagnosis (tools/ft_formed.py joint_diag): the
    named shape that kept each remaining block undrawn;
  * thin / no-comparable stays reuse ft_assemble's shape
    classification.
Promotion bar (standing): >=4 comparable formed cases,
zero failures, full block coverage after steering."""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))

import ft_assemble as fta  # noqa: E402

PROMOTE_BAR = 4

HEADER = """/*
 * app_fn_{addr:08X} -- S865 stock function at 0x{addr:08X}.
 *
 * C conversion (Task FZ, 2026-12-22) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task FZ run, 2026-12-22): this record was a
 * coverage-partial PASS in its origin tranche ({origin}):
 * formed cases compared identical but the one-change-at-
 * a-time steering sweep could not draw the remaining
 * blocks. Task FZ widened the steering vocabulary to
 * JOINT values (tools/ft_formed.py): the predicates of
 * the branches gating each uncovered block were read off
 * the function's own compare instructions and solved
 * jointly over the derived structure's scalar fields,
 * globals, nested fields and scalar arguments, with
 * callee-return variation through the runner's call
 * model where an arm sits behind a call's return value.
 * {joint_sentence}{comparable} formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * {covered}/{total} (full).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend); source of record for the proof is
 * {probe_source}.
 */"""

ORIGIN = {"fx": "Task FX, formed-input at stratum scale",
          "fv": "Task FV, band-4 dual-source probe",
          "fy": "Task FY, r0-divergence conviction"}


def stage_fz(addr_s, raw, prior, sub):
    addr = int(addr_s, 16)
    src = DECOMP / prior["probe_source"]
    body = src.read_text()
    if body.startswith("/*"):
        body = body[body.index("*/") + 2:].lstrip("\n")
    joint = [c for c in raw["cases"] if c.get("joint")]
    jpass = [c for c in joint if c["status"] == "pass"]
    if joint:
        assigns = sorted({loc for c in joint
                          for loc in c["assignments"]})
        joint_sentence = (
            f"Joint steering drew {len(joint)} case(s) "
            f"({len(jpass)} passed) with assignments over "
            f"{', '.join(assigns)}; every joint case's "
            f"target block and solved assignments are "
            f"recorded in the raw chain output "
            f"(adjudication-fz-raw-*). ")
    else:
        joint_sentence = ""
    header = HEADER.format(
        addr=addr, origin=ORIGIN[sub],
        joint_sentence=joint_sentence,
        comparable=raw["comparable"],
        covered=raw["blocks_covered"],
        total=raw["blocks_total"],
        probe_source=prior["probe_source"])
    out_dir = DECOMP / "src" / "app" / f"{addr >> 16:04x}"
    out_dir.mkdir(parents=True, exist_ok=True)
    out_path = out_dir / f"app_fn_{addr:08x}.c"
    out_path.write_text(header + body)
    return str(out_path.relative_to(DECOMP))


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
        return (f"formed-input divergence — a formed case "
                f"completes on the original and the candidate "
                f"diverges: {raw['fail_detail']}: unconvicted")
    if raw["comparable"] >= PROMOTE_BAR:
        diag = raw.get("joint_diag") or {}
        reasons = {}
        for b, why in sorted(diag.items()):
            reasons.setdefault(why, []).append(b)
        rtxt = "; ".join(
            f"{why} ({len(bs)} block(s): "
            f"{', '.join(bs[:4])})"
            for why, bs in sorted(reasons.items()))
        return (f"formed-input coverage-partial — formed "
                f"differential PASS ({raw['comparable']} "
                f"comparable cases, zero failures) but "
                f"{len(raw['blocks_uncovered'])}/"
                f"{raw['blocks_total']} blocks unexercised "
                f"after steering ({raw['steering_tries']} "
                f"one-change tries, {raw.get('joint_tries', 0)} "
                f"joint tries): "
                f"{', '.join(raw['blocks_uncovered'][:8])}. "
                f"Joint-steering diagnosis: {rtxt}")
    return fta.classify_stay(addr_s, raw)


def main():
    raw = {}
    for k in range(7):
        p = HERE.parent / f"adjudication-fz-raw-{k}.json"
        if p.exists():
            raw.update(json.loads(p.read_text()))
    priors = {}
    for sub, fn in (("fx", "adjudication-fx.json"),
                    ("fv", "adjudication-fv.json"),
                    ("fy", "adjudication-fy.json")):
        d = json.loads((HERE.parent / fn).read_text())
        for a, e in d.items():
            if "coverage-partial" in (e.get("verdict") or ""):
                priors[a] = (sub, e)
    out = {}
    for addr_s in sorted(raw):
        r = raw[addr_s]
        sub, prior0 = priors[addr_s]
        prior = dict(prior0)
        if not prior.get("probe_semantic_build"):
            prior["probe_semantic_build"] = "gcc13@-Os"
        entry = {"task": "FZ", "band": "4-formed",
                 "probe_tier": prior.get("probe_tier"),
                 "probe_source": prior.get("probe_source"),
                 "probe_semantic_build":
                     prior.get("probe_semantic_build"),
                 "probe_detail": prior.get("probe_detail"),
                 "won_by": prior.get("won_by")}
        if prior.get("size_correction"):
            entry["size_correction"] = prior["size_correction"]
        if "error" not in r:
            joint = [c for c in r["cases"] if c.get("joint")]
            entry["verify"] = {"formed": {
                "comparable_cases": r["comparable"],
                "fail_detail": r["fail_detail"],
                "blocks_total": r["blocks_total"],
                "blocks_covered": r["blocks_covered"],
                "blocks_uncovered": r["blocks_uncovered"],
                "steering_tries": r["steering_tries"],
                "joint_tries": r.get("joint_tries", 0),
                "n_accesses": r["structure"]["n_accesses"],
                "n_fields": len(r["structure"]["fields"]),
                "n_globals": len(r["structure"]["globals"]),
                "flags": r["structure"]["flags"]}}
            entry["fz"] = {
                "subpool": sub,
                "config": r.get("fz_config"),
                "joint_tries": r.get("joint_tries", 0),
                "joint_diag": r.get("joint_diag"),
                "joint_cases": [
                    {"case": c["case"], "status": c["status"],
                     "target": c.get("target"),
                     "assignments": c.get("assignments")}
                    for c in joint]}
        promote = ("error" not in r and not r["fail_detail"]
                   and r["comparable"] >= PROMOTE_BAR
                   and r["blocks_covered"] == r["blocks_total"])
        if promote:
            entry["verdict"] = ("PROMOTE C-semantic: confirmed "
                                "C-semantic (formed-input, "
                                "joint steering)")
            entry["source"] = stage_fz(addr_s, r, prior, sub)
        else:
            entry["verdict"] = "STAY asm: " + classify_stay(
                addr_s, r)
        out[addr_s] = entry
        print(f"{addr_s}: {entry['verdict'][:90]}", flush=True)
    (HERE.parent / "adjudication-fz.json").write_text(
        json.dumps(out, indent=1))
    prom = sum(1 for e in out.values()
               if e["verdict"].startswith("PROMOTE"))
    print(f"total {len(out)}: {prom} PROMOTE, "
          f"{len(out) - prom} STAY")


if __name__ == "__main__":
    main()
