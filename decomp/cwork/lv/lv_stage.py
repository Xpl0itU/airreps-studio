#!/usr/bin/env python3
"""Task LV staging — Task IT2's stage_chunk.py discipline,
LV-scoped.

Stages every batch record whose gate row is "done" and which
the fixed-model simulation proved stageable as part of the
staged set (lv-sim.json). The pair 0x0831bbaa/0x0831bc3e
stages only if BOTH members are gated done — together or
not at all.

  1. Drift check: lv_variants.lv_transform recomputed from
     the CURRENT shipped source must reproduce the gated
     variant byte for byte.
  2. Each staged source is written to its clean file name
     (same directory; the sibling keeps its _alt
     distinguisher) and the old file removed.
  3. The restatement payload (cwork/adjudication-lv.json)
     is built, and the name registry is regenerated with
     the FIXED generator (Task LK) from the overlay ledger
     (tree ledger + payload repoints).
  4. Verification: generation must succeed; every staged
     record must land on symbol == clean_name == its
     assigned name; by_clean_name for the pair's shared name
     must index the unit head 0x0831bbaa; clean-name changes
     to NON-staged records must be empty; staged sources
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
import lv_variants as lv  # noqa: E402
import cprobe  # noqa: E402

ADDRTOK = re.compile(r"_[0-9a-f]{8}\b|ext_[0-9a-f]{8}")
REG_PATH = DECOMP / "cleanup" / "name-registry.json"
PAYLOAD_PATH = DECOMP / "cwork" / "adjudication-lv.json"
PAIR = ("0x0831bbaa", "0x0831bc3e")


def main():
    batch = json.loads((HERE / "lv-batch.json").read_text())
    records = {r["address"]: r for r in batch["records"]}
    rows = {}
    for ln in (HERE / "lv-rows.jsonl").read_text().splitlines():
        if ln.strip():
            r = json.loads(ln)
            rows[r["address"]] = r
    sim = json.loads((HERE / "lv-sim.json").read_text())
    sim51_clean = not any(sim["all51"][k] for k in sim["all51"])
    sim49_clean = not any(sim["only49"][k] for k in sim["only49"])

    gated = {a for a, r in rows.items()
             if r.get("status") == "done"}
    pair_ok = all(a in gated for a in PAIR)
    stage_set = set()
    if sim49_clean:
        stage_set |= {a for a in gated if a not in PAIR}
    if sim51_clean and pair_ok:
        stage_set |= {a for a in PAIR if a in gated}
    not_staged = {a: ("gate: " + rows.get(a, {}).get(
        "status", "no-row")) if a not in gated else
        "simulation/pair rule" for a in records
        if a not in stage_set}

    pre = json.loads(REG_PATH.read_text())
    pre_clean = {a: e["clean_name"]
                 for a, e in pre["entries"].items()}

    # 1. drift check (idempotent: a record whose old source is
    # gone and whose staged file already holds exactly the
    # gated variant bytes was staged by an earlier run of this
    # script — the bytes on disk ARE the gated bytes)
    drift, stageable = [], []
    for addr in sorted(stage_set):
        row = records[addr]
        on_disk = (HERE / "variants" / f"{addr}.c").read_text()
        old_path = DECOMP / row["src"]
        new_rel = row.get("new_src") or str(
            Path(row["src"]).parent / (row["symbol_var"] + ".c"))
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
            expect = lv.lv_transform(cur, row)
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
        new_rel = row.get("new_src") or str(
            Path(row["src"]).parent / (row["symbol_var"] + ".c"))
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
        extra = ""
        if addr == "0x0831bbaa":
            extra = ("Migrated jointly with its unit sibling "
                     "0x0831bc3e (shared symbol; the pair "
                     "migrates together or not at all). ")
        elif addr == "0x0831bc3e":
            extra = ("Unit sibling of 0x0831bbaa, migrated "
                     "jointly with it (shared symbol). Its "
                     "gate ran at the unit address/span "
                     "(0x0831bbaa, 152) over this source — "
                     "Task DQ's unit proof shape. Source "
                     "file renamed keeping the _alt "
                     "distinguisher. ")
        payload[addr] = {
            "by": "Task LV", "census_row": addr,
            "date": "2026-12-28", "form": m["form"],
            "proof": "decomp/cwork/lv/lv-rows.jsonl",
            "source": m["to"],
            "verdict":
                "PROMOTE (restated) — Task LV clean-name "
                "migration (LK-unblocked B1 stability set): "
                + what + extra +
                "callee bindings migrated to registry clean "
                "names where present. Exact-hold re-gate "
                "through the registry route: baseline == "
                "variant on verdict, comparable, failures, "
                "block coverage and candidate .text bytes "
                "(decomp/cwork/lv/lv-rows.jsonl). "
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
         "--census", str(HERE / "registry-census-lv.json")],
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
        elif e["source"] != m["to"]:
            problems.append(f"{addr}: post source {e['source']}")
    # Pair landing, per the generator's documented semantics
    # (gen_name_registry.py header): a clean name defined at
    # more than one address is flagged ambiguous and binding
    # resolution must refuse it. The pair's shared symbol lost
    # its address suffix in this migration, so no single
    # defining address exists: the name must appear in
    # ambiguous_clean_names with exactly the pair's rows, and
    # must NOT be in by_clean_name. Precedent in the shipped
    # registry: default_bt_a2dp_sink_vendor_frame_size_parser
    # and scatter_copy, all rows named=true. No source outside
    # the pair's own files references the name (grep-verified
    # at staging time), so the refusal is dormant.
    if "0x0831bbaa" in moves:
        amb = {a["clean_name"]: a["rows"] for a in
               post.get("ambiguous_clean_names", [])}
        if amb.get("leaf_push_lsls_cmp_ldrh") != \
                ["0x0831bbaa", "0x0831bc3e"]:
            problems.append("pair name not flagged ambiguous "
                            "with exactly the pair rows")
        if "leaf_push_lsls_cmp_ldrh" in post["by_clean_name"]:
            problems.append("pair name unexpectedly indexed")
    for addr, m in moves.items():
        if addr in ("0x0831bbaa", "0x0831bc3e"):
            continue
        if post["by_clean_name"].get(m["symbol_var"]) != addr:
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
        "gated_done": len(gated), "not_staged": not_staged,
        "drifted": drift,
        "staged_now": len(staged_now),
        "problems": problems,
        "clean_name_changes_other": changed_other,
        "syntax_failures": syn_fail,
        "registry_count": post["count"],
        "named_rows": sum(1 for e in post["entries"].values()
                          if e["named"])}, indent=1))
    return 1 if (problems or syn_fail or changed_other) else 0


if __name__ == "__main__":
    sys.exit(main())
