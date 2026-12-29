#!/usr/bin/env python3
"""Task MK staging — Task LV's lv_stage.py discipline,
MK-scoped (no pair logic; LV §6 ambiguity handling kept in
its general form).

Stages every batch record whose gate row is "done" AND
which the fixed-model simulation proved stageable
(mk-sim-gated.json: the single-shot set if clean, else the
greedy stageable set).

  1. Drift check: make_variants2.transform recomputed from
     the CURRENT shipped source must reproduce the gated
     variant byte for byte.
  2. Each staged source is written to its clean file name
     (same directory) and the old file removed.
  3. The restatement payload (cwork/adjudication-mk.json)
     is built, and the name registry is regenerated with
     the FIXED generator (Task LK) from the overlay ledger
     (tree ledger + payload repoints).
  4. Verification: generation must succeed; every staged
     record must land on symbol == clean_name == its
     assigned name; the name must be indexed in
     by_clean_name — OR, per the generator's documented
     rule and LV §6's precedent, flagged in
     ambiguous_clean_names with exactly the rows that share
     it and absent from by_clean_name (then: grep-verified
     that no source outside the sharing files references
     the name, and the case is reported, never silently
     accepted); clean-name changes to NON-staged records
     must be empty; staged sources must pass the grep gate
     and gcc13+gcc15 syntax checks.

The ledger and src/modules.json are never touched.
"""
import importlib.util
import json
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
ROOT = DECOMP.parent
sys.path.insert(0, str(DECOMP / "cwork" / "tools"))
import cprobe  # noqa: E402

spec = importlib.util.spec_from_file_location(
    "make_variants2", DECOMP / "cwork" / "it2" / "make_variants2.py")
mv = importlib.util.module_from_spec(spec)
spec.loader.exec_module(mv)

ADDRTOK = re.compile(r"_[0-9a-f]{8}\b|ext_[0-9a-f]{8}")
REG_PATH = DECOMP / "cleanup" / "name-registry.json"
PAYLOAD_PATH = DECOMP / "cwork" / "adjudication-mk.json"
DATE = "2026-12-29"


def main():
    batch = json.loads((HERE / "mk-batch.json").read_text())
    records = {r["address"]: r for r in batch["records"]}
    rows = {}
    for ln in (HERE / "mk-rows.jsonl").read_text().splitlines():
        if ln.strip():
            r = json.loads(ln)
            rows[r["address"]] = r
    sim = json.loads((HERE / "mk-sim-gated.json").read_text())
    ss = sim["single_shot"]
    ss_clean = not (ss["duplicates"] or ss["not_landing"]
                    or ss["renamed_others"])
    gated = {a for a, r in rows.items()
             if r.get("status") == "done"}
    if ss_clean:
        stage_set = set(gated)
        sim_basis = "single-shot clean over gated set"
    else:
        stage_set = set(sim["greedy"]["stageable"]) & gated
        sim_basis = "greedy stageable set (single-shot not clean)"
    not_staged = {}
    for a in records:
        if a in stage_set:
            continue
        if a not in gated:
            not_staged[a] = "gate: " + rows.get(
                a, {}).get("status", "no-row")
        else:
            not_staged[a] = "simulation-refused"

    pre = json.loads(REG_PATH.read_text())
    pre_clean = {a: e["clean_name"]
                 for a, e in pre["entries"].items()}

    # 1. drift check (idempotent, as in lv_stage)
    drift, stageable = [], []
    for addr in sorted(stage_set):
        row = records[addr]
        on_disk = (HERE / "variants" / f"{addr}.c").read_text()
        old_path = DECOMP / row["src"]
        new_rel = str(Path(row["src"]).parent
                      / (row["symbol_var"] + ".c"))
        if not old_path.exists():
            staged_path = DECOMP / new_rel
            if staged_path.exists() and \
                    staged_path.read_text() == on_disk:
                stageable.append(row)
            else:
                drift.append((addr, "old source gone and staged "
                                    "bytes differ from gated"))
            continue
        cur = old_path.read_text()
        try:
            expect = mv.transform(cur, row)
        except ValueError as e:
            drift.append((addr, f"transform: {e}"))
            continue
        if expect != on_disk:
            drift.append((addr, "source drifted"))
        else:
            stageable.append(row)

    # 2. moves
    moves = {}
    staged_now = []
    for row in stageable:
        addr = row["address"]
        text = (HERE / "variants" / f"{addr}.c").read_text()
        assert not ADDRTOK.search(text), addr
        new_rel = str(Path(row["src"]).parent
                      / (row["symbol_var"] + ".c"))
        new_path = DECOMP / new_rel
        old_path = DECOMP / row["src"]
        if new_rel != row["src"]:
            if new_path.exists():
                assert new_path.read_text() == text, new_path
                if old_path.exists():
                    old_path.unlink()
            else:
                new_path.write_text(text)
                old_path.unlink()
        else:
            new_path.write_text(text)
        moves[addr] = {"from": row["src"], "to": new_rel,
                       "symbol_base": row["symbol_base"],
                       "symbol_var": row["symbol_var"],
                       "form": row["form"]}
        staged_now.append(addr)
    (HERE / "staged-moves.json").write_text(json.dumps(
        moves, indent=1, sort_keys=True))

    # 3. payload + overlay regen (fixed generator)
    led = json.loads((DECOMP / "ledger.json").read_text())
    payload = {}
    for addr, m in sorted(moves.items()):
        if m["symbol_base"] != m["symbol_var"]:
            what = (f"entry symbol {m['symbol_base']} renamed "
                    f"to {m['symbol_var']}; source file "
                    "renamed; ")
        else:
            what = "source file renamed; "
        payload[addr] = {
            "by": "Task MK", "census_row": addr,
            "date": DATE, "form": m["form"],
            "proof": "decomp/cwork/mk/mk-rows.jsonl",
            "source": m["to"],
            "verdict":
                "PROMOTE (restated) — Task MK clean-name "
                "migration (B1 continuation): "
                + what +
                "callee bindings migrated to registry clean "
                "names where present. Exact-hold re-gate "
                "through the registry route: baseline == "
                "variant on verdict, comparable, failures, "
                "block coverage and candidate .text bytes "
                "(decomp/cwork/mk/mk-rows.jsonl). "
                "Form unchanged."}
        assert led[addr]["c_conversion"]["source"] != m["to"]
        led[addr]["c_conversion"]["source"] = m["to"]
    PAYLOAD_PATH.write_text(json.dumps(payload, indent=1,
                                       sort_keys=True))
    overlay = HERE / "ledger-overlay.json"
    overlay.write_text(json.dumps(led, indent=1, sort_keys=True))
    p = subprocess.run(
        [sys.executable,
         str(DECOMP / "cleanup" / "gen_name_registry.py"),
         "--ledger", str(overlay),
         "--census", str(HERE / "registry-census-mk.json")],
        cwd=ROOT, capture_output=True, text=True)
    if p.returncode != 0:
        print("REGISTRY GENERATION FAILED after staging:\n",
              p.stdout, p.stderr)
        return 1

    # 4. verification
    post = json.loads(REG_PATH.read_text())
    amb = {a["clean_name"]: a["rows"] for a in
           post.get("ambiguous_clean_names", [])}
    problems = []
    ambiguous_staged = {}
    for addr, m in moves.items():
        e = post["entries"].get(addr)
        if e is None:
            problems.append(f"{addr}: missing post-staging")
        elif e["symbol"] != m["symbol_var"] or \
                e["clean_name"] != m["symbol_var"]:
            problems.append(f"{addr}: post entry {e}")
        elif e["source"] != m["to"]:
            problems.append(f"{addr}: post source {e['source']}")
    for addr, m in moves.items():
        name = m["symbol_var"]
        if post["by_clean_name"].get(name) == addr:
            continue
        rows_sharing = amb.get(name)
        if rows_sharing and addr in rows_sharing \
                and name not in post["by_clean_name"]:
            # LV §6 precedent: the name is shared by >1 row,
            # the generator flags it ambiguous and binding
            # resolution must refuse it. Dormant iff no
            # source outside the sharing files references it.
            sharing_srcs = {post["entries"][a]["source"]
                            for a in rows_sharing}
            refs = []
            for src in Path(DECOMP / "src").rglob("*.c"):
                rel = str(src.relative_to(DECOMP))
                if rel in sharing_srcs:
                    continue
                if re.search(r"(?<![A-Za-z0-9_])"
                             + re.escape(name)
                             + r"(?![A-Za-z0-9_])",
                             src.read_text(errors="ignore")):
                    refs.append(rel)
            ambiguous_staged[addr] = {
                "name": name, "rows": rows_sharing,
                "external_refs": refs}
            if refs:
                problems.append(
                    f"{addr}: ambiguous name {name} has "
                    f"external references {refs[:3]}")
        else:
            problems.append(f"{addr}: not in by_clean_name")
    changed_other = {}
    for a, e in post["entries"].items():
        if a in pre_clean and a not in moves and \
                e["clean_name"] != pre_clean[a]:
            changed_other[a] = (pre_clean[a], e["clean_name"])

    gccs = [cprobe.COMPILERS["gcc13"]["cc"],
            cprobe.COMPILERS["gcc15"]["cc"]]
    syn_fail = []
    for addr, m in moves.items():
        for cc in gccs:
            r = subprocess.run(
                [cc, *cprobe.CPU_FLAGS, "-fsyntax-only",
                 str(DECOMP / m["to"])],
                capture_output=True, text=True)
            if r.returncode != 0:
                syn_fail.append((addr, cc, r.stderr[-200:]))
    print(json.dumps({
        "sim_basis": sim_basis,
        "gated_done": len(gated), "not_staged": not_staged,
        "drifted": drift,
        "staged_now": len(staged_now),
        "ambiguous_staged": ambiguous_staged,
        "problems": problems,
        "clean_name_changes_other": changed_other,
        "syntax_failures": syn_fail,
        "registry_count": post["count"],
        "named_rows": sum(1 for e in post["entries"].values()
                          if e["named"])}, indent=1))
    return 1 if (problems or syn_fail or changed_other) else 0


if __name__ == "__main__":
    sys.exit(main())
