#!/usr/bin/env python3
"""gd_assemble — Task GD: stage the one promoted unit's
source (FG2 layout, GD proof header) and assemble
adjudication-gd.json from gd-classify.json (the conviction),
gd-units.json (the upward hunt), gd-run.json (unit
adjudications) and gd-wide-retry.json (the 0x0831800e
evidence retry).

Rows: the 46 GC fragment-parent divergences, their 45
fragment children, the promoted unit's head + swallowed
rows, and the flagged pair 0x0831828a / 0x0831800e.
Run with the decomp-tools venv python."""
import json
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"
REGION = (0x08313424, 0x083394e0)

cls = json.loads((CW / "gd-classify.json").read_text())
units = json.loads((CW / "gd-units.json").read_text())
run = json.loads((CW / "gd-run.json").read_text())
gc = json.loads((CW / "adjudication-gc.json").read_text())
led = json.loads((DECOMP / "ledger.json").read_text())
wide = json.loads((CW / "gd-wide-retry.json").read_text())

frag45 = sorted(a for a, r in cls.items()
                if r["class"] == "fragment-exit-state")
UNIT_HEAD, UNIT_SPAN = "0x08311728", 188
u_run = run[f"{UNIT_HEAD}+{UNIT_SPAN}"]
u_raw = u_run["raw"]
lo, hi = int(UNIT_HEAD, 16), int(UNIT_HEAD, 16) + UNIT_SPAN
swallowed = sorted(a for a, r in led.items()
                   if lo <= r["address"] < hi)

# ---- stage the promoted unit source -------------------------------
probe_src = DECOMP / u_run["probe_source_rel"] \
    if "probe_source_rel" in u_run else None
src_rel = u_run["raw"]["symbol"]
probe_entry = json.loads(
    (CW / "gd-probe" / f"res-08311728-{UNIT_SPAN}.json")
    .read_text())["functions"][UNIT_HEAD]
body_path = DECOMP / probe_entry["source"]
body = body_path.read_text()
if body.startswith("/*"):
    body = body[body.index("*/") + 2:].lstrip("\n")
st = u_raw["structure"]
summary = (f"{st['n_accesses']} pointer-arg accesses, "
           f"{len(st['fields'])} arg fields, "
           f"{len(st['globals'])} global fields")
members = ", ".join(swallowed)
header = f"""/*
 * app_fn_08311728 -- S865 stock function at 0x08311728.
 *
 * C conversion (Task GD, 2026-12-22) -- promoted to C-semantic
 * under the no-assembly rule. Acceptance is behavioural
 * equivalence on the emulator differential runner, NOT byte
 * identity.
 * Proof (ae2_probe VMA runner, formed-input cases, fresh
 * Task GD run, 2026-12-22): this unit's head was found by
 * Task GD's iterated reachable-set walk (the GC parent
 * search applied upward from fragment parent 0x083117ae,
 * itself convicted at GD as a fragment-exit-state slice);
 * the unit was adjudicated at its reachable-set span of
 * {UNIT_SPAN} B with the full standing fix set (Task FW
 * build fixes, Task FY FRAME_RELATIVIZE + ENTRY_APSR=0,
 * Task FZ joint steering). Formed-input generation
 * (tools/ft_formed.py): the input structure was derived
 * from the function's own instruction stream
 * ({summary}); {u_raw['comparable']} formed cases completed
 * on the original and compared identical on the candidate
 * (r0, r4-r11, SP, non-stack memory); cases where the
 * original faulted or did not return were discarded as
 * malformed, never counted. Block coverage
 * {u_raw['blocks_covered']}/{u_raw['blocks_total']} (full).
 * The unit's span swallows the census rows {members} --
 * their bytes convert with this unit (see
 * adjudication-gd.json for their unit verdicts).
 * Candidate generated locally by tools/gen_band.py (sim
 * backend); source of record for the proof is
 * {probe_entry['source']}.
 */
"""
out_dir = DECOMP / "src" / "app" / "0831"
out_dir.mkdir(parents=True, exist_ok=True)
out_path = out_dir / "app_fn_08311728.c"
out_path.write_text(header + body)
staged_rel = str(out_path.relative_to(DECOMP))
print("staged:", staged_rel)

# ---- payload --------------------------------------------------------
pay = {}


def unit_verdict(a):
    return {
        "task": "GD", "band": 4,
        "verdict": (
            f"STAY asm: unit — row inside the adjudicated "
            f"span of {UNIT_HEAD} (Task GD iterated "
            f"reachable-set walk: the head's reachable set "
            f"closes over this row at the adjudicated span "
            f"of {UNIT_SPAN} B, and the unit promoted "
            f"C-semantic under the formed chain, "
            f"{u_raw['comparable']} comparable cases, "
            f"coverage {u_raw['blocks_covered']}/"
            f"{u_raw['blocks_total']}); the bytes convert "
            f"with the head's unit (promoted C-semantic), "
            f"this row is not a distinct function entry "
            f"— band-X dissolution record"),
        "gd_unit_head": UNIT_HEAD}


pay[UNIT_HEAD] = {
    "task": "GD", "band": 4,
    "probe_tier": "asm",
    "probe_source": probe_entry["source"],
    "probe_semantic_build":
        probe_entry.get("semantic_build") or "gcc13@-Os",
    "probe_detail": u_run.get("probe_detail", ""),
    "verdict": (
        f"PROMOTE C-semantic: formed chain at the Task GD "
        f"unit span of {UNIT_SPAN} B (iterated reachable-set "
        f"walk from fragment parent 0x083117ae): "
        f"{u_raw['comparable']} comparable cases, zero "
        f"failures, coverage {u_raw['blocks_covered']}/"
        f"{u_raw['blocks_total']}"),
    "source": staged_rel,
    "formed": {"comparable": u_raw["comparable"],
               "blocks_covered": u_raw["blocks_covered"],
               "blocks_total": u_raw["blocks_total"],
               "steering_tries": u_raw["steering_tries"],
               "joint_tries": u_raw["joint_tries"]},
    "size_correction": {
        "census_span": led[UNIT_HEAD]["size"],
        "adjudicated_span": UNIT_SPAN,
        "note": "Task GD unit adjudication (iterated "
                "reachable-set walk): the proof ran over "
                "the adjudicated span"},
    "gd_unit_members": swallowed}

for a in swallowed:
    if a != UNIT_HEAD:
        pay[a] = unit_verdict(a)


def unit_outcome_text(p_s):
    key = units["parents"][p_s].get("unit")
    if key is None:
        return "the upward walk found no containing unit"
    r = run[key]
    if r["outcome"] == "no-candidate":
        return (f"its walked unit {key} produced no "
                f"candidate (generator refusal at the unit "
                f"span)")
    if r["outcome"] == "stay" and r.get("comparable", 0) == 0 \
            and r.get("fail_detail"):
        return (f"its walked unit {key} fails its first "
                f"formed case the same way ({r['fail_detail']}"
                f") — the fragment exit-state shape at unit "
                f"granularity")
    if r["outcome"] == "stay" and r.get("comparable", 0) == 0:
        return (f"its walked unit {key} produced no "
                f"comparable formed case (the original is "
                f"malformed on every formed case at the unit "
                f"span)")
    return f"its walked unit {key} stayed ({r['outcome']})"


for p_s in frag45:
    if p_s in pay:
        continue
    r = cls[p_s]
    diffs = ", ".join(
        f"{k}: orig {v[0]:#010x} vs cand {v[1]:#x}"
        for k, v in r["reg_diffs"].items())
    region = ""
    p = int(p_s, 16)
    if REGION[0] <= p < REGION[1]:
        region = (" The row lies inside the dissolved data "
                  "region [0x08313424, 0x083394e0); the "
                  "dissolution stands (maintainer decision, "
                  "2026-12-20) and this verdict records "
                  "evidence only.")
    pay[p_s] = {
        "task": "GD", "band": 4,
        "probe_tier": gc[p_s].get("probe_tier"),
        "probe_source": gc[p_s].get("probe_source"),
        "probe_semantic_build":
            gc[p_s].get("probe_semantic_build"),
        "probe_detail": gc[p_s].get("probe_detail"),
        "verdict": (
            f"STAY asm: fragment exit-state (Task GD "
            f"conviction of the GC divergence) — the full "
            f"exit-state diff on the GC-named failing formed "
            f"case ({r['case']}, reproduced at its true seed "
            f"index) is confined to candidate-restored "
            f"callee-saved registers ({diffs}); SP equal, "
            f"non-stack memory equal, and the span contains "
            f"no restoring return — the Task FW fragment "
            f"exit-state shape, one level up: this census "
            f"row is itself a mid-function slice, not a "
            f"function entry. Release route tried at GD: "
            f"{unit_outcome_text(p_s)}. No sound standalone "
            f"conversion exists for the slice; it converts "
            f"only with a containing unit, and none in the "
            f"walked chain adjudicated to a promotion."
            + region),
        "formed": gc[p_s].get("formed"),
        "gd_classify": {"class": r["class"],
                        "reg_diffs": r["reg_diffs"],
                        "sp_equal": r["sp_equal"],
                        "mem_equal": r["mem_equal"],
                        "restoring_return":
                            r["restoring_return"],
                        "case": r["case"]},
        "gd_unit": units["parents"][p_s].get("unit")}

# 0x08286b30 — the individually diagnosed parent
pay["0x08286b30"] = {
    "task": "GD", "band": 4,
    "probe_tier": gc["0x08286b30"].get("probe_tier"),
    "probe_source": gc["0x08286b30"].get("probe_source"),
    "probe_semantic_build":
        gc["0x08286b30"].get("probe_semantic_build"),
    "probe_detail": gc["0x08286b30"].get("probe_detail"),
    "verdict": (
        "STAY asm: candidate-placement clobber (Task GD "
        "individual diagnosis) — the record passes 77 "
        "formed cases and diverges only on steering case "
        "steer-scalar(1, 4)=0, where the candidate faults "
        "UC_ERR_INSN_INVALID at 0x08286f48. Traced: the "
        "original at 0x08286cf6 calls 0x08286f48, a genuine "
        "function entry (push.w prologue) 0x418 B past this "
        "record's entry and 0xd0 B past its census span; "
        "the compiled candidate blob is longer than 0x418 B, "
        "so placed at the real VMA it overwrites the "
        "callee's entry with its own literal pool, and its "
        "bl to the bound ext_08286f48 lands in that pool. "
        "The same placement family as Task FY's 0x081cd740 "
        "(candidate length overwrites adjacent image "
        "content the execution depends on) — here the "
        "clobbered content is a callee entry, not a table. "
        "Not a render defect and not a compare-environment "
        "shape; no fix is taken (a shorter candidate is a "
        "build property, not a proof)."),
    "formed": gc["0x08286b30"].get("formed")}

# fragment children
children = {}
for p_s in frag45 + ["0x08286b30"]:
    f = gc[p_s]["gc_fragment"]
    children[f] = p_s
for f, p_s in sorted(children.items()):
    if f in pay:
        continue
    if p_s == "0x08286b30":
        note = ("its parent 0x08286b30 stays at GD on an "
                "individually diagnosed candidate-placement "
                "clobber (see that row), so no unit releases "
                "this fragment")
    else:
        note = (f"its parent {p_s} was itself convicted at "
                f"GD as a fragment-exit-state slice and its "
                f"walked containing unit did not promote, "
                f"so no unit releases this fragment")
    pay[f] = {
        "task": "GD", "band": 4,
        "verdict": (
            "STAY asm: fragment exit-state (Task FW "
            "diagnosis stands) — Task GD evidence: " + note +
            ". The fragment remains a mid-function slice "
            "of an unconverted unit."),
        "gc_parent": p_s}

# the flagged pair
pay["0x0831828a"] = {
    "task": "GD", "band": 4,
    "verdict": (
        "STAY asm: fragment exit-state (Task FW diagnosis "
        "stands) — Task GD evidence on the flagged record: "
        "the wide-search parent 0x0831800e was retried at "
        "its 1,194 B adjudicated span and the generator "
        "refusal reproduces exactly (fp_probe: 'no "
        "candidate generated (both backends unsupported)'), "
        "so no unit adjudication is possible. The record "
        "and its parent lie inside the dissolved data "
        "region [0x08313424, 0x083394e0); the dissolution "
        "stands (maintainer decision, 2026-12-20) — this "
        "row records the evidence for the parent agent's "
        "final call on the region question and does not "
        "un-dissolve anything."),
    "gc_parent": "0x0831800e"}
pay["0x0831800e"] = {
    "task": "GD", "band": 4,
    "verdict": (
        "STAY asm: no-candidate — Task GD retry of the "
        "generator at the 1,194 B wide-search span "
        "reproduces Task GC's refusal (fp_probe: 'no "
        "candidate generated (both backends unsupported)'). "
        "The address lies inside the dissolved data region "
        "[0x08313424, 0x083394e0); the dissolution stands "
        "(maintainer decision, 2026-12-20) and this verdict "
        "records evidence only."),
    "gd_wide_retry": wide}

(CW / "adjudication-gd.json").write_text(json.dumps(pay, indent=1))
print(f"payload rows: {len(pay)}")
from collections import Counter
print(Counter("PROMOTE" if e["verdict"].startswith("PROMOTE")
              else "unit" if "unit —" in e["verdict"]
              else "stay" for e in pay.values()))
