#!/usr/bin/env python3
"""Task JC placement census: Rust-ported records vs the segment
build's placed set, plus per-port size-fit and symbol-surface
audit under the IR pipeline's recorded rustc config."""
import json, re, subprocess, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
import pipeline as P

DECOMP = Path(__file__).resolve().parents[2]
OUT = Path(__file__).resolve().parent
RUSTC = str(Path.home() / ".cargo" / "bin" / "rustc")
OPT_MAP = {"-Os": "s", "-O2": "2", "-O1": "1", "-O0": "0"}
NM, OBJDUMP = P.NM, str(P.TC_BIN / "arm-none-eabi-objdump")

led = json.loads(P.LEDGER.read_text())
man = json.loads((DECOMP / "src" / "modules.json").read_text())["functions"]

def uses_float(p):
    return re.search(r"\bf32\b|\bf64\b", p.read_text(errors="ignore")) is not None

ported = {}
for key, row in led.items():
    cc = row.get("c_conversion") or {}
    src = cc.get("source") or ""
    if src.endswith(".rs"):
        ported[key] = (row, cc)

placed_raw = {k for k, ent in man.items()
              if led.get(k, {}).get("byte_compare") == "PASS"}
print(f"ported={len(ported)} placed_raw={len(placed_raw)} "
      f"intersection={len(set(ported) & placed_raw)}")

rows, problems = [], []
done = set()
rowsf = OUT / "census-rows.jsonl"
if rowsf.exists():
    for ln in rowsf.read_text().splitlines():
        if ln.strip():
            r = json.loads(ln); rows.append(r); done.add(r["addr"])
    print(f"resume: {len(rows)} rows already done", flush=True)
for key, (row, cc) in sorted(ported.items()):
    if key in done:
        continue
    src = DECOMP / cc["source"]
    if not src.exists():
        problems.append([key, "source missing on disk"]); continue
    cfg = cc.get("probe_semantic_build") or "gcc13@-Os"
    opt = OPT_MAP[cfg.split("@")[-1]] if "@" in cfg else "s"
    target = "thumbv7em-none-eabihf" if uses_float(src) else "thumbv7em-none-eabi"
    obj = OUT / "obj" / (src.stem + ".o")
    r = subprocess.run([RUSTC, "--edition", "2021", "--crate-type", "lib",
                        "--emit", "obj", "--target", target,
                        "-C", f"opt-level={opt}", "-C", "codegen-units=1",
                        "-C", "panic=abort", "-C", "overflow-checks=off",
                        "-C", "debuginfo=0", "-C", "target-cpu=cortex-m4",
                        str(src), "-o", str(obj)],
                       capture_output=True, text=True)
    if r.returncode != 0:
        problems.append([key, "rustc failed: " + r.stderr.strip().splitlines()[-1][:160]]); continue
    defined, undef = [], set()
    for line in subprocess.run([NM, str(obj)], capture_output=True, text=True).stdout.splitlines():
        parts = line.split()
        if len(parts) == 2 and parts[0] == "U": undef.add(parts[1])
        elif len(parts) == 3 and parts[1] in "Tt": defined.append(parts[2])
    secs = {}
    for line in subprocess.run([OBJDUMP, "-h", str(obj)], capture_output=True, text=True).stdout.splitlines():
        p = line.split()
        if len(p) >= 3 and p[1].startswith("."):
            try: secs[p[1]] = int(p[2], 16)
            except ValueError: pass
    entry = defined[0] if len(defined) == 1 else None
    text_sec = f".text.{entry}" if entry else None
    text_size = secs.get(text_sec) if text_sec else None
    extra = {s: n for s, n in secs.items()
             if n and not s.startswith(".text.") and not s.startswith(".ARM")
             and s not in (".symtab", ".strtab", ".shstrtab")}
    bad_undef = sorted(u for u in undef
                       if not re.fullmatch(r"ext_[0-9a-f]{8}", u)
                       and u != entry)
    rec = {"addr": key, "form": cc.get("form"), "by": cc.get("by"),
                 "source": cc["source"], "entry": entry,
                 "defined_text_symbols": defined,
                 "span": row.get("size"), "rust_text_bytes": text_size,
                 "fits_span": (text_size is not None and row.get("size") is not None
                               and text_size <= row["size"]),
                 "extra_alloc_sections": extra,
                 "bad_undef": bad_undef, "config": cfg}
    rows.append(rec)
    with open(rowsf, "a") as fh:
        fh.write(json.dumps(rec) + "\n")
    print("row", key, rec["rust_text_bytes"], "span", rec["span"], flush=True)

fit = [r for r in rows if r["fits_span"]]
over = [r for r in rows if r["fits_span"] is False]
print(f"compiled={len(rows)} problems={len(problems)} fit={len(fit)} over={len(over)}")
print(f"rust bytes total={sum(r['rust_text_bytes'] or 0 for r in rows)} "
      f"span bytes total={sum(r['span'] or 0 for r in rows)}")
print(f"fit rust bytes={sum(r['rust_text_bytes'] for r in fit)} "
      f"over rust bytes={sum(r['rust_text_bytes'] for r in over)} "
      f"over span bytes={sum(r['span'] for r in over)}")
print(f"multi-defined={sum(1 for r in rows if len(r['defined_text_symbols'])!=1)} "
      f"extra-sections={sum(1 for r in rows if r['extra_alloc_sections'])} "
      f"bad-undef={sum(1 for r in rows if r['bad_undef'])}")
json.dump({"ported": len(ported), "placed_raw": len(placed_raw),
           "intersection": sorted(set(ported) & placed_raw),
           "rows": rows, "problems": problems},
          open(OUT / "census.json", "w"), indent=1)
for r in over[:15]:
    print("OVER", r["addr"], "span", r["span"], "rust", r["rust_text_bytes"], r["entry"])
for p in problems: print("PROBLEM", p)
