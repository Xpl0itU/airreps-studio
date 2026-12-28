#!/usr/bin/env python3
"""Task IT2 staging, per chunk.

Usage: stage_chunk.py <chunk-no>

Runs only for records of the chunk whose gate row is "done":

  1. Drift check: the variant transformation is recomputed
     from the CURRENT shipped source and must reproduce the
     gated variant byte for byte. Drifted records are
     excluded from staging and reported (a concurrent
     tranche touched the source after gating).
  2. Each staged source is written to its clean file name
     (same directory) and the old file removed.
  3. The cumulative restatement payload
     (cwork/adjudication-it2.json) is rebuilt from every
     record staged so far, and the name registry is
     regenerated from the overlay ledger (tree ledger +
     payload repoints — the post-integration state, Task
     IT's regen_final method).
  4. Verification: generation must succeed; every staged
     record must land on symbol == clean_name == its
     assigned name, indexed in by_clean_name; clean-name
     changes to NON-staged records are listed and must be
     empty (staging is restricted by simulate.py to record
     sets the registry model proves renumber-safe; any
     change listed here fails the chunk); staged sources
     must pass the grep gate and gcc13+gcc15 syntax checks.

The ledger and src/modules.json are never touched.
"""
import json
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
ROOT = DECOMP.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "cwork" / "tools"))
import make_variants2 as mv  # noqa: E402
import cprobe  # noqa: E402

ADDRTOK = re.compile(r"_[0-9a-f]{8}\b|ext_[0-9a-f]{8}")
REG_PATH = DECOMP / "cleanup" / "name-registry.json"
PAYLOAD_PATH = DECOMP / "cwork" / "adjudication-it2.json"


def main():
    chunk_no = sys.argv[1]
    chunk = json.loads(
        (HERE / f"chunk-{chunk_no}.json").read_text())
    records = chunk["records"]
    rows = {}
    for ln in (HERE / "it2-rows.jsonl").read_text().splitlines():
        if ln.strip():
            r = json.loads(ln)
            rows[r["address"]] = r
    gated = [r for r in records
             if rows.get(r["address"], {}).get("status") == "done"]
    if len(sys.argv) > 2:
        # Simulation gate (simulate.py): only records whose
        # migration the registry model proves renumber-safe
        # may stage. The generator renumbers collision-group
        # members when one leaves, so a gated record is not
        # automatically stageable.
        sim_ok = set(json.loads(Path(sys.argv[2]).read_text())
                     ["stageable"])
        gated = [r for r in gated
                 if r["address"] in sim_ok]
    not_gated = {r["address"]: rows.get(
        r["address"], {}).get("status", "no-row")
        for r in records if r not in gated}

    pre = json.loads(REG_PATH.read_text())
    pre_clean = {a: e["clean_name"]
                 for a, e in pre["entries"].items()}

    # 1. drift check
    drift, stageable = [], []
    for row in gated:
        cur = (DECOMP / row["src"]).read_text()
        try:
            expect = mv.transform(cur, row)
        except ValueError as e:
            drift.append((row["address"], f"transform: {e}"))
            continue
        on_disk = (HERE / "variants" /
                   f"{row['address']}.c").read_text()
        if expect != on_disk:
            drift.append((row["address"], "source drifted"))
        else:
            stageable.append(row)

    # 2. moves (cumulative)
    moves_path = HERE / "staged-moves.json"
    moves = json.loads(moves_path.read_text()) \
        if moves_path.exists() else {}
    staged_now = []
    for row in stageable:
        addr = row["address"]
        if addr in moves:
            continue
        text = (HERE / "variants" / f"{addr}.c").read_text()
        assert not ADDRTOK.search(text), addr
        new_rel = str(Path(row["src"]).parent /
                      (row["symbol_var"] + ".c"))
        new_path = DECOMP / new_rel
        old_path = DECOMP / row["src"]
        if new_rel != row["src"]:
            assert not new_path.exists(), new_path
            new_path.write_text(text)
            old_path.unlink()
        else:
            new_path.write_text(text)
        moves[addr] = {"from": row["src"], "to": new_rel,
                       "symbol_base": row["symbol_base"],
                       "symbol_var": row["symbol_var"],
                       "form": row["form"]}
        staged_now.append(addr)
    moves_path.write_text(json.dumps(moves, indent=1,
                                     sort_keys=True))

    # 3. cumulative payload + overlay regen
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
            "by": "Task IT2", "census_row": addr,
            "date": "2026-12-28", "form": m["form"],
            "proof": "decomp/cwork/it2/it2-rows.jsonl",
            "source": m["to"],
            "verdict":
                "PROMOTE (restated) — Task IT2 clean-name "
                "migration (B1): " + what +
                "callee bindings migrated to registry clean "
                "names where present. Exact-hold re-gate "
                "through the registry route: baseline == "
                "variant on verdict, comparable, failures, "
                "block coverage and candidate .text bytes "
                "(decomp/cwork/it2/it2-rows.jsonl). "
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
         "--census", str(HERE /
                         f"registry-census-chunk{chunk_no}.json")],
        cwd=ROOT, capture_output=True, text=True)
    if p.returncode != 0:
        print("REGISTRY GENERATION FAILED after staging:\n",
              p.stdout, p.stderr)
        return 1

    # 4. verification
    post = json.loads(REG_PATH.read_text())
    problems = []
    for addr, m in moves.items():
        e = post["entries"].get(addr)
        if e is None:
            problems.append(f"{addr}: missing post-staging")
        elif e["symbol"] != m["symbol_var"] or \
                e["clean_name"] != m["symbol_var"]:
            problems.append(f"{addr}: post entry {e}")
        elif post["by_clean_name"].get(m["symbol_var"]) != addr:
            problems.append(f"{addr}: not in by_clean_name")
    changed_other = {}
    for a, e in post["entries"].items():
        if a in pre_clean and a not in moves and \
                e["clean_name"] != pre_clean[a]:
            changed_other[a] = (pre_clean[a], e["clean_name"])

    # syntax check over every staged source (cumulative set)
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
        "chunk": chunk_no, "gated": len(gated),
        "not_gated": not_gated, "drifted": drift,
        "staged_now": len(staged_now),
        "staged_total": len(moves),
        "problems": problems,
        "clean_name_changes_other": changed_other,
        "syntax_failures": syn_fail,
        "registry_count": post["count"],
        "named_rows": sum(1 for e in post["entries"].values()
                          if e["named"])}, indent=1))
    return 1 if (problems or syn_fail or changed_other) else 0


if __name__ == "__main__":
    sys.exit(main())
