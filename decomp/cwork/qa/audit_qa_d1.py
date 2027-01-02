#!/usr/bin/env python3
"""QA-D1 build-input integrity hash audit (audit only, no source edits).

For each of the 573 v10 placed records: resolve the build source exactly
as build_segment does (ledger c_conversion.source, in-tree under decomp/),
sha256 it in this tree (qa-d1 @ oz-v8 tip) and on origin/main, and compare
against every recorded hash tied to gate evidence:
  - PC landing after-hashes (origin/main decomp/cwork/pc/after-hashes.txt)
  - W9 source audit (p3b2s/p1w9/w9-source-audit.json: sha_wt / sha_main)
Gate verdict presence: population.json evidence string + account files.
Outputs audit-qa-d1.csv + audit-qa-d1-summary.json beside this script.
"""
import csv, glob, hashlib, json, re, subprocess, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]          # repo root
DECOMP = ROOT / "decomp"
QA = DECOMP / "cwork/qa"

def sha(b): return hashlib.sha256(b).hexdigest()
def git_show(ref, path):
    r = subprocess.run(["git", "-C", str(ROOT), "show", f"{ref}:{path}"],
                       capture_output=True)
    return r.stdout if r.returncode == 0 else None
def git_log1(ref, path):
    r = subprocess.run(["git", "-C", str(ROOT), "log", "-1",
                        "--format=%H %cI", ref, "--", path],
                       capture_output=True, text=True)
    return r.stdout.strip() or None

placed = json.loads((DECOMP / "cwork/oz/p3b2s/placed-w9.json").read_text())
in_span = [r["addr"].lower() for r in placed["in_span"]]
reloc = [r["addr"].lower() for r in placed["relocated"]]
addrs = in_span + reloc
assert len(addrs) == 573 and len(set(addrs)) == 573, len(addrs)
route_of = {a: "in-span" for a in in_span} | {a: "relocated" for a in reloc}

pop = json.loads((DECOMP / "cwork/oz/p3b1/population.json").read_text())
pop_by = {r["address"].lower(): r for r in pop["records"]}
assert set(pop_by) == set(addrs), (len(pop_by), len(set(pop_by) & set(addrs)))

led = json.loads((DECOMP / "ledger.json").read_text())
led_main = json.loads(git_show("origin/main", "decomp/ledger.json"))

w9 = json.loads((DECOMP / "cwork/oz/p3b2s/p1w9/w9-source-audit.json").read_text())
w9_by = {r["addr"].lower(): r for r in w9["rows"]}

def parse_hashes(txt):
    out = {}
    for line in (txt or b"").decode().splitlines():
        m = re.match(r"^([0-9a-f]{64}|ABSENT)\s+(.+)$", line.strip())
        if m: out[m.group(2).strip()] = m.group(1)
    return out
pc_after = parse_hashes(git_show("origin/main", "decomp/cwork/pc/after-hashes.txt"))
pc_before = parse_hashes(git_show("origin/main", "decomp/cwork/pc/before-hashes.txt"))

# verdict evidence: account / bfndiff files anywhere under cwork/oz keyed by addr
verdict_files = {}
for pat in ("decomp/cwork/oz/**/account-*.json", "decomp/cwork/oz/**/regate-*.json",
            "decomp/cwork/oz/p3b2s/bfndiff-*.json", "decomp/cwork/oz/**/account_*.json"):
    for f in glob.glob(str(ROOT / pat), recursive=True):
        m = re.search(r"(0x)?([0-9a-f]{8})", Path(f).name)
        if m:
            a = "0x" + m.group(2)
            if a in route_of: verdict_files.setdefault(a, []).append(
                str(Path(f).relative_to(ROOT)))
# W9/W10 campaign accounts that cover many records at once
campaign_files = ["decomp/cwork/oz/p3b2s/p1w9/w9-reloc-gate.json",
                  "decomp/cwork/oz/p3b2s/p1w9/w9-pregate.json",
                  "decomp/cwork/oz/p3b2s/p1w9/w9-byteacct-buildform.json",
                  "decomp/cwork/oz/p3b2s/p1w10/w10-bytes.json",
                  "decomp/cwork/oz/p3b2s/ph-audit-w9.json",
                  "decomp/cwork/oz/p3b2s/ph-audit-w10.json"]
campaign_text = {}
for cf in campaign_files:
    p = ROOT / cf
    campaign_text[cf] = p.read_text(errors="ignore") if p.exists() else ""

rows = []
for a in addrs:
    src_qa = ((led.get(a) or {}).get("c_conversion") or {}).get("source") or ""
    src_main = ((led_main.get(a) or {}).get("c_conversion") or {}).get("source") or ""
    f_qa = (DECOMP / src_qa).read_bytes() if src_qa and (DECOMP / src_qa).exists() else None
    f_main = git_show("origin/main", f"decomp/{src_main}") if src_main else None
    sha_qa = sha(f_qa) if f_qa is not None else None
    sha_main = sha(f_main) if f_main is not None else None
    w = w9_by.get(a) or {}
    w9_wt, w9_main = w.get("sha_wt"), w.get("sha_main")
    pc_path = f"decomp/{src_qa}"
    pc_hash = pc_after.get(pc_path)
    vf = sorted(set(verdict_files.get(a, [])))
    camp = [cf for cf, t in campaign_text.items() if a in t]
    verdict = bool(vf or camp or (pop_by[a].get("evidence")))
    cross_diff = (src_qa != src_main) or (sha_qa != sha_main)

    # classification
    if pc_hash and sha_qa == pc_hash:
        cls, tier = "HASH-MATCH", "gate-landing hash (PC after-hashes, origin/main)"
    elif sha_qa is not None and sha_qa == w9_wt:
        cls, tier = "HASH-MATCH", "W9 source-audit hash (oz tree state the v10 build consumed; v10 acceptance W10 ran on the segment built from it)"
    elif sha_qa is not None and w9_main and sha_qa == w9_main and sha_qa != w9_wt:
        cls, tier = "HASH-MATCH", "W9 source-audit main-side hash (= PC fixed form; synced in W9 step 3)"
    elif sha_qa is not None and (w9_wt or pc_hash or w9_main) and sha_qa not in (w9_wt, w9_main, pc_hash):
        cls, tier = "MISMATCH", "build hash differs from every recorded gated/audit hash"
    elif verdict:
        cls, tier = "VERDICT-ONLY", "gate verdict/account exists; no hash of gated source recorded"
    else:
        cls, tier = "NO-VERDICT", "no gate account or verdict evidence found"
    rows.append({
        "addr": a, "route": route_of[a], "set": pop_by[a].get("set"),
        "build_source": src_qa, "build_sha256": sha_qa,
        "main_source": src_main, "main_sha256": sha_main,
        "cross_tree_diff": cross_diff,
        "w9_sha_wt": w9_wt, "w9_sha_main": w9_main,
        "pc_after_hash": pc_hash, "pc_before_hash": pc_before.get(pc_path),
        "verdict_evidence": ";".join(vf + camp) or (pop_by[a].get("evidence") or ""),
        "classification": cls, "evidence_tier": tier,
    })

# ---- modules (scope 3) ----
mod_files = ["src/rust/teardown_log.rs", "src/rust/aacp_caps.rs",
             "src/rust/magicpairing.rs", "src/rust/magicpairing/siv_crypto.rs",
             "src/magicpairing/magicpairing.c", "src/include/magicpairing.h",
             "src/rust/shared/mod.rs", "src/rust/shared/handover_cluster.rs",
             "src/include/nvkey.h", "src/modules.json",
             "tools/jv4/nr-divergent-spans.json"]
mods = []
for rel in mod_files:
    p = DECOMP / rel
    b_qa = p.read_bytes() if p.exists() else None
    b_main = git_show("origin/main", f"decomp/{rel}")
    mods.append({"file": f"decomp/{rel}",
                 "qa_sha256": sha(b_qa) if b_qa is not None else None,
                 "main_sha256": sha(b_main) if b_main is not None else None,
                 "cross_tree_diff": (b_qa != b_main)})

# NR cluster .S forms: every cluster file named by modules.json / build is
# too broad; audit all decomp/src/app/cluster_*.S (byte-form sources).
clusters = []
for p in sorted((DECOMP / "src/app").glob("cluster_*.S")):
    rel = str(p.relative_to(DECOMP))
    b_main = git_show("origin/main", f"decomp/{rel}")
    clusters.append({"file": f"decomp/{rel}", "qa_sha256": sha(p.read_bytes()),
                     "main_sha256": sha(b_main) if b_main is not None else None,
                     "cross_tree_diff": p.read_bytes() != b_main})

# ---- build machinery (scope 4) ----
mach_files = ["tools/build_segment.py", "cwork/oz/p3b2/ext_build.py",
              "cwork/oz/p3b2/recipes-final-v8.json",
              "cwork/oz/p3b2s/allowlist-b2s.json", "cwork/oz/p3b2s/rescue-b2s.json",
              "cwork/oz/p3b1/population.json", "cwork/oz/p3b2s/placed-w9.json",
              "ledger.json"]
mach = []
for rel in mach_files:
    p = DECOMP / rel
    b_qa = p.read_bytes() if p.exists() else None
    b_main = git_show("origin/main", f"decomp/{rel}")
    mach.append({"file": f"decomp/{rel}",
                 "qa_sha256": sha(b_qa) if b_qa is not None else None,
                 "main_sha256": sha(b_main) if b_main is not None else None,
                 "cross_tree_diff": (b_qa != b_main),
                 "qa_last_commit": git_log1("HEAD", f"decomp/{rel}"),
                 "main_last_commit": git_log1("origin/main", f"decomp/{rel}")})

with open(QA / "audit-qa-d1.csv", "w", newline="") as f:
    wcsv = csv.DictWriter(f, fieldnames=list(rows[0].keys()))
    wcsv.writeheader(); wcsv.writerows(rows)
with open(QA / "audit-qa-d1-modules.csv", "w", newline="") as f:
    wcsv = csv.DictWriter(f, fieldnames=["file", "qa_sha256", "main_sha256", "cross_tree_diff"])
    wcsv.writeheader(); wcsv.writerows(mods + clusters)
with open(QA / "audit-qa-d1-machinery.csv", "w", newline="") as f:
    wcsv = csv.DictWriter(f, fieldnames=list(mach[0].keys()))
    wcsv.writeheader(); wcsv.writerows(mach)

from collections import Counter
summary = {
    "placed_total": len(rows),
    "by_class": dict(Counter(r["classification"] for r in rows)),
    "by_class_route": dict(Counter(f"{r['classification']}|{r['route']}" for r in rows)),
    "cross_tree_diff_records": sum(r["cross_tree_diff"] for r in rows),
    "modules_diff": [m["file"] for m in mods if m["cross_tree_diff"]],
    "clusters_total": len(clusters),
    "clusters_diff": [c["file"] for c in clusters if c["cross_tree_diff"]],
    "machinery_diff": [m["file"] for m in mach if m["cross_tree_diff"]],
    "mismatch_addrs": [r["addr"] for r in rows if r["classification"] == "MISMATCH"],
    "no_verdict_addrs": [r["addr"] for r in rows if r["classification"] == "NO-VERDICT"],
    "verdict_only_addrs": [r["addr"] for r in rows if r["classification"] == "VERDICT-ONLY"],
}
(QA / "audit-qa-d1-summary.json").write_text(json.dumps(summary, indent=1))
print(json.dumps(summary, indent=1))
