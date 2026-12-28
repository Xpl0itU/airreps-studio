#!/usr/bin/env python3
"""Task IV audit: mechanical indicators over the pre-bar Rust ports.
Indicators only; the refactor decision per record is made by reading
the port. Rules are stated in RESULTS-IV."""
import json, re
from pathlib import Path
D = Path(__file__).resolve().parent.parent.parent  # decomp/
CW = D / "cwork"

def rows_of(p):
    t = json.loads(Path(p).read_text())
    return t["rows"] if isinstance(t, dict) else t

pop = {}  # addr -> {tranche, rs_symbol, size, build, file}
tabinfo = {}
for files in [sorted(CW.glob("ir-table-*.json")),
              [CW/"ir2"/f"table-b{i}.json" for i in range(1,5)],
              sorted((CW/"ir3").glob("table-*.json")),
              [CW/"ir4"/"table-b1.json"]]:
    for f in files:
        if not f.exists(): continue
        for r in rows_of(f):
            if r.get("decision") == "keep":
                tabinfo[r["address"]] = r
for tname in ["ir", "ir2", "ir3"]:
    p = json.loads((CW/f"adjudication-{tname}.json").read_text())
    for addr, e in p.get("adjudications", p).items():
        sym = Path(e["source"]).stem
        r = tabinfo.get(addr, {})
        pop[addr] = {"tranche": tname.upper(), "rs_symbol": sym,
                     "size": r.get("size"), "build": r.get("build", "gcc13@-Os")}
for r in rows_of(CW/"ir4"/"table-b1.json"):
    if r.get("decision") == "keep":
        pop[r["address"]] = {"tranche": "IR4b1", "rs_symbol": r["rs_symbol"],
                             "size": r["size"], "build": r["build"]}
# cross-check against payloads
print("population:", len(pop))

dec = {}
for f in [CW/"is"/"decisions.json", CW/"is2"/"decisions-is2.json"]:
    if f.exists():
        d = json.loads(f.read_text())
        for k, v in (d.get("names") or {}).items():
            dec[k] = v[0] if isinstance(v, list) else v
        for sect in ("ir2_claimed","ir2_claimed_late"):
            for k, v in (d.get(sect) or {}).items():
                if isinstance(v, dict): dec[k] = v.get("name") or v.get("proposed_name")
                elif isinstance(v, list): dec[k] = v[0]
IT_PILOT = {"0x081cf78c","0x0835be7c","0x08364062"}
REG = re.compile(r"^(a\d|r\d|v\d|p\d|param\d*|arg\d*|tmp\d*|val\d*|x\d|t\d)$")

def enclosing_fn(text, pos):
    fns = [(m.start(), m.group(1)) for m in re.finditer(r"fn\s+([A-Za-z_][\w]*)\s*\(", text)]
    cur = None
    for s, n in fns:
        if s < pos: cur = n
        else: break
    return cur

out = {}
for addr, meta in sorted(pop.items()):
    sym = meta["rs_symbol"]
    fp = D / "src" / "rust" / f"{sym}.rs"
    text = fp.read_text()
    entry = re.search(r"pub extern \"C\" fn\s+" + re.escape(sym) + r"\s*\(([^)]*)\)", text)
    params = []
    if entry:
        params = [p.split(":")[0].strip().lstrip("mut ").strip()
                  for p in entry.group(1).split(",") if p.strip()]
    params_proper = not any(REG.match(p) or re.fullmatch(r"a\d", p) for p in params)
    lets = re.findall(r"\blet\s+(?:mut\s+)?([A-Za-z_]\w*)", text)
    reg_locals = [n for n in lets if REG.match(n)]
    unsafe_blocks = []
    for m in re.finditer(r"unsafe\s*\{", text):
        fn = enclosing_fn(text, m.start())
        seg = text[m.start():m.start()+400]
        cls = "boundary" if fn == sym else "internal-helper"
        if re.search(r"\bstatic\b|::[A-Z_]{2,}\b|\b[A-Z][A-Z_]{3,}\b(?!\s*\()", seg) and "static" in seg:
            cls = "internal-static"
        unsafe_blocks.append({"fn": fn, "class": cls})
    unsafe_fns = len(re.findall(r"unsafe\s+fn", text))
    frame_model = "MaybeUninit" in text
    named = not sym.startswith("fn_")
    score = (0 if params_proper else 1) + (1 if len(reg_locals) >= 2 else 0) \
        + (1 if frame_model else 0) \
        + (1 if any(b["class"] != "boundary" for b in unsafe_blocks) or unsafe_fns else 0) \
        + (0 if named else 1)
    verdict = "idiomatic" if score == 0 else ("mixed" if score <= 2 else "raw port")
    out[addr] = {
        **meta, "file": f"src/rust/{sym}.rs", "entry_named": named,
        "params": params, "params_proper": params_proper,
        "register_style_locals": reg_locals, "frame_model": frame_model,
        "unsafe_blocks": unsafe_blocks, "unsafe_block_count": len(unsafe_blocks),
        "unsafe_fns": unsafe_fns,
        "understanding": "full" if named else "partial",
        "is_name_decision": dec.get(addr),
        "transliteration": verdict, "score": score,
        "it_pilot_excluded": addr in IT_PILOT,
        "falls_short": score >= 1,
    }
(CW/"iv"/"iv-audit.json").write_text(json.dumps(out, indent=1) + "\n")
from collections import Counter
print("audited:", len(out), Counter(v["transliteration"] for v in out.values()))
print("falls short:", sum(v["falls_short"] for v in out.values()),
      "IT-excluded:", sum(v["it_pilot_excluded"] for v in out.values()))
print("unsafe blocks total:", sum(v["unsafe_block_count"] for v in out.values()),
      "internal:", sum(1 for v in out.values() for b in v["unsafe_blocks"] if b["class"]!="boundary"))
