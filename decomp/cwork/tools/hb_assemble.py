#!/usr/bin/env python3
"""hb_assemble — Task HB stage-2 payload + staging.

Builds adjudication-hb.json from hb-pool-raw.json in
the adjudication-ha.json shape, and stages promotion
sources per the FG2 layout with an HB proof header.
A promotion whose passing cases draw a depth-2/3
produced stack location names the full producing
path (every hop + the store) in its payload
ha_mechanism AND in the staged source header.
"""
import json
import re
import sys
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
    "ha_production": "ha_produce depth-1 + depth-2/3 "
    "callee-store chasing (Task HB; RESULTS-HB §1)",
    "runner": "ae2run daemon (wired chain, GS/GV); "
    "no Python adjudication (maintainer directive "
    "2026-12-25)",
}

HEADER = """/*
 * app_fn_{addr:08X} -- S865 stock function at 0x{addr:08X}.
 *
 * C conversion (Task HB, 2026-12-26) -- promoted to
 * C-semantic under the no-assembly rule. Acceptance is
 * behavioural equivalence on the emulator differential
 * runner, NOT byte identity.
 * Proof (ae2_probe VMA runner via the wired ae2run
 * daemon, formed-input cases, fresh Task HB run,
 * 2026-12-26): {comparable} formed cases completed on
 * the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * {covered}/{total} (full).
 * HA production (tools/ha_produce.py): {mechanism}
 * Candidate generated locally by tools/gen_band.py
 * (sim backend); source of record for the proof is
 * {probe_source}.
 */
"""


def parse_stackarg(key):
    m = re.fullmatch(r"stackarg\+(-?0x[0-9a-f]+)", key)
    if not m:
        return None
    return int(m.group(1), 16)


def used_classes(entry):
    """Production classes actually drawn by passing
    cases: subset of {entry, stack-arg, depth-1,
    depth-2, depth-3} + the deep paths used."""
    paths = entry.get("ha_paths") or {}
    classes = set()
    deep_paths = []
    for c in entry.get("cases") or []:
        if c.get("status") != "pass":
            continue
        for key in (c.get("assignments") or {}):
            if key.startswith("entry"):
                classes.add("entry")
                continue
            eoff = parse_stackarg(key)
            if eoff is None:
                continue
            p = paths.get(f"S:{eoff}")
            if p is None:
                continue
            if "depth-3" in p:
                classes.add("depth-3")
                if p not in deep_paths:
                    deep_paths.append(p)
            elif "depth-2" in p:
                classes.add("depth-2")
                if p not in deep_paths:
                    deep_paths.append(p)
            elif "stores [arg" in p:
                classes.add("depth-1")
            elif "stores [sp" in p:
                classes.add("stack-arg")
    return classes, deep_paths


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
    raw = json.loads((CW / "hb-pool-raw.json")
                     .read_text())
    pop = {r["address"]: r for r in json.loads(
        (CW / "population-hb.json").read_text())
        ["functions"]}
    priors = {}
    for i in (0, 1):
        for f in (f"gu-formed-raw-{i}.json",
                  f"gw-formed-raw-{i}.json"):
            d = json.loads((CW / f).read_text())
            rows = d.values() if isinstance(d, dict) else d
            for r in rows:
                priors[r["address"]] = r.get("verdict")
    out = {}
    for addr_s in sorted(raw):
        e = raw[addr_s]
        rec = pop[addr_s]
        prior = rec["prior"]
        classes, deep_paths = used_classes(e)
        paths = {k: v for k, v in
                 (e.get("ha_paths") or {}).items()
                 if not k.startswith("__")}
        entry = {
            "task": "HB",
            "pool_origin": "Task GU/GW provenance pool "
            "(RESULTS-HA §7 derivation, hb_population.py)",
            "census_row": e.get("census_row", True),
            "probe_source": prior["probe_source"],
            "probe_semantic_build":
                prior["probe_semantic_build"],
            "formed": {
                "comparable": e.get("comparable"),
                "blocks_total": e.get("blocks_total"),
                "blocks_covered":
                    e.get("blocks_covered"),
                "blocks_uncovered":
                    e.get("blocks_uncovered"),
                "steering_tries":
                    e.get("steering_tries"),
                "joint_tries": e.get("joint_tries"),
                "joint_diag": e.get("joint_diag"),
                "ha_config": HA_CONFIG,
                "ha_formed_via":
                    "gi_formed.adjudicate_sized",
            },
            "ha_paths": paths,
        }
        v = e["verdict"]
        if v == "C-semantic":
            mech_bits = []
            if classes:
                mech_bits.append(
                    "deciding cases drew produced "
                    "locations of class(es): "
                    + ", ".join(sorted(classes)))
            for p in deep_paths:
                mech_bits.append(
                    f"producing path: {p}")
            if not mech_bits:
                mech_bits.append(
                    "no HA production table entry was "
                    "drawn by the deciding cases; the "
                    "promotion rests on the formed chain "
                    "with HA_EXT enabled (transport forms "
                    "and/or produced locations in "
                    "non-deciding cases)")
            mechanism = ". ".join(mech_bits) + "."
            entry["source"] = stage(
                addr_s, prior, e.get("comparable"),
                e.get("blocks_covered"),
                e.get("blocks_total"), mechanism)
            entry["ha_mechanism"] = mechanism
            entry["verdict"] = (
                "PROMOTE C-semantic: confirmed "
                "C-semantic (formed chain + HA/HB "
                "production, Task HB)")
        elif v == "FAIL":
            note = ""
            if priors.get(addr_s) == "FAIL":
                note = "; pre-existing GU/GW FAIL, " \
                    "unchanged"
            entry["verdict"] = (
                f"STAY asm: FAIL (formed chain, "
                f"Task HB){note}")
        elif v == "coverage-partial":
            entry["verdict"] = (
                f"STAY asm: coverage-partial (formed "
                f"chain, Task HB) — coverage "
                f"{e.get('blocks_covered')}/"
                f"{e.get('blocks_total')}")
        elif v == "no-comparable":
            entry["verdict"] = (
                "STAY asm: no-comparable (formed "
                "chain, Task HB)")
        else:
            entry["verdict"] = (
                f"STAY asm: {v} (formed chain, "
                f"Task HB) — {e.get('error', '')}")
        out[addr_s] = entry
    (CW / "adjudication-hb.json").write_text(
        json.dumps(out, indent=1, sort_keys=True))
    from collections import Counter
    print("payload rows:", len(out))
    print(Counter(
        "PROMOTE" if e["verdict"].startswith("PROMOTE")
        else e["verdict"].split("—")[0].strip()
        for e in out.values()))


if __name__ == "__main__":
    main()
