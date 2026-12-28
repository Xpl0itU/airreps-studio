#!/usr/bin/env python3
"""IR6 pool builder: integrated IJ-IJ4 readability keeps not yet
ported, validated against the ledger. Method is IR5's
build_pool.py, extended: the ported set adds
adjudication-ir5.json; ledger rows restated by Task IT (clean
-name renames) count as IJ-IJ4 keeps like Task IS restatements
did; the entry symbol is resolved registry-first
(decomp/cleanup/name-registry.json) so clean-name sources
derive; Task IT2's in-flight migration set (chunk files +
b1-order) is excluded by address; the four IR5-deferred
records are excluded here and handled as the batch head.
IJ5 keeps remain in the payload scan (all fell to the span
rule in IR4/IR5). IJ6+ are outside the briefed population.
"""
import glob, hashlib, json, re, subprocess
from pathlib import Path

DECOMP = Path(__file__).resolve().parent.parent.parent
REPO = DECOMP.parent

led = json.loads((DECOMP / "ledger.json").read_text())
sl = json.loads((DECOMP / "cwork/size-ledger-s865.json").read_text())
slrows = {r["address"]: r for r in (sl["rows"] if isinstance(sl, dict) else sl)}
mods = json.loads((DECOMP / "src/modules.json").read_text())
reg = json.loads((DECOMP / "cleanup/name-registry.json").read_text())
regent = reg.get("entries", {})
placed = set()
for a, v in mods.get("functions", {}).items():
    f = v.get("file", "")
    if f.endswith(".c"):
        placed.add(a.lower())

ported = set()
for f in ["adjudication-ir.json", "adjudication-ir2.json",
          "adjudication-ir3.json", "adjudication-ir4.json",
          "adjudication-ir5.json", "adjudication-ir6.json"]:
    p = json.loads((DECOMP / "cwork" / f).read_text())
    ported |= set((p.get("adjudications") or p).keys())

# Task IT2's active migration set (addresses), from its chunk
# files and the B1 order list.
it2 = set()
for f in glob.glob(str(DECOMP / "cwork/it2/chunk-*.json")) + \
         [str(DECOMP / "cwork/it2/b1-order.json")]:
    try:
        d = json.loads(Path(f).read_text())
    except Exception:
        continue
    def walk(x):
        if isinstance(x, dict):
            for k, v in x.items():
                if k in ("address", "addr") and isinstance(v, str):
                    it2.add(v.lower())
                else:
                    walk(v)
        elif isinstance(x, list):
            for v in x:
                walk(v)
    walk(d)

DEFERRED = set()  # IR5 deferred set: all four ported in IR6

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
                and cc.get("by") in ("Task IS", "Task IT")):
            drop(addr, f"not-integrated(by={cc.get('by')})"); continue
        if cc.get("form") != "C-semantic":
            drop(addr, f"form={cc.get('form')}"); continue
        src = cc.get("source") or ""
        if not src.endswith(".c"):
            drop(addr, "source-not-c"); continue
        if addr in ported or src.startswith("src/rust/"):
            drop(addr, "already-ported"); continue
        if addr in DEFERRED:
            drop(addr, "deferred-head"); continue
        if addr.lower() in it2:
            drop(addr, "it2-migration-set"); continue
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
            # Registry-first derivation for clean-name sources:
            # the registry's symbol for this address, if it is
            # defined in the file.
            rent = regent.get(addr) or {}
            rsym = rent.get("symbol")
            defs = [m.group(1) for m in re.finditer(
                r"^uint32_t\s+([A-Za-z_][A-Za-z0-9_]*)\s*\([^;]*\)\s*\{",
                text, re.M)]
            if rsym and rent.get("source") == src and rsym in defs:
                cands = [rsym]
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
print("it2 set size:", len(it2))
print("dropped:", {k: len(v) for k, v in dropped.items()})
