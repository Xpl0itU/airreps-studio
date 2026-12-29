#!/usr/bin/env python3
"""nu_identity — Task NU: per-record source-identity audit.

For every Rust-port pool record with a landed benchmark row
(snapshot 4 / NC3-A / MZ), decide whether the landed row may
be reused in snapshot 5: the record's C-candidate source
and Rust-port source must be byte-identical between the
commit the landed row was measured on (its basis commit)
and current HEAD. Identity is checked on git blob ids:
the basis RS path comes from the basis commit's own
ledger (ports were renamed by the naming migration), the
HEAD RS path from the HEAD ledger; the C path from the
tranche sel files (landed artefacts).

A C file missing at HEAD is frozen history (a fresh run
recovers the landed csrc copy / the deletion-commit
content, both deterministic) and counts as identical,
noted as c_frozen. Any other mismatch marks the record
for fresh measurement.

Output: decomp/cwork/nu/identity.json
"""
import csv
import json
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
REPO = DECOMP.parent
OUT = DECOMP / "cwork" / "nu"

MJ = "62d8b53c9aa2371ce39dca46530229625c20782e"
JV2 = "743bb2bd00ddf6de4e82c37adcdae032aed93e55"
S3 = "c6d7dcea11d26e933d32f7efc12193bb824cf8e4"
NC3A = "2f45d145dd6b937a1a228349ce05bafc0ba13bc9"

sys.path.insert(0, str(HERE))
import nu_run  # noqa: E402

_tree_cache = {}


def blob(commit, rel):
    """rel is relative to decomp/. Returns blob sha or None.
    Bulk: one ls-tree per commit, cached."""
    if commit not in _tree_cache:
        p = subprocess.run(
            ["git", "ls-tree", "-r", commit, "--", "decomp/src"],
            capture_output=True, text=True, cwd=REPO)
        tree = {}
        for ln in p.stdout.splitlines():
            meta, path = ln.split("\t", 1)
            sha = meta.split()[2]
            tree[path[len("decomp/"):]] = sha
        _tree_cache[commit] = tree
    return _tree_cache[commit].get(rel)


def ledger_at(commit):
    p = subprocess.run(["git", "show", f"{commit}:decomp/ledger.json"],
                       capture_output=True, text=True, cwd=REPO)
    return json.loads(p.stdout)


def added_commit(rel):
    p = subprocess.run(
        ["git", "log", "--diff-filter=A", "--format=%H", "-1",
         "origin/main", "--", f"decomp/{rel}"],
        capture_output=True, text=True, cwd=REPO)
    return p.stdout.strip() or None


def main():
    sel = nu_run.load_selection()
    led_head = json.loads((DECOMP / "ledger.json").read_text())
    pool = {}
    for a, v in led_head.items():
        src = (v.get("c_conversion") or {}).get("source", "")
        if src.startswith("src/rust/") and src.endswith(".rs"):
            pool[a] = src
    # 0x081e672c: ported by NB-S2; its ledger source still
    # names the C file, snapshot 4 carries its row.
    pool["0x081e672c"] = None

    def rd(p):
        with open(DECOMP / "cwork" / p) as f:
            return {r["address"]: r for r in csv.DictReader(f)}
    s4 = rd("nb-benchmarks-snapshot4.csv")
    mz = rd("mz-benchmarks.csv")
    nc = rd("nc3a-benchmarks.csv")

    ledgers = {}
    payload_maps = {}

    def payload_rs_path(addr, commit):
        if commit not in payload_maps:
            m = {}
            for name in ("adjudication-ir.json",
                         "adjudication-ir2.json",
                         "adjudication-ir3.json",
                         "adjudication-ir4.json",
                         "adjudication-ir5.json",
                         "adjudication-ir6.json",
                         "adjudication-ir7.json",
                         "adjudication-ir8.json",
                         "adjudication-ir9.json"):
                p = subprocess.run(
                    ["git", "show",
                     f"{commit}:decomp/cwork/{name}"],
                    capture_output=True, text=True, cwd=REPO)
                if p.returncode != 0:
                    continue
                d = json.loads(p.stdout)
                for a, row in d.get(
                        "adjudications", d).items():
                    if isinstance(row, dict) and \
                            row.get("source"):
                        m[a] = row["source"]
            payload_maps[commit] = m
        return payload_maps[commit].get(addr)

    def basis_rs_path(addr, commit):
        if commit not in ledgers:
            ledgers[commit] = ledger_at(commit)
        conv = ledgers[commit].get(addr, {}).get(
            "c_conversion", {})
        return conv.get("source", "")

    verdicts = {}
    for addr in sorted(pool):
        rec = {"address": addr}
        # choose landed row + basis commit(s)
        if addr == "0x08210a60":
            # NK reverted the RS source to the JV2 content;
            # snapshot 4's row is the NB-S3 keep on the
            # reverted-away source. The row that describes
            # HEAD is the MZ jv2-fresh row.
            rec["landed"] = "mz"
            rec["row"] = mz[addr]
            bases = [JV2]
        elif addr in s4:
            rec["landed"] = "snapshot4"
            rec["row"] = s4[addr]
            b = s4[addr]["basis"]
            if b == "mj-snapshot-3":
                bases = [MJ]
            elif b == "jv2-placed (mj-reused)":
                bases = [MJ, JV2]
            elif b == "jv2-placed (jv2-fresh)":
                bases = [JV2]
            elif b.startswith("nb-s3-keep"):
                bases = [S3]
            elif b == "nb-s2-harvested":
                bases = None  # resolved below
            else:
                raise SystemExit(f"unknown basis {b} {addr}")
        elif addr in nc:
            rec["landed"] = "nc3a"
            rec["row"] = nc[addr]
            bases = [NC3A]
        else:
            rec["landed"] = None
            rec["row"] = None
            bases = None
        rec["basis_commits"] = bases
        if rec["landed"] is None:
            rec["verdict"] = "no-landed-row"
            verdicts[addr] = rec
            continue
        if bases is None:
            # nb-s2-harvested: basis = commit that added the
            # RS source file named by the HEAD-era NB record.
            # The RS file for 0x081e672c: find via git log on
            # any rust file whose name carries the address.
            import glob as g
            cand = [p.name for p in
                    (DECOMP / "src" / "rust").glob("*081e672c*")]
            assert len(cand) == 1, cand
            rel = f"src/rust/{cand[0]}"
            bases = [added_commit(rel)]
            rec["basis_commits"] = bases
            rec["rs_rel_basis"] = rel
        # RS identity: basis-ledger path at each basis
        # commit vs HEAD-ledger path at HEAD.
        head_rs = pool[addr]
        rs_ok = True
        rs_detail = []
        for bc in bases:
            bp = basis_rs_path(addr, bc) or rec.get(
                "rs_rel_basis")
            if (not bp or not bp.startswith("src/rust/")):
                bp = payload_rs_path(addr, bc) or bp
            if not bp or not bp.startswith("src/rust/"):
                rs_detail.append(f"{bc[:8]}:no-rs-path")
                rs_ok = False
                continue
            bb = blob(bc, bp)
            hb = blob("HEAD", head_rs) if head_rs else None
            same = (bb is not None and bb == hb)
            rs_detail.append(
                f"{bc[:8]}:{'same' if same else 'DIFF'}")
            rs_ok = rs_ok and same
        rec["rs_detail"] = rs_detail
        # C identity via the sel record (mj/nc3a loaders
        # cover every landed-row record except none).
        srec = sel.get(addr)
        c_ok = True
        c_detail = []
        if srec is None:
            c_detail.append("no-sel-record")
            c_ok = False
        else:
            cpath = srec["c_source"]
            hb = blob("HEAD", cpath)
            for bc in bases:
                bb = blob(bc, cpath)
                if bb is None and hb is None:
                    c_detail.append(f"{bc[:8]}:absent-both")
                elif bb is None:
                    c_detail.append(f"{bc[:8]}:added-later")
                    c_ok = False
                elif hb is None:
                    c_detail.append(f"{bc[:8]}:frozen")
                elif bb == hb:
                    c_detail.append(f"{bc[:8]}:same")
                else:
                    c_detail.append(f"{bc[:8]}:DIFF")
                    c_ok = False
        rec["c_detail"] = c_detail
        rec["verdict"] = "reuse" if (rs_ok and c_ok) \
            else "fresh-needed"
        verdicts[addr] = rec
    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / "identity.json").write_text(
        json.dumps(verdicts, indent=1))
    from collections import Counter
    print(Counter(v["verdict"] for v in verdicts.values()))
    for a, v in verdicts.items():
        if v["verdict"] != "reuse":
            print(a, v["verdict"], v.get("landed"),
                  v.get("rs_detail"), v.get("c_detail"))


if __name__ == "__main__":
    main()
