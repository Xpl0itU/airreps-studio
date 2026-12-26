#!/usr/bin/env python3
"""gy_assemble — Task GY: stage the one promoted unit
head's source and assemble adjudication-gy.json.

Accounting (stated in RESULTS-GY, applied uniformly):
  * a unit promotion converts ONLY rows whose bytes the
    unit's proof actually exercised. The single promoted
    unit (0x0828d720+15748) is a 2-block thunk whose census
    span is a bogus 15,748 B extent containing 116 census
    rows; its proof covers the thunk alone, so the head row
    promotes alone and NO member converts with it.
  * class (a) rows (inside a promoted unit's adjudicated
    span) are dissolution candidates — evidence only.
  * class (b) rows: parent established + adjudicated as a
    unit; members convert only on a covering promotion
    (none occurred), else stay with the unit evidence.
  * class (c) rows: no true parent establishable; stay
    with the structural evidence.
Run with the decomp-tools venv python.
"""
import json
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"
REGION = (0x08313424, 0x083394e0)

pop = json.loads((CW / "population-gy.json").read_text())["rows"]
cont = json.loads((CW / "containment-gy.json").read_text())["rows"]
asg = json.loads((CW / "assign-gy.json").read_text())
run = json.loads((CW / "gy-run.json").read_text())
walk = json.loads((CW / "gy-units.json").read_text())["rows"]
led = json.loads((DECOMP / "ledger.json").read_text())


def form(a):
    return (led[a].get("c_conversion") or {}).get("form")


def reason(a):
    return (led[a].get("c_conversion") or {}).get("reason", "")


# ---- stage the promoted head source --------------------------
KEY = "0x0828d720+15748"
u_run = run[KEY]
u_raw = u_run["raw"]
probe_entry = json.loads(
    (CW / "gy-probe" / "res-0828d720-15748.json")
    .read_text())["functions"]["0x0828d720"]
body = (DECOMP / probe_entry["source"]).read_text()
if body.startswith("/*"):
    body = body[body.index("*/") + 2:].lstrip("\n")
st = u_raw["structure"]
summary = (f"{st['n_accesses']} pointer-arg accesses, "
           f"{len(st['fields'])} arg fields, "
           f"{len(st['globals'])} global fields")
header = f"""/*
 * app_fn_0828d720 -- S865 stock function at 0x0828d720.
 *
 * C conversion (Task GY, 2026-12-26) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task GY run, 2026-12-26): the row is a 2-block thunk
 * (b.w to 0x082914a0; ldr r0,[pc]; bx lr) whose census span
 * of 15,748 B is a bogus extent containing 116 census rows;
 * the proof covers the thunk's reachable code only and no
 * other census row converts with this promotion (see
 * RESULTS-GY for the accounting rule). Adjudicated with
 * the full standing fix set (Task FW build fixes, Task FY
 * FRAME_RELATIVIZE + ENTRY_APSR=0, Task FZ joint steering).
 * Formed-input generation (tools/ft_formed.py): the input
 * structure was derived from the function's own instruction
 * stream ({summary}); {u_raw['comparable']} formed cases
 * completed on the original and compared identical on the
 * candidate (r0, r4-r11, SP, non-stack memory); cases where
 * the original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * {u_raw['blocks_covered']}/{u_raw['blocks_total']} (full).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend) from the original bytes; see
 * adjudication-gy.json for the full proof record.
 */

"""
dst = DECOMP / "src" / "app" / "0828" / "app_fn_0828d720.c"
dst.parent.mkdir(parents=True, exist_ok=True)
dst.write_text(header + body)
print("staged", dst)

# ---- assemble -------------------------------------------------
adj = {}
SRC_REL = "src/app/0828/app_fn_0828d720.c"
adj["0x0828d720"] = {
    "task": "GY", "band": "fragment-parent",
    "census_row": True,
    "verdict": ("PROMOTE C-semantic (Task GY): the row is a "
                "2-block thunk (b.w 0x082914a0; ldr r0,[pc]; "
                "bx lr) adjudicated at its census span of "
                "15,748 B — a bogus extent containing 116 "
                "census rows. The formed proof (79 comparable "
                "cases, block coverage 2/2, zero failures) "
                "covers the thunk's reachable code only; "
                "this row promotes alone and no other row "
                "converts with it (RESULTS-GY accounting "
                "rule)."),
    "source": SRC_REL,
    "formed": {"comparable": u_raw["comparable"],
               "blocks_covered": u_raw["blocks_covered"],
               "blocks_total": u_raw["blocks_total"],
               "fail_detail": u_raw["fail_detail"]},
    "gy_class": "unit-head-promotion",
    "prior_reason": reason("0x0828d720")}

region_unit = {k: u for k, u in asg["units"].items()
               if u["head_in_region"]}
region_members = {m for u in region_unit.values()
                  for m in u["members"]}

for a_s, v in sorted(pop.items()):
    a = int(a_s, 16)
    base = {"task": "GY", "band": "fragment-parent",
            "census_row": True,
            "prior_reason": reason(a_s),
            "gy_source_set": v["source_set"],
            "gy_features": v["features"],
            "gy_walk_unit": walk.get(a_s, {}).get("unit"),
            "gy_in_region": REGION[0] <= a < REGION[1]}
    c = cont[a_s]
    if c["class"] == "a":
        base.update(
            gy_class="a-dissolution-candidate",
            verdict=(
                "STAY asm: dissolution candidate (Task GY) "
                "— fragment exit-state slice lying inside "
                f"the adjudicated span of promoted unit "
                f"{c['promoted_container']} (span "
                f"{c['container_span'][1] - c['container_span'][0]}"
                " B); its bytes are covered by that unit's "
                "existing proof, so no separate conversion "
                "is possible or needed. Dissolution is the "
                "maintainer's decision; GY records evidence "
                "only and dissolves nothing."))
        adj[a_s] = base
        continue
    asg_rec = asg["rows"].get(a_s, {})
    if a_s in region_members:
        key = next(k for k, u in region_unit.items()
                   if a_s in u["members"])
        base.update(
            gy_class="c-no-parent",
            gy_unit_held=key,
            verdict=(
                "STAY asm: fragment (Task GY) — the only "
                f"rooted covering head found is unit {key}, "
                "whose head lies inside the dissolved data "
                "region [0x08313424, 0x083394e0); the "
                "maintainer's dissolution of that region "
                "stands and GY does not adjudicate units "
                "headed inside it (evidence only, per the "
                "Task GD §4 precedent). No other true "
                "parent could be established."))
        adj[a_s] = base
        continue
    if asg_rec.get("parent"):
        key = asg_rec["unit"]
        u = asg["units"][key]
        if key == KEY:
            base.update(
                gy_class="c-no-parent",
                verdict=(
                    "STAY asm: fragment (Task GY) — the "
                    "rooted-cover assignment named unit "
                    "0x0828d720+15748 as parent, but that "
                    "unit is a 2-block thunk whose census "
                    "span is a bogus 15,748 B extent; this "
                    "row lies in the extent's byte range "
                    "13,138 B from the head and is not in "
                    "the thunk's reachable set (2 blocks: "
                    "the head and its branch target "
                    "0x082914a0). The covering was a "
                    "census-extent artefact; no true parent "
                    "is established. The head promoted "
                    "alone (see its payload row)."))
            adj[a_s] = base
            continue
        r = run[key]
        outc = r["outcome"]
        detail = (f"comparable {r['comparable']}, block "
                  f"coverage {r['blocks'][0]}/{r['blocks'][1]}, "
                  f"fail {r['fail_detail']}")
        base.update(
            gy_class="b-unit-adjudicated-stay",
            gy_unit=key, gy_unit_outcome=outc,
            verdict=(
                "STAY asm: fragment (Task GY) — true "
                f"parent established: unit {key} (head "
                f"{u['head']}, rooted: "
                f"{', '.join(asg_rec.get('head_why') or [])}; "
                f"head form {u['head_form']}). The unit was "
                "adjudicated as a whole on the wired chain "
                f"(formed, GC fix set): {outc} — {detail}. "
                "The parent did not promote at full "
                "standard, so this fragment remains a slice "
                "of an unconverted body; its GX/GD fragment "
                "exit-state conviction stands."))
        adj[a_s] = base
        continue
    w = walk.get(a_s, {})
    chain_top = w.get("chain", [{}])[-1].get("head")
    base.update(
        gy_class="c-no-parent",
        gy_walk_top=chain_top,
        verdict=(
            "STAY asm: fragment (Task GY) — fragment "
            "exit-state conviction stands; no true parent "
            "could be established from the union of "
            "evidence: the iterated container walk "
            f"(gy_units) tops at {chain_top} "
            f"(walk unit {w.get('unit')}), which is not a "
            "rooted entry (no ledger callers, no call-graph "
            "membership, no Ghidra entry, no lr-prologue); "
            "the rooted-head reachable-set covering test "
            "is negative (no rooted head's reachable set "
            "closes covering this span); Ghidra body "
            "containment: "
            + ("none" if c["class"] == "c-candidate" else
               f"body of {c.get('ghidra_parent')} (its "
               "reachable set does not close over this "
               "span)") +
            ("; the row lies inside the dissolved data "
             "region address range (the row itself is not "
             "dissolved)" if base["gy_in_region"] else "") +
            ". The containing body, if one exists, is not "
            "reachable by the programme's extent evidence; "
            "the remedy named by GX (slice-aware compare "
            "or maintainer-side dissolution) is a "
            "programme decision, not GY's."))
    adj[a_s] = base

doc = {"task": "GY", "kind": "adjudication",
       "count": len(adj), "adjudications": adj}
(CW / "adjudication-gy.json").write_text(json.dumps(doc, indent=1))
from collections import Counter
print(Counter(v["gy_class"] for v in adj.values()))
print("total rows:", len(adj))
