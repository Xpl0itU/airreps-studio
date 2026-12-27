#!/usr/bin/env python3
"""hm_assemble — Task HM payload + staging.

Builds adjudication-hm.json from the HM sweep raws
(hm-item1/2/3v/4/4b-raw.json; later sweeps win per
record) in the adjudication-hb.json shape, and stages
promotion sources per the FG2 layout with an HM proof
header. Records whose verdict is ERROR or that were
never run are NOT payload entries (named in
RESULTS-HM instead).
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
    "ha_production": "ha_produce with Task HM coupled "
    "callee-store productions",
    "hm_chain": "gen_band flag-model fix (item 1); "
    "cand_sp_shift frame-base alignment (item 2); "
    "coupled solver + getter modelling (item 3); "
    "block-map callees declaration (item 4)",
    "runner": "ae2run daemon (wired chain, GS/GV; "
    "rebuilt + GV-admitted for HM); no Python "
    "adjudication (maintainer directive 2026-12-25)",
}

HEADER = """/*
 * app_fn_{addr:08X} -- S865 stock function at 0x{addr:08X}.
 *
 * C conversion (Task HM, 2026-12-27) -- promoted to
 * C-semantic under the no-assembly rule. Acceptance is
 * behavioural equivalence on the emulator differential
 * runner, NOT byte identity.
 * Proof (ae2_probe VMA runner via the wired ae2run
 * daemon, formed-input cases, fresh Task HM run,
 * 2026-12-27): {comparable} formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * {covered}/{total} (full).
 * Mechanism: {mechanism}
 * Candidate generated locally by tools/gen_band.py
 * (sim backend); source of record for the proof is
 * {probe_source}.
 */
"""

RAW_ORDER = ["hm-item1-raw.json", "hm-item2-raw.json",
             "hm-item3v-raw.json", "hm-item4-raw.json",
             "hm-item4b-raw.json"]
POP_ORDER = ["population-hm1.json",
             "population-hm2.json",
             "population-hm3v.json",
             "population-hm4.json",
             "population-hm4b.json"]

MECHANISM = {
    "0x08223954": "Task HM item 2: the record's two "
    "deciding joint cases draw incoming stack arguments "
    "whose pokes previously landed D=1048 bytes above "
    "the slots the compiled candidate reads (its "
    "_frame + FRAME_PAD sat below the entry SP by the "
    "prologue depth); with cand_sp_shift frame-base "
    "alignment the draws are delivered and every case "
    "passes. Item 5's caller-reachability question for "
    "this record's two remaining sites is discharged "
    "by the promotion: the deciding cases cover them "
    "under the caller productions in the HA table.",
    "0x082174a8": "Task HM item 3: deciding cases call "
    "a global getter through a veneer; the drawn "
    "return was previously materialised as a bare "
    "call-model value the original never produces. "
    "The getter is now modelled from its body "
    "(_getter_model): the draw is materialised as a "
    "poke at the getter's RAM global and the declared "
    "callee executes on both sides.",
    "0x081e412c": "Task HM item 4: under the fuller "
    "block-map callees declaration the record's "
    "previously undeclared callees are declared to "
    "both runners and the formed cases close.",
}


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


def main():
    raw = {}
    for f in RAW_ORDER:
        d = json.loads((CW / f).read_text())
        raw.update(d)
    pop = {}
    for f in POP_ORDER:
        d = json.loads((CW / f).read_text())
        for r in d["functions"]:
            pop[r["address"]] = r
    out = {}
    staged = []
    for addr_s in sorted(raw):
        e = raw[addr_s]
        v = e["verdict"]
        if v == "ERROR":
            continue
        rec = pop[addr_s]
        prior = rec.get("prior") or rec
        paths = {k: val for k, val in
                 (e.get("ha_paths") or {}).items()
                 if not k.startswith("__")}
        entry = {
            "task": "HM",
            "hm_item": rec.get("hm_item"),
            "census_row": e.get("census_row", True),
            "probe_source": prior["probe_source"],
            "probe_semantic_build":
                prior["probe_semantic_build"],
            "formed": {
                "comparable": e.get("comparable"),
                "blocks_total": e.get("blocks_total"),
                "blocks_covered": e.get("blocks_covered"),
                "blocks_uncovered":
                    e.get("blocks_uncovered"),
                "steering_tries": e.get("steering_tries"),
                "joint_tries": e.get("joint_tries"),
                "joint_diag": e.get("joint_diag"),
                "ha_config": HA_CONFIG,
                "ha_formed_via":
                    "gi_formed.adjudicate_sized",
            },
            "ha_paths": paths,
        }
        sc = prior.get("size_correction")
        if sc:
            entry["size_correction"] = sc
        if v == "C-semantic":
            mechanism = MECHANISM.get(
                addr_s,
                "promoted under the Task HM chain "
                "(see RESULTS-HM for the item census "
                "this record belongs to).")
            entry["source"] = stage(
                addr_s, prior, e.get("comparable"),
                e.get("blocks_covered"),
                e.get("blocks_total"), mechanism)
            entry["ha_mechanism"] = mechanism
            entry["verdict"] = (
                "PROMOTE C-semantic: confirmed "
                "C-semantic (formed chain, Task HM)")
            staged.append(addr_s)
        elif v == "FAIL":
            entry["verdict"] = (
                "STAY asm: divergence CONVICTED "
                "(formed chain, Task HM) — "
                + str(e.get("fail_detail"))[:300])
        elif v == "no-comparable":
            entry["verdict"] = (
                "STAY asm: no-comparable (formed "
                "chain, Task HM)")
        else:
            entry["verdict"] = (
                "STAY asm: coverage-partial (formed "
                f"chain, Task HM) — "
                f"{e.get('comparable')} comparable, "
                f"blocks {e.get('blocks_covered')}/"
                f"{e.get('blocks_total')}")
        out[addr_s] = entry
    (CW / "adjudication-hm.json").write_text(
        json.dumps(out, indent=1))
    from collections import Counter
    print(len(out), "payload entries;",
          Counter(e["verdict"].split(":")[0]
                  for e in out.values()))
    print("staged promotions:", staged)


if __name__ == "__main__":
    main()
