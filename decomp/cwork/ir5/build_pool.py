#!/usr/bin/env python3
"""IR5 pool builder: integrated IJ-IJ4 readability keeps not yet
ported, validated against the ledger (the integration record of
truth). Method is IR4's build_pool.py verbatim, extended: the
ported set now includes adjudication-ir4.json. Excludes:
already-ported (IR..IR4 payloads or ledger source under
src/rust/), segment-placed records (RESULTS-IR SS2 scope
limit), span < 40 B, sources missing/uncommitted/modified in
the working tree (another tranche in flight), entry symbol
not derivable from the source. IJ5's payload is a candidate
source as in IR4 (all its keeps fell to the span rule there);
IJ6 has no payload and no ledger rows at build time, so it
contributes nothing; IJ7/IJ8 keeps are integrated but outside
this batch's briefed population and are only censused in the
report, not drawn.
"""
import hashlib, json, re, subprocess
from pathlib import Path

DECOMP = Path(__file__).resolve().parent.parent.parent
REPO = DECOMP.parent

led = json.loads((DECOMP / "ledger.json").read_text())
sl = json.loads((DECOMP / "cwork/size-ledger-s865.json").read_text())
slrows = {r["address"]: r for r in (sl["rows"] if isinstance(sl, dict) else sl)}
mods = json.loads((DECOMP / "src/modules.json").read_text())
placed = set()
for a, v in mods.get("functions", {}).items():
    f = v.get("file", "")
    if f.endswith(".c"):
        placed.add(a.lower())

ported = set()
for f in ["adjudication-ir.json", "adjudication-ir2.json",
          "adjudication-ir3.json", "adjudication-ir4.json"]:
    p = json.loads((DECOMP / "cwork" / f).read_text())
    ported |= set((p.get("adjudications") or p).keys())

dirty = set(subprocess.run(["git", "status", "--porcelain"],
                           capture_output=True, text=True,
                           cwd=REPO).stdout.splitlines())
dirty_paths = set()
for ln in dirty:
    p = ln[3:].strip()
    if " -> " in p:
        p = p.split(" -> ")[1]
    dirty_paths.add(p)

PAYLOADS = [("ij", "Task IJ"), ("ij2", "Task IJ2"), ("ij3", "Task IJ3"),
            ("ij4", "Task IJ4"), ("ij5", "Task IJ5")]
pool, dropped = [], {}
def drop(addr, why):
    dropped.setdefault(why, []).append(addr)

for tag, task in PAYLOADS:
    p = json.loads((DECOMP / "cwork" / f"adjudication-{tag}.json").read_text())
    rows = p.get("adjudications") or p
    for addr, e in rows.items():
        if not (e.get("verdict") or "").startswith("PROMOTE"):
            continue
        row = led.get(addr)
        cc = (row or {}).get("c_conversion")
        if not isinstance(cc, dict):
            drop(addr, "no-ledger-conversion"); continue
        if cc.get("by") != task and not (
                tag in ("ij", "ij2", "ij3", "ij4")
                and cc.get("by") == "Task IS"):
            # Task IS restated 79 IJ-IJ4 rows when it renamed
            # their entries; those are still IJ-IJ4 keeps (IR4
            # ported 8 of them). Anything else is another
            # tranche's row, not this population.
            drop(addr, f"not-integrated(by={cc.get('by')})"); continue
        if cc.get("form") != "C-semantic":
            drop(addr, f"form={cc.get('form')}"); continue
        src = cc.get("source") or ""
        if not src.endswith(".c"):
            drop(addr, "source-not-c"); continue
        if addr in ported or src.startswith("src/rust/"):
            drop(addr, "already-ported"); continue
        size = row.get("size") or slrows.get(addr, {}).get("stock_span")
        if not size or size < 40:
            drop(addr, f"span={size}"); continue
        if addr in placed or slrows.get(addr, {}).get("evidence") == "segment-placed":
            drop(addr, "segment-placed"); continue
        rel = f"decomp/{src}"
        fpath = DECOMP / src
        if not fpath.exists():
            drop(addr, "source-missing"); continue
        if rel in dirty_paths:
            drop(addr, "source-modified-in-tree"); continue
        text = fpath.read_text(errors="ignore")
        hexs = f"{int(addr, 16):08x}"
        cands = [m.group(1) for m in re.finditer(
            r"^uint32_t\s+([A-Za-z_][A-Za-z0-9_]*)\s*\(", text, re.M)
            if m.group(1).endswith(hexs)]
        if len(cands) != 1:
            drop(addr, f"symbol-candidates={len(cands)}"); continue
        build = (cc.get("probe_semantic_build")
                 or slrows.get(addr, {}).get("build_config"))
        if not build:
            m2 = re.search(r"gcc\d+@-O\w+", cc.get("proof") or "")
            build = m2.group(0) if m2 else "gcc13@-Os"
        pool.append({
            "address": addr, "size": size, "source": src,
            "symbol": cands[0], "build": build, "form": cc["form"],
            "tranche": tag,
            "fp_hard": bool(re.search(r"\b_f32\b|\b_u32f\b", text)),
            "src_sha256": hashlib.sha256(fpath.read_bytes()).hexdigest(),
        })

pool.sort(key=lambda r: r["address"])
out = Path(__file__).parent
(out / "pool.json").write_text(json.dumps(pool, indent=1) + "\n")
(out / "pool-dropped.json").write_text(json.dumps(
    {k: sorted(v) for k, v in sorted(dropped.items())}, indent=1) + "\n")
from collections import Counter
print("pool:", len(pool), "by tranche:", dict(Counter(r["tranche"] for r in pool)))
print("buckets:", dict(Counter("S" if r["size"] < 128 else "M" if r["size"] < 256 else "L" for r in pool)))
print("builds:", dict(Counter(r["build"] for r in pool)))
print("fp_hard in pool:", sum(1 for r in pool if r["fp_hard"]))
print("dropped:", {k: len(v) for k, v in dropped.items()})
