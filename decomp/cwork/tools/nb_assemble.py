#!/usr/bin/env python3
"""nb_assemble — Programme NB Stage 1 (NB-B batch): assemble
adjudication-nb2.json from nb-formed-raw.json over
population-nb.json (coverage-partial, exactly 2 uncovered
blocks, Task MU's 735-record population excluded by address).

Outcome classes (LN taxonomy, against the standing figures
carried in the population):
  converted        verdict C-semantic — PROMOTE (none in
                   this batch; handled if it ever occurs)
  improved         more blocks covered than standing
  coverage-worse   fewer blocks covered
  frontier-moved   same covered count, different uncovered set
  refreshed        same coverage, figures re-derived
  fail             the daemon convicts the candidate
  error            persistent run error — NO row

Daemon adjudication only: this script classifies; it
adjudicates nothing. Daemon cross-validation for this batch:
0x081cc090 re-derived at 29 comparable, 12/12 and 0x081cf478
at 36 comparable, 3/3 — both digit-exact against their ledger
standings (xval-nb-raw.json).
"""
import json
from pathlib import Path

HERE = Path(__file__).resolve().parent
CW = HERE.parent
DATE = "2026-12-29"
NB_CONFIG = {"frame_relativize": True, "entry_apsr": 0,
             "joint_steering": True, "fw_build_fixes": True,
             "gi_ext": True, "joint_max_depth": 12,
             "joint_budget": 48,
             "runner": "ae2run daemon (wired chain, GS/GV); "
                       "no Python adjudication (maintainer "
                       "directive 2026-12-25)",
             "daemon_md5": "28db555cf5830b5206031c602b34e7a5",
             "daemon_xval": "0x081cc090 29 comparable 12/12 and "
                            "0x081cf478 36 comparable 3/3, both "
                            "digit-exact vs ledger standings"}


def classify(old, run):
    v = run["verdict"]
    if v == "ERROR":
        return "error"
    if v == "FAIL":
        return "fail"
    if v == "C-semantic":
        return "converted"
    if v == "no-comparable":
        return "no-comparable"
    oc, nc = old["blocks_covered"], run["blocks_covered"]
    if oc is not None:
        if nc > oc:
            return "improved"
        if nc < oc:
            return "coverage-worse"
    if old.get("comparable") is not None and \
            old["comparable"] == run["comparable"]:
        return "identical"
    return "refreshed"


def stay_reason(run):
    unc = ", ".join(f"'{u}'" for u in run["blocks_uncovered"])
    return (f"STAY asm: coverage-partial (formed chain, "
            f"Task NB re-run of the exactly-2-uncovered tail, "
            f"MU population excluded) — "
            f"{run['comparable']} comparable cases, zero "
            f"failures, coverage "
            f"{run['blocks_covered']}/{run['blocks_total']} "
            f"(uncovered [{unc}]); joint steering drew "
            f"{run['joint_tries']} case(s)")


def main():
    pop = {e["address"]: e for e in json.loads(
        (CW / "population-nb.json").read_text())["functions"]}
    raw = json.loads((CW / "nb-formed-raw.json").read_text())
    assert set(raw) == set(pop), (
        f"raw/pop mismatch: {len(raw)} vs {len(pop)}")
    rows, errors, counts = {}, [], {}
    for addr, run in sorted(raw.items()):
        e = pop[addr]
        old = e["old_formed"]
        cls = classify(old, run)
        counts[cls] = counts.get(cls, 0) + 1
        if cls == "identical":
            continue
        if cls == "error":
            errors.append({"address": addr,
                           "error": run.get("error")})
            continue
        prior = e["prior"]
        formed = {
            "comparable": run.get("comparable"),
            "blocks_total": run.get("blocks_total"),
            "blocks_covered": run.get("blocks_covered"),
            "blocks_uncovered": run.get("blocks_uncovered"),
            "steering_tries": run.get("steering_tries"),
            "joint_tries": run.get("joint_tries"),
            "joint_diag": run.get("joint_diag"),
            "nb_config": NB_CONFIG}
        row = {"task": "NB", "census_row": True,
               "probe_source": prior["probe_source"],
               "probe_semantic_build":
                   prior["probe_semantic_build"],
               "size_correction": prior["size_correction"],
               "formed": formed,
               "nb_origin": f"Task NB re-run (standing: "
                            f"{e['origin']})",
               "nb_class": cls, "nb_old_formed": old}
        if cls == "converted":
            row["c_conversion"] = {
                "by": "Task NB", "date": DATE,
                "form": "C-semantic",
                "proof": "PROMOTE C-semantic: confirmed "
                         "C-semantic (formed chain, Task NB) "
                         f"— {formed['comparable']} comparable "
                         f"cases, zero failures, coverage "
                         f"{formed['blocks_covered']}/"
                         f"{formed['blocks_total']}",
                "source": prior["probe_source"]}
        elif cls == "fail":
            row["c_conversion"] = {
                "by": "Task NB", "date": DATE, "form": "asm",
                "reason": "STAY asm: divergence CONVICTED "
                          "(formed chain, Task NB) — "
                          + str(run.get("fail_detail"))
                          + f"; {run['comparable']} comparable "
                          f"cases, coverage "
                          f"{run['blocks_covered']}/"
                          f"{run['blocks_total']}"}
        else:
            row["c_conversion"] = {
                "by": "Task NB", "date": DATE, "form": "asm",
                "reason": stay_reason(run)}
        rows[addr] = row
    out = CW / "adjudication-nb2.json"
    out.write_text(json.dumps(rows, indent=1))
    print("counts:", counts)
    print("rows:", len(rows), "errors:", len(errors))
    if errors:
        (CW / "nb-errors.json").write_text(
            json.dumps(errors, indent=1))
        print("errors written to nb-errors.json")


if __name__ == "__main__":
    main()
