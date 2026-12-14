#!/usr/bin/env python3
"""stage_recovery_ca — Task CA landing step.

Reads the merged probe results (results-band2.json), the Task CA
re-adjudications (adjudication-recovery-ca.json) and the AR staged
list, then:

  * stages every recovered conversion into
    src/<module-dir>/<symbol>__<addr>.c with a Task CA proof header
    (stage_band.py conventions);
  * updates the ledger c_conversion record of every function the
    CA pass re-adjudicated — C-semantic with proof + coverage for
    the recovered, asm with the CA outcome appended to the reason
    (and a structured ca_recovery field) for the rest;
  * writes cwork/staged-recovery-ca.json (addr -> staged path).

Usage: stage_recovery_ca.py [--dry-run]
"""
import json
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"
DATE = "2026-12-14"
RESULTS = "decomp/cwork/results-band2.json"
CA_RESULTS = "decomp/cwork/adjudication-recovery-ca.json"

DRY = "--dry-run" in sys.argv


def main():
    merged = json.loads((CW / "results-band2.json").read_text())
    funcs = merged["functions"]
    ca = json.loads((CW / "adjudication-recovery-ca.json").read_text())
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

    for addr_s, r in sorted(ca.items()):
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
            proof = (
                f"semantic PASS under callee-return steering "
                f"(Task CA, {DATE}): full basic-block coverage "
                f"({r['blocks_total']}/{r['blocks_total']} blocks: "
                f"the Task AR 328-case set plus steered runs) and "
                f"steered differential agreement — "
                f"{r['diff_compared']} compared cases (coverage-"
                f"contributing steered cases, identity-plan and "
                f"per-target random-plan sets), original vs "
                f"candidate identical on r0/r4-r11/SP/non-stack "
                f"memory under identical steering plans; on top of "
                f"the Task AR 128-case unsteered PASS. Steering "
                f"model: r0 at a call exit is a function of the "
                f"callee target and its occurrence count only; "
                f"runner carries the Task CA top-page guard "
                f"(0xFFFFF000 demand-map refusal).")
            if r.get("frame_delta") is not None:
                proof += (
                    f" Frame-address caveat (as in Task AR's "
                    f"adjudication category): in "
                    f"{r['diff_caveat_cases']} compared cases the "
                    f"only divergence is r0 holding the function's "
                    f"own frame address (stack window) echoed "
                    f"through the callee abstraction, with a "
                    f"constant orig-cand delta of "
                    f"{r['frame_delta']:#x} (frame-layout "
                    f"difference); r4-r11, SP and all non-stack "
                    f"memory identical in those cases too.")
            cov = (f"basic-block coverage {r['blocks_total']}/"
                   f"{r['blocks_total']} blocks over the AR "
                   f"328-case set + {r['coverage_runs']} steered "
                   f"coverage runs (Task CA)")
            hdr = ["/*",
                   f" * Conversion proof (Task CA, {DATE}): "
                   f"C-semantic — {proof}",
                   " * Proof tools: decomp/cwork/tools/"
                   "steer_recovery.py (+ ae2_probe.py, "
                   "verify_band.py for the Task AR basis); record: "
                   f"{CA_RESULTS}.",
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
                            "by": "Task CA", "date": DATE,
                            "results": CA_RESULTS})
            counts["recovered"] += 1
        else:
            unc = ", ".join(r.get("uncovered_after", []))
            gating = r.get("gating", {})
            tried = (f"{len(r.get('directed_plans', []))} directed "
                     f"plans (per uncovered block, from register-"
                     f"provenance analysis) + constant/per-target/"
                     f"occurrence steering over "
                     f"{r['coverage_runs']} coverage runs")
            if r["verdict"].startswith("stays asm: steered "
                                       "differential FAIL"):
                reason = (
                    f"Steered differential FAIL (Task CA, {DATE}): "
                    f"{r.get('diff_fail')}. The candidate agrees "
                    f"with the original under the unsteered "
                    f"callee-stub model (Task AR 128-case PASS) but "
                    f"diverges once callee return values are "
                    f"steered, so the conversion is not proven "
                    f"under the fuller model and the function "
                    f"stays asm. (Task AR record: "
                    f"{old.get('reason', '')})")
            else:
                reason = (
                    f"{old.get('reason', '')} [Task CA recovery "
                    f"({DATE}): re-adjudicated with callee-return "
                    f"steering — {tried}; blocks still unexercised: "
                    f"{unc}; gating: " +
                    "; ".join(f"{b}: {gating.get(b, '')}"
                              for b in r.get("uncovered_after", [])) +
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
                            "by": "Task AR + Task CA", "date": DATE,
                            "results": CA_RESULTS,
                            "ca_recovery": {
                                "verdict": r["verdict"],
                                "uncovered_after":
                                    r.get("uncovered_after", []),
                                "gating": gating,
                                "coverage_runs":
                                    r.get("coverage_runs"),
                                "diff_compared":
                                    r.get("diff_compared"),
                                "diff_fail": r.get("diff_fail")}})
            counts["stays asm"] += 1

    if not DRY:
        (CW / "staged-recovery-ca.json").write_text(
            json.dumps(staged, indent=1))
        (DECOMP / "ledger.json").write_text(
            json.dumps(ledger, indent=1))
    print(counts, "staged:", len(staged), "dry" if DRY else "written")


if __name__ == "__main__":
    main()
