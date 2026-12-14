#!/usr/bin/env python3
"""stage_cp — Task CP landing step.

Reads the candidate records (results-band2.json for the Task CA
population, results-band3.json for the Task CO band), the Task CP
re-adjudications (adjudication-cp.json, merged by the driver
runs), then:

  * stages every recovered conversion into
    src/<module-dir>/<symbol>__<addr>.c with a Task CP proof
    header (stage_band.py conventions);
  * updates the ledger c_conversion record of every function the
    CP pass re-adjudicated — C-semantic with proof + coverage for
    the recovered, asm with the CP outcome appended to the reason
    (and a structured cp_recovery field) for the rest;
  * writes cwork/staged-cp.json (addr -> staged path).

Usage: stage_cp.py [--dry-run]
"""
import json
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"
DATE = "2026-12-14"
CP_RESULTS = "decomp/cwork/adjudication-cp.json"

DRY = "--dry-run" in sys.argv


def seed_summary(r):
    seeds = r.get("seeds") or []
    if not seeds:
        return ""
    roots = []
    for s in seeds[:1]:
        for n in s.get("nodes", []):
            roots.append(n.get("bind") or n.get("root"))
    return (" Valid-object seeds placed: " + "; ".join(roots) +
            " (object graph derived from the function's own "
            "dereference offsets; see the adjudication record for "
            "the full construction).")


def main():
    funcs = {}
    for name in ("results-band2.json", "results-band3.json"):
        m = json.loads((CW / name).read_text())
        for a, rec in m["functions"].items():
            funcs.setdefault(a, rec)
    cp = json.loads((CW / "adjudication-cp.json").read_text())
    names = json.loads((DECOMP / "names.json").read_text())
    mods = json.loads((DECOMP / "src/modules.json").read_text())
    modfns = mods["functions"]
    ledger = json.loads((DECOMP / "ledger.json").read_text())
    led = ledger["functions"]

    staged = {}
    counts = {"recovered": 0, "stays asm": 0}

    def symbol_for(addr_s):
        ent = names.get(addr_s)
        if ent and ent.get("name"):
            nm = ent["name"]
            suffix = "__" + addr_s[2:]
            if nm.endswith(suffix):
                return nm[: -len(suffix)]
            return nm
        return f"func_{addr_s[2:]}"

    def record(addr_s, rec):
        key = None
        for k in (addr_s, str(int(addr_s, 16))):
            if k in led:
                key = k
                break
        if key is None:
            for k, row in led.items():
                if row.get("address") == int(addr_s, 16):
                    key = k
                    break
        if key is None:
            raise KeyError(f"ledger row not found for {addr_s}")
        led[key]["c_conversion"] = rec

    def ledger_row(addr_s):
        for k, row in led.items():
            if row.get("address") == int(addr_s, 16):
                return row
        return {}

    for addr_s, r in sorted(cp.items()):
        if "verdict" not in r:
            continue
        rec = funcs[addr_s]
        old = ledger_row(addr_s).get("c_conversion", {})
        if r["verdict"] == "recovered C-semantic":
            sym = symbol_for(addr_s)
            ment = modfns.get(addr_s, {})
            moddir = str(Path(ment.get("file", "unassigned/x.S"))
                         .parent)
            out_rel = f"src/{moddir}/{sym}__{addr_s[2:]}.c"
            out_path = DECOMP / out_rel
            src_path = Path(rec["source"])
            if not src_path.is_absolute():
                src_path = DECOMP / src_path
            text = src_path.read_text()
            head_end = text.index("*/") + 2
            header, body = text[:head_end], text[head_end:]
            listing = [l for l in header.splitlines()
                       if re.match(r"\s\*\s+0x[0-9a-f]{8}\s", l)]
            solved = [f"{b}: {note}" for b, note in
                      (r.get("solver") or {}).items()
                      if note.startswith("solved")]
            proof = (
                f"semantic PASS under callee-return steering "
                f"with Task CP coverage machinery ({DATE}): full "
                f"basic-block coverage ({r['blocks_total']}/"
                f"{r['blocks_total']} blocks: the prior case sets "
                f"plus Task CP runs) and steered differential "
                f"agreement — {r['diff_compared']} compared cases, "
                f"original vs candidate identical on r0/r4-r11/"
                f"SP/non-stack memory under identical plans. "
                f"Machinery: valid-object seeds (objects "
                f"synthesised from the function's own dereference "
                f"patterns at controlled addresses) and "
                f"combination-aware directed search (path-condition "
                f"conjunctions solved as a unit, with execution-"
                f"guided backtracking)." +
                seed_summary(r) +
                ((" Solved conjunctions: " + "; ".join(solved) +
                  ".") if solved else ""))
            if r.get("frame_delta") is not None:
                proof += (
                    f" Frame-address caveat: in "
                    f"{r['diff_caveat_cases']} compared cases the "
                    f"only divergence is r0 holding the function's "
                    f"own frame address echoed through the callee "
                    f"abstraction, with a constant orig-cand delta "
                    f"of {r['frame_delta']:#x}; r4-r11, SP and all "
                    f"non-stack memory identical in those cases "
                    f"too.")
            cov = (f"basic-block coverage {r['blocks_total']}/"
                   f"{r['blocks_total']} blocks (prior sets + "
                   f"{r['coverage_runs']} Task CP coverage runs)")
            hdr = ["/*",
                   f" * Conversion proof (Task CP, {DATE}): "
                   f"C-semantic — {proof}",
                   " * Proof tools: decomp/cwork/tools/"
                   "cp_recovery.py (+ steer_recovery.py, "
                   "ae2_probe.py); record: "
                   f"{CP_RESULTS}.",
                   f" * {sym} — S865 CM4 image, flash "
                   f"{addr_s.upper().replace('X', 'x')}, "
                   f"{rec['size']} bytes.",
                   f" * Module: {ment.get('module', 'unassigned')}"
                   f" [{ment.get('attribution', 'unassigned')}]."
                   " Names registry: names.json.",
                   f" * Generated by decomp/cwork/tools/"
                   f"gen_band.py ({rec['backend']} backend) from "
                   "the byte-identical original."]
            if listing:
                hdr.append(" *")
                hdr.append(" * Original disassembly:")
                hdr.extend(listing)
            hdr.append(" */")
            body = body.replace(f"func_{addr_s[2:]}(", f"{sym}(", 1)
            new_text = "\n".join(hdr) + body
            if not DRY:
                out_path.parent.mkdir(parents=True, exist_ok=True)
                out_path.write_text(new_text)
            staged[addr_s] = out_rel
            record(addr_s, {"form": "C-semantic", "source": out_rel,
                            "proof": proof, "coverage": cov,
                            "by": "Task CP", "date": DATE,
                            "results": CP_RESULTS})
            counts["recovered"] += 1
        else:
            unc = ", ".join(r.get("uncovered_after", []))
            blockers = r.get("solver", {})
            tried = (f"valid-object seeds + combination-aware "
                     f"directed search over "
                     f"{r['coverage_runs']} coverage runs")
            if r["verdict"].startswith("stays asm: steered "
                                       "differential FAIL"):
                reason = (
                    f"Steered differential FAIL (Task CP, {DATE}): "
                    f"{r.get('diff_fail')}. The candidate agrees "
                    f"under the prior models but diverges under "
                    f"the Task CP steered differential, so the "
                    f"conversion is not proven and the function "
                    f"stays asm. (Prior record: "
                    f"{old.get('reason', '')})")
            else:
                reason = (
                    f"{old.get('reason', '')} [Task CP recovery "
                    f"({DATE}): re-adjudicated with {tried}; "
                    f"blocks still unexercised: {unc}; blockers: " +
                    "; ".join(f"{b}: {blockers.get(b, '')}"
                              for b in
                              r.get("uncovered_after", [])) +
                    ".]")
                if r.get("diff_fail") is None and \
                        r.get("diff_compared", 0) >= 6:
                    reason += (
                        f" The steered differential itself "
                        f"agrees ({r['diff_compared']} compared "
                        f"cases)"
                        + (f", modulo the frame-address caveat "
                           f"(constant r0 stack-address delta "
                           f"{r['frame_delta']:#x}, "
                           f"{r['diff_caveat_cases']} cases)"
                           if r.get("frame_delta") is not None
                           else "")
                        + " — coverage is the only remaining "
                          "gap.")
            record(addr_s, {"form": "asm", "reason": reason,
                            "by": (old.get("by", "") +
                                   " + Task CP").strip(" +"),
                            "date": DATE,
                            "results": CP_RESULTS,
                            "cp_recovery": {
                                "verdict": r["verdict"],
                                "uncovered_after":
                                    r.get("uncovered_after", []),
                                "gating": r.get("gating", {}),
                                "solver": blockers,
                                "coverage_runs":
                                    r.get("coverage_runs"),
                                "diff_compared":
                                    r.get("diff_compared"),
                                "diff_fail": r.get("diff_fail")}})
            counts["stays asm"] += 1

    if not DRY:
        (CW / "staged-cp.json").write_text(
            json.dumps(staged, indent=1))
        (DECOMP / "ledger.json").write_text(
            json.dumps(ledger, indent=1))
    print(counts, "staged:", len(staged), "dry" if DRY else "written")


if __name__ == "__main__":
    main()
