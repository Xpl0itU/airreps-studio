#!/usr/bin/env python3
"""Task IT pilot staging.

Runs only when every pilot record's gate row is "done":

  1. Source-stability check: the variant transformation is
     recomputed from the CURRENT shipped sources and must
     reproduce variants/ byte for byte (a concurrent tranche
     touching a pilot source aborts the staging).
  2. Each pilot source is written to its clean file name
     (same directory) and the old file removed.
  3. The name registry is regenerated; staging aborts if
     generation fails, if any pilot entry does not land on
     symbol == clean_name == the assigned name, or if any
     other record's clean name changed.

The ledger and src/modules.json are never touched.

EXECUTION NOTE (2026-12-28): steps 1-2 ran as written (30
moves, stage-moves.json). Step 3 as written was WRONG in one
assumption: the tree ledger still points at the old pilot
paths until the parent merges the restatement payload, so a
plain regeneration drops the pilot entries (missing-source
skip). The step was completed by regen_final.py instead,
which regenerates from an overlay ledger (tree ledger + the
payload's source repoints) — the post-integration state.
The "no other clean name changed" check was also overtaken
by the concurrent tree: 24 clean names changed between the
two generations, all traced to other tranches' own source
renames/moves in the same window (none shares a
collision-group base with a pilot record; the pilot
renumbered nobody — see RESULTS-IT §2).
"""
import json
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
ROOT = DECOMP.parent
POOL = json.loads((HERE / "pilot-pool.json").read_text())
REG_PATH = DECOMP / "cleanup" / "name-registry.json"
ADDRTOK = re.compile(r"_[0-9a-f]{8}\b|ext_[0-9a-f]{8}")


def main():
    rows = {}
    for ln in (HERE / "it-rows.jsonl").read_text().splitlines():
        if ln.strip():
            r = json.loads(ln)
            rows[r["address"]] = r
    not_done = {a: r["status"] for a, r in rows.items()
                if r["status"] != "done"}
    missing = set(POOL) - set(rows)
    if not_done or missing:
        print("REFUSED: pilot gates incomplete:",
              not_done, "missing:", missing)
        return 1

    # 1. stability: regenerate variants in memory, compare.
    sys.path.insert(0, str(HERE))
    import make_variants as mv
    drift = []
    for addr, row in sorted(POOL.items()):
        src = (DECOMP / row["src"]).read_text()
        text = mv.whole_token_sub(src, row["symbol_base"],
                                  row["symbol_var"])
        reg = json.loads(REG_PATH.read_text())["entries"]

        def ext_sub(m):
            ce = reg["0x" + m.group(1)]
            return ce["clean_name"]
        text = mv.EXTTOK.sub(ext_sub, text)
        for old, new in mv.EXTRA_SUBS.get(addr, []):
            text = text.replace(old, new)
        ext = ".rs" if row["kind"] == "rs" else ".c"
        on_disk = (HERE / "variants" / f"{addr}{ext}").read_text()
        if text != on_disk:
            drift.append(addr)
    if drift:
        print("REFUSED: pilot sources drifted since variant "
              "generation:", drift)
        return 1

    pre = json.loads(REG_PATH.read_text())
    pre_clean = {a: e["clean_name"]
                 for a, e in pre["entries"].items()}

    # 2. move the sources.
    moved = {}
    for addr, row in sorted(POOL.items()):
        ext = ".rs" if row["kind"] == "rs" else ".c"
        text = (HERE / "variants" / f"{addr}{ext}").read_text()
        old_path = DECOMP / row["src"]
        new_rel = str(Path(row["src"]).parent /
                      (row["symbol_var"] + ext))
        new_path = DECOMP / new_rel
        assert not new_path.exists(), new_path
        assert not ADDRTOK.search(text), addr
        new_path.write_text(text)
        old_path.unlink()
        moved[addr] = {"from": row["src"], "to": new_rel}
    (HERE / "stage-moves.json").write_text(
        json.dumps(moved, indent=1, sort_keys=True))

    # 3. regenerate the registry and verify stability.
    p = subprocess.run(
        [sys.executable,
         str(DECOMP / "cleanup" / "gen_name_registry.py"),
         "--census", str(HERE / "registry-census-post.json")],
        cwd=ROOT, capture_output=True, text=True)
    if p.returncode != 0:
        print("REGISTRY GENERATION FAILED after staging:\n",
              p.stdout, p.stderr)
        return 1
    post = json.loads(REG_PATH.read_text())
    problems = []
    for addr, row in POOL.items():
        e = post["entries"].get(addr)
        if e is None:
            problems.append(f"{addr}: missing post-staging")
        elif e["symbol"] != row["symbol_var"] or \
                e["clean_name"] != row["symbol_var"]:
            problems.append(f"{addr}: post entry {e}")
    changed = {a: (pre_clean[a], e["clean_name"])
               for a, e in post["entries"].items()
               if a in pre_clean and
               e["clean_name"] != pre_clean[a]}
    if changed:
        problems.append(f"clean names changed: {changed}")
    print(json.dumps({
        "moved": len(moved), "problems": problems,
        "registry_count": post["count"],
        "named_rows": sum(1 for e in post["entries"].values()
                          if e["named"])}, indent=1))
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
