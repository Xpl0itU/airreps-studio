#!/usr/bin/env python3
"""gz_assemble — Task GZ: stage promoted unit sources and
assemble adjudication-gz.json from assign-gz.json +
gz-run.json (+ gy-run.json for the units GZ reused).

Accounting (GY's rule, applied uniformly): a unit
promotion converts only rows whose bytes the unit's proof
actually exercised — the head row itself when the head is
a census row, plus members lying inside the promoted
unit's exercised reachable set ONLY where the run's block
coverage is full (the formed bar already requires full
coverage, so a promoted unit's members inside its span
convert with it; members outside the exercised blocks do
not occur under a full-coverage promotion).
Class (a) rows are dissolution candidates — evidence
only. Class (b) members of stayed units stay with the
unit evidence. Class (c) rows stay with oracle evidence.
Run with the decomp-tools venv python.
"""
import json
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"
REGION = (0x08313424, 0x083394e0)
DATE = "2026-12-26"

pop = json.loads((CW / "population-gy.json").read_text())["rows"]
asg = json.loads((CW / "assign-gz.json").read_text())
run = json.loads((CW / "gz-run.json").read_text())
gyrun = json.loads((CW / "gy-run.json").read_text())
led = json.loads((DECOMP / "ledger.json").read_text())


def form(a):
    return (led[a].get("c_conversion") or {}).get("form") \
        if a in led else None


def reason(a):
    return (led[a].get("c_conversion") or {}).get("reason", "") \
        if a in led else ""


def unit_run(key):
    if key in run:
        return run[key], "GZ"
    if key in gyrun:
        return gyrun[key], "GY"
    return None, None


# ---- stage promoted unit sources ------------------------------
staged = {}
for key, u in sorted(asg["units"].items()):
    r, src_task = unit_run(key)
    if not r or r["outcome"] != "PROMOTE":
        continue
    head_s, span = u["head"], u["span"]
    raw = r["raw"]
    tag = head_s[2:]
    probe_entry = json.loads(
        (CW / ("gz-probe" if src_task == "GZ" else "gy-probe")
         / f"res-{tag}-{span}.json").read_text()
        )["functions"][head_s]
    body = (DECOMP / probe_entry["source"]).read_text()
    if body.startswith("/*"):
        body = body[body.index("*/") + 2:].lstrip("\n")
    st = raw["structure"]
    summary = (f"{st['n_accesses']} pointer-arg accesses, "
               f"{len(st['fields'])} arg fields, "
               f"{len(st['globals'])} global fields")
    header = f"""/*
 * app_fn_{tag} -- S865 stock function at {head_s}.
 *
 * C conversion (Task GZ, {DATE}) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task GZ run, {DATE}): this unit's extent was established
 * by the Task GZ extent oracle (fused call-graph / Ghidra /
 * address-taken / reachable-closure evidence, calibrated at
 * 95.6% exact-or-8 agreement against 7,222 proven spans;
 * see RESULTS-GZ) at span {span} B, replacing the census
 * extent. Adjudicated with the full standing fix set (Task
 * FW build fixes, Task FY FRAME_RELATIVIZE + ENTRY_APSR=0,
 * Task FZ joint steering). Formed-input generation
 * (tools/ft_formed.py): the input structure was derived
 * from the function's own instruction stream ({summary});
 * {raw['comparable']} formed cases completed on the
 * original and compared identical on the candidate (r0,
 * r4-r11, SP, non-stack memory); cases where the original
 * faulted or did not return were discarded as malformed,
 * never counted. Block coverage
 * {raw['blocks_covered']}/{raw['blocks_total']} (full).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend) from the original bytes; see
 * adjudication-gz.json for the full proof record.
 */

"""
    band = head_s[2:6]
    dst = DECOMP / "src" / "app" / band / f"app_fn_{tag}.c"
    dst.parent.mkdir(parents=True, exist_ok=True)
    dst.write_text(header + body)
    staged[key] = f"src/app/{band}/app_fn_{tag}.c"
    print("staged", dst)

promoted_units = {k for k in staged}
promoted_heads = {asg["units"][k]["head"] for k in promoted_units}

adj = {}

# ---- unit head rows (promotions; heads in population are
# handled in the population loop below as well) -------------
for key in sorted(promoted_units):
    u = asg["units"][key]
    head_s = u["head"]
    r, _t = unit_run(key)
    raw = r["raw"]
    adj[head_s] = {
        "task": "GZ", "band": "fragment-oracle",
        "census_row": head_s in led,
        "verdict": (
            f"PROMOTE C-semantic (Task GZ): unit {key} "
            f"adjudicated at the extent-oracle span "
            f"({u['span']} B; oracle confidence "
            f"{u['oracle_confidence']}) on the wired chain "
            f"(formed, GC fix set): {raw['comparable']} "
            f"comparable cases, block coverage "
            f"{raw['blocks_covered']}/{raw['blocks_total']}, "
            f"zero failures. The head row promotes on this "
            f"proof."),
        "source": staged[key],
        "formed": {"comparable": raw["comparable"],
                   "blocks_covered": raw["blocks_covered"],
                   "blocks_total": raw["blocks_total"],
                   "fail_detail": raw["fail_detail"]},
        "gz_class": "unit-head-promotion",
        "gz_unit": key,
        "prior_reason": reason(head_s)}

# ---- population rows ------------------------------------------
for a_s, v in sorted(pop.items()):
    if a_s in adj:
        continue
    a = int(a_s, 16)
    base = {"task": "GZ", "band": "fragment-oracle",
            "census_row": True,
            "prior_reason": reason(a_s),
            "gy_source_set": v["source_set"]}
    rec = asg["rows"][a_s]
    cls = rec["gz_class"]
    if cls == "a-dissolution-candidate":
        base.update(
            gz_class="a-dissolution-candidate",
            gz_container=rec.get("container"),
            verdict=(
                "STAY asm: dissolution candidate (Task GZ) "
                "— fragment exit-state slice lying inside "
                f"the adjudicated span of promoted unit "
                f"{rec.get('container')}; its bytes are "
                "covered by that unit's existing proof, so "
                "no separate conversion is possible or "
                "needed. Dissolution is the maintainer's "
                "decision; GZ records evidence only and "
                "dissolves nothing."))
        adj[a_s] = base
        continue
    if cls == "b-unit":
        key = rec["unit"]
        u = asg["units"][key]
        r, src_task = unit_run(key)
        outc = r["outcome"]
        if outc == "PROMOTE":
            raw = r["raw"]
            base.update(
                gz_class="b-unit-member-converted",
                gz_unit=key,
                verdict=(
                    f"PROMOTE C-semantic (Task GZ): converted "
                    f"as a member of unit {key}, promoted at "
                    f"full standard in the Task {src_task} run "
                    f"({raw['comparable']} comparable cases, "
                    f"block coverage {raw['blocks_covered']}/"
                    f"{raw['blocks_total']}, zero failures); "
                    f"this row lies inside the unit's "
                    f"exercised span. The unit's staged source "
                    f"is the head's row entry."),
                formed={"comparable": raw["comparable"],
                        "blocks_covered": raw["blocks_covered"],
                        "blocks_total": raw["blocks_total"],
                        "fail_detail": raw["fail_detail"]})
        else:
            if "comparable" in r:
                detail = (f"comparable {r['comparable']}, "
                          f"block coverage {r['blocks'][0]}/"
                          f"{r['blocks'][1]}, fail "
                          f"{r['fail_detail']}")
            else:
                detail = str(r.get("detail", ""))[:200]
            base.update(
                gz_class="b-unit-adjudicated-stay",
                gz_unit=key, gz_unit_outcome=outc,
                verdict=(
                    "STAY asm: fragment (Task GZ) — true "
                    f"parent established by the extent oracle: "
                    f"unit {key} (head {u['head']}, oracle "
                    f"confidence {u['oracle_confidence']}, "
                    f"votes {', '.join(rec.get('oracle_votes') or [])}). "
                    f"The unit was adjudicated as a whole on "
                    f"the wired chain (formed, GC fix set, "
                    f"Task {src_task} run): {outc} — {detail}. "
                    "The parent did not promote at full "
                    "standard, so this fragment remains a "
                    "slice of an unconverted body; its GX/GD "
                    "fragment exit-state conviction stands."))
        adj[a_s] = base
        continue
    # (c)
    notes = []
    if rec.get("oracle_note"):
        notes.append(rec["oracle_note"])
    if rec.get("oracle_covering_weak"):
        cw_ = "; ".join(
            f"{e}+{s} ({c})" for e, s, c, _o
            in rec["oracle_covering_weak"])
        notes.append(f"extents covering this span are all "
                     f"below parent grade: {cw_}")
    if rec.get("oracle_prev_end"):
        notes.append(f"nearest preceding extent ends at "
                     f"{rec['oracle_prev_end'][0]} "
                     f"(end {hex(rec['oracle_prev_end'][1])})")
    if rec.get("in_region"):
        notes.append("the row lies inside the dissolved data "
                     "region address range (the row itself is "
                     "not dissolved)")
    base.update(
        gz_class="c-no-parent",
        verdict=(
            "STAY asm: fragment (Task GZ) — fragment "
            "exit-state conviction stands; no true parent "
            "could be established even under the Task GZ "
            "extent oracle (12,069 fused roots, calibrated "
            "at 95.6% agreement against proven spans): "
            + ("; ".join(notes) if notes else
               "no oracle extent covers this span") +
            ". This is the fragment class's terminal state "
            "under the oracle; the remaining routes are the "
            "programme decisions named by GX/GY (slice-aware "
            "compare or maintainer-side dissolution), not "
            "another extent tranche."))
    adj[a_s] = base

# ---- unit head rows for stayed units not in population -----
for key, u in sorted(asg["units"].items()):
    head_s = u["head"]
    if head_s in adj or head_s not in led:
        continue
    r, src_task = unit_run(key)
    if r is None or r["outcome"] == "PROMOTE":
        continue
    if "comparable" in r:
        detail = (f"comparable {r['comparable']}, block "
                  f"coverage {r['blocks'][0]}/{r['blocks'][1]}, "
                  f"fail {r['fail_detail']}")
    else:
        detail = str(r.get("detail", ""))[:200]
    adj[head_s] = {
        "task": "GZ", "band": "fragment-oracle",
        "census_row": True,
        "prior_reason": reason(head_s),
        "gz_class": "unit-head-stay",
        "gz_unit": key,
        "verdict": (
            f"STAY asm: unit head (Task GZ) — this row heads "
            f"oracle unit {key} (extent-oracle span "
            f"{u['span']} B, confidence "
            f"{u['oracle_confidence']}), adjudicated as a "
            f"whole on the wired chain (formed, GC fix set, "
            f"Task {src_task} run): {r['outcome']} — "
            f"{detail}. The unit did not promote at full "
            f"standard.")}

doc = {"task": "GZ", "kind": "adjudication",
       "count": len(adj), "adjudications": adj}
(CW / "adjudication-gz.json").write_text(json.dumps(doc, indent=1))
from collections import Counter
print(Counter(v["gz_class"] for v in adj.values()))
print("total rows:", len(adj))
