#!/usr/bin/env python3
"""fw_assemble — Task FW: assemble adjudication-fw.json from
adjudication-fw-raw.json, stage promotions (FG2 layout, FW
proof headers), and classify stays by convicted subshape:
  * fragment exit-state (ABIEXIT): the original's abstracted
    exit carries callee-saved registers the slice wrote; a
    standalone AAPCS candidate restores them at return.
  * residual fault / nonreturn / state diff: per-record,
    with the fw-notes.json note folded in where a trace
    diagnosis exists.
  * coverage-partial / thin / no-comparable: FT shapes.
Optional fw-notes.json: {addr: note} folded into stay
verdicts and payload entries."""
import argparse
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
 * C conversion (Task FW, 2026-12-20) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task FW run, 2026-12-20): this record was one of Task FT's
 * 84 unconvicted formed-input divergences. Task FW convicted
 * the class (RESULTS-FW) and this record was re-adjudicated
 * under the fixed machinery: the candidate is built with
 * -fno-isolate-erroneous-paths-dereference and
 * -fno-delete-null-pointer-checks (GCC otherwise traps a
 * rendered dereference it can prove invalid, faulting the
 * candidate where the original completes against the
 * harness's mapped windows){surgery}{trap_note}{vma_note}. Formed-input
 * generation (tools/ft_formed.py): the input structure was
 * derived from the function's own instruction stream
 * ({structure_summary}); {comparable} formed cases completed
 * on the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * {covered}/{total} (full).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend); source of record for the proof is
 * {probe_source}.
 */"""


def vma_affected(addr_s, vma):
    v = vma.get(addr_s) or {}
    return (v.get("identical") is False
            or bool(v.get("non_ext_undefined")))


def stage_fw(addr_s, raw, prior, cls, vma=None):
    addr = int(addr_s, 16)
    src = DECOMP / prior["probe_source"]
    body = src.read_text()
    if body.startswith("/*"):
        body = body[body.index("*/") + 2:].lstrip("\n")
    flds = raw["structure"]["fields"]
    summary = (f"{raw['structure']['n_accesses']} pointer-arg "
               f"accesses, {len(flds)} arg fields, "
               f"{len(raw['structure']['globals'])} global fields")
    surgery = ("; the candidate was compiled with the Task FW "
               "2-byte assembly prefix surgery (this function's "
               "address is 2 mod 4; GAS computes literal-pool "
               "displacements for a 4-aligned section base, so "
               "the unrelocated candidate read its pool 2 bytes "
               "off)") if addr % 4 == 2 else ""
    trap_note = ("; this record's FT-era candidate contained "
                 "a GCC udf trap on a rendered dereference"
                 ) if cls.get(addr_s, {}).get("has_udf") else ""
    vma_note = ("; the candidate is built by linking its "
                "object at the function's real VMA (the "
                "cprobe.vma_bytes path the std chain uses): "
                "unlinked section extraction silently dropped "
                "this candidate's relocations, corrupting the "
                "FT-era candidate"
                ) if vma and vma_affected(addr_s, vma) else ""
    header = HEADER.format(
        addr=addr, structure_summary=summary, surgery=surgery,
        trap_note=trap_note, vma_note=vma_note,
        comparable=raw["comparable"],
        covered=raw["blocks_covered"], total=raw["blocks_total"],
        probe_source=prior["probe_source"])
    out_dir = DECOMP / "src" / "app" / f"{addr >> 16:04x}"
    out_dir.mkdir(parents=True, exist_ok=True)
    out_path = out_dir / f"app_fn_{addr:08x}.c"
    out_path.write_text(header + body)
    return str(out_path.relative_to(DECOMP))


def classify_stay(addr_s, raw, cls, notes):
    if "error" in raw:
        return (f"tooling error during FW re-adjudication "
                f"({raw['error']}): unconvicted, re-run owed")
    fd = raw["fail_detail"]
    diag = raw.get("fw_diag", {})
    diag_fc = raw.get("fw_diag_fc", {}) or {}
    span = raw.get("fw_span", {})
    note = notes.get(addr_s)
    suffix = f" FW trace note: {note}" if note else ""
    if fd is None:
        return fta.classify_stay(addr_s, raw)
    if "Invalid instruction" in fd:
        return (f"formed-input divergence — candidate still "
                f"faults after the Task FW fixes: {fd}." +
                suffix)
    if "did not return" in fd:
        return (f"formed-input divergence — candidate still "
                f"does not return after the Task FW fixes: "
                f"{fd}." + suffix)
    # Fragment+stack variant: register diffs confined to
    # candidate-restored callee-saved registers, memory equal,
    # and the original exits with SP below the candidate's by
    # a multiple of 4 (the slice pushed words its
    # out-of-span continuation owns).
    for d in (diag, diag_fc):
        diffs = d.get("diffs") or []
        if d.get("sp_diff") and not d.get("mem_diff") \
                and all(x.startswith("r") and
                        4 <= int(x[1:]) <= 11 for x in diffs) \
                and d.get("orig_sp") and d.get("cand_sp"):
            o_sp = int(d["orig_sp"], 16)
            c_sp = int(d["cand_sp"], 16)
            if o_sp < c_sp and (c_sp - o_sp) % 4 == 0:
                regs = (f" ({', '.join(diffs)})" if diffs
                        else "")
                return (
                    f"formed-input divergence convicted as "
                    f"the fragment exit-state shape with a "
                    f"stack component — the adjudicated span "
                    f"is a mid-function slice: register diffs "
                    f"are confined to candidate-restored "
                    f"callee-saved registers{regs}, memory "
                    f"compares equal, and the original exits "
                    f"with SP {c_sp - o_sp} bytes below the "
                    f"candidate's — the slice pushes "
                    f"{(c_sp - o_sp) // 4} word(s) it never "
                    f"pops, because its continuation outside "
                    f"the census span owns the frame. A "
                    f"standalone compiled AAPCS candidate "
                    f"cannot express either component. Not "
                    f"convertible standalone; the record "
                    f"belongs to its parent function's "
                    f"extent. Unpromoted by shape, not by "
                    f"candidate defect." + suffix)
    # Pure fragment: use whichever diag (all-zero or the
    # failing case) carries the abiexit proof.
    if not diag.get("abiexit") and diag_fc.get("abiexit"):
        diag = diag_fc
    mreg = re.search(r"r(\d+) differs", fd)
    if diag.get("abiexit") and not diag.get("mem_diff") \
            and (mreg is None or
                 f"r{mreg.group(1)}" in
                 diag.get("diffs", [])):
        diffs = diag.get("diffs", [])
        vals = diag.get("orig_exit_r4_11", [])
        ent = diag.get("entry_r4_11", [])
        pairs = []
        for rn in diffs:
            i = int(rn[1:]) - 4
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
            f"the runner's callee abstraction its exit state "
            f"carries callee-saved register writes "
            f"({'; '.join(pairs)}) that a standalone compiled "
            f"AAPCS candidate cannot express (it restores "
            f"callee-saved registers to entry at return; the "
            f"candidate's render is otherwise faithful — "
            f"the FT/FW formed cases differ ONLY in those "
            f"registers). Not convertible standalone; the "
            f"record belongs to its parent function's "
            f"extent. Unpromoted by shape, not by candidate "
            f"defect." + suffix)
    return (f"formed-input divergence — state differs after "
            f"the Task FW fixes: {fd}." + suffix)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default="adjudication-fw.json")
    args = ap.parse_args()
    raw = json.loads((HERE.parent / "adjudication-fw-raw.json")
                     .read_text())
    cls = {}
    cp = HERE.parent / "fw-classify.json"
    if cp.exists():
        cls = json.loads(cp.read_text())
    notes = {}
    np_ = HERE.parent / "fw-notes.json"
    if np_.exists():
        notes = json.loads(np_.read_text())
    vma = {}
    vp = HERE.parent / "fw-vma-scan.json"
    if vp.exists():
        vma = json.loads(vp.read_text())
    priors = {}
    for f in ("adjudication-fq.json", "adjudication-fr.json",
              "adjudication-fs.json"):
        d = json.loads((HERE.parent / f).read_text())
        for a in raw:
            if a in d:
                priors[a] = d[a]
    out = {}
    for addr_s in sorted(raw):
        r = raw[addr_s]
        prior = priors[addr_s]
        entry = {"task": "FW", "band": "4-formed",
                 "probe_tier": prior.get("probe_tier"),
                 "probe_source": prior.get("probe_source"),
                 "probe_semantic_build":
                     prior.get("probe_semantic_build"),
                 "probe_detail": prior.get("probe_detail")}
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
            entry["fw"] = {
                "vma_affected": vma_affected(addr_s, vma),
                "base_candidate_udf":
                    cls.get(addr_s, {}).get("has_udf"),
                "base_candidate_poolmis":
                    cls.get(addr_s, {}).get("poolmis"),
                "addr_mod4": int(addr_s, 16) % 4,
                "diag": r.get("fw_diag"),
                "diag_fc": r.get("fw_diag_fc"),
                "span": r.get("fw_span")}
        promote = ("error" not in r and not r["fail_detail"]
                   and r["comparable"] >= PROMOTE_BAR
                   and r["blocks_covered"] == r["blocks_total"])
        if promote:
            fixes = []
            if cls.get(addr_s, {}).get("has_udf"):
                fixes.append("GCC udf-trap suppression")
            if int(addr_s, 16) % 4 == 2:
                fixes.append("literal-pool placement surgery")
            if vma_affected(addr_s, vma):
                fixes.append("VMA link build (relocations "
                             "applied)")
            entry["verdict"] = (
                "PROMOTE C-semantic: confirmed C-semantic "
                "(formed-input, Task FW fixed machinery"
                + (f" — {'; '.join(fixes)}" if fixes else "")
                + ")")
            entry["source"] = stage_fw(addr_s, r, prior, cls,
                                       vma)
        else:
            entry["verdict"] = "STAY asm: " + classify_stay(
                addr_s, r, cls, notes)
        out[addr_s] = entry
        print(f"{addr_s}: {entry['verdict'][:90]}", flush=True)
    (HERE.parent / args.out).write_text(json.dumps(out, indent=1))
    prom = sum(1 for e in out.values()
               if e["verdict"].startswith("PROMOTE"))
    print(f"total {len(out)}: {prom} PROMOTE, "
          f"{len(out) - prom} STAY")


if __name__ == "__main__":
    main()
