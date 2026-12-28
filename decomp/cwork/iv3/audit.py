#!/usr/bin/env python3
"""Task IV3 v2 audit: mechanical indicators over the integrated Rust
ports, graded against docs/rust-idiom-standard.md (v2). Indicators
only; the rewrite decision per record is made by reading the port
and its C original. Population: ledger rows whose c_conversion.source
is a Rust file, minus the IX demonstration set (10) and IV2's active
batch (60, from iv2/sel-*.json). IR5's 60 unintegrated files are out
of scope (IR5 owns them, ports to v2 directly)."""
import json, re
from pathlib import Path
D = Path(__file__).resolve().parent.parent.parent  # decomp/
CW = D / "cwork"
REPO = D.parent

DEMO = {"0x081eaea8","0x082476bc","0x0823abf4","0x081e05d8","0x0821480c",
        "0x0820c358","0x081ecfe8","0x082e5cb0","0x0827d4c0","0x081f3aa4"}
iv2 = set()
for f in sorted((CW/"iv2").glob("sel-*.json")):
    d = json.loads(f.read_text())
    for r in (d["rows"] if isinstance(d, dict) else d): iv2.add(r["address"])

led = json.loads((D/"ledger.json").read_text())
pop = {}
for addr, row in led.items():
    cc = row.get("c_conversion")
    if isinstance(cc, dict) and isinstance(cc.get("source"), str) and "/rust/" in cc["source"]:
        pop[addr] = {"source": cc["source"], "size": row.get("size"), "form": cc.get("form")}

# build configs from every tranche table that carries them
build = {}
def rows_of(p):
    try: t = json.loads(Path(p).read_text())
    except Exception: return []
    return t["rows"] if isinstance(t, dict) else t
for pat in ["ir-table-*.json", "ir2/table-*.json", "ir3/table-*.json",
            "ir4/table-*.json", "iv/tables/*.json", "ix/tables/*.json"]:
    for f in sorted(CW.glob(pat)):
        for r in rows_of(f):
            if r.get("address") and r.get("build"): build[r["address"]] = r["build"]
ivaudit = json.loads((CW/"iv"/"iv-audit.json").read_text())
dec = {}
for f in [CW/"is"/"decisions.json", CW/"is2"/"decisions-is2.json"]:
    if f.exists():
        d = json.loads(f.read_text())
        for k, v in (d.get("names") or {}).items():
            dec[k] = v[0] if isinstance(v, list) else v
        for sect in ("ir2_claimed", "ir2_claimed_late"):
            for k, v in (d.get(sect) or {}).items():
                if isinstance(v, dict): dec[k] = v.get("name") or v.get("proposed_name")
                elif isinstance(v, list): dec[k] = v[0]

REG = re.compile(r"^(a\d|r\d|v\d|p\d|param\d*|arg\d*|tmp\d*|val\d*|x\d|t\d)$")

def unsafe_spans(text):
    """(start,end) char spans of unsafe { } blocks, brace-matched."""
    spans = []
    for m in re.finditer(r"unsafe\s*\{", text):
        i = text.index("{", m.start()); depth = 0; j = i
        while j < len(text):
            if text[j] == "{": depth += 1
            elif text[j] == "}":
                depth -= 1
                if depth == 0: break
            j += 1
        spans.append((m.start(), j))
    return spans

def line_of(text, pos): return text.count("\n", 0, pos)

out = {}
for addr, meta in sorted(pop.items()):
    if addr in DEMO or addr in iv2: continue
    fp = REPO / "decomp" / meta["source"]
    text = fp.read_text()
    sym = Path(meta["source"]).stem
    entry = re.search(r"pub extern \"C\" fn\s+" + re.escape(sym) + r"\s*\(([^)]*)\)", text)
    params = []
    if entry:
        params = [p.split(":")[0].strip().lstrip("mut ").strip()
                  for p in entry.group(1).split(",") if p.strip()]
    reg_params = [p for p in params if REG.match(p) or re.fullmatch(r"a\d", p)]
    lets = re.findall(r"\blet\s+(?:mut\s+)?([A-Za-z_]\w*)", text)
    reg_locals = [n for n in lets if REG.match(n)]
    spans = unsafe_spans(text)
    ulines = set()
    for s, e in spans:
        for ln in range(line_of(text, s), line_of(text, e) + 1): ulines.add(ln)
    # entry body span for the function-wide test
    wide = False
    if entry:
        bstart = text.index("{", entry.start())
        depth = 0; j = bstart
        while j < len(text):
            if text[j] == "{": depth += 1
            elif text[j] == "}":
                depth -= 1
                if depth == 0: break
            j += 1
        body_lines = max(1, line_of(text, j) - line_of(text, bstart))
        for s, e in spans:
            if bstart < s < j and (line_of(text, e) - line_of(text, s)) >= 0.75 * body_lines:
                wide = True
    refused = []
    for pat, name in [(r"copy_from_slice", "copy_from_slice"), (r"\.fill\s*\(" , "slice_fill"),
                      (r"write_bytes", "write_bytes"), (r"get_unchecked", "get_unchecked"),
                      (r"\.unwrap\s*\(", "unwrap"), (r"\.expect\s*\(", "expect"),
                      (r"sort_unstable|\.sort\s*\(", "sort")]:
        if re.search(pat, text): refused.append(name)
    zero_init = bool(re.search(r"=\s*\[\s*0\s*(?:u8|u16|u32)?\s*;", text))
    idx_loops = len(re.findall(r"for\s+\w+\s+in\s+0\s*\.\.", text))
    iter_adapters = len(re.findall(r"\.iter\s*\(|\.iter_mut\s*\(|\.zip\s*\(|\.fold\s*\(|\.enumerate\s*\(|\.find\s*\(|\.find_map\s*\(|\.map\s*\(|chunks_exact|\.windows\s*\(", text))
    lit_offsets = len(re.findall(r"\.(?:add|offset)\s*\(\s*\d", text))
    has_struct = "#[repr(C)]" in text
    viol = []
    if wide: viol.append("function_wide_unsafe")
    if refused: viol.append("refused_idiom")
    if zero_init: viol.append("zero_init_literal")
    if idx_loops and not iter_adapters: viol.append("c_shaped_index_loop")
    if lit_offsets and not has_struct: viol.append("offset_arithmetic_no_struct")
    if reg_params or len(reg_locals) >= 2: viol.append("register_style_names")
    named = not sym.startswith("fn_")
    if not named: viol.append("entry_unnamed")
    iv = ivaudit.get(addr, {})
    understanding = iv.get("understanding") or ("full" if named else "partial")
    out[addr] = {**meta, "symbol": sym, "build": build.get(addr, "gcc13@-Os"),
        "entry_named": named, "params": params, "register_params": reg_params,
        "register_locals": reg_locals, "unsafe_blocks": len(spans),
        "unsafe_lines": len(ulines), "function_wide_unsafe": wide,
        "refused_idioms": refused, "zero_init_literal": zero_init,
        "index_loops": idx_loops, "iterator_adapters": iter_adapters,
        "literal_offsets": lit_offsets, "repr_c_struct": has_struct,
        "maybe_uninit": "MaybeUninit" in text,
        "understanding": understanding, "is_name_decision": dec.get(addr),
        "violations": viol,
        "v2_body_fail": any(v != "entry_unnamed" for v in viol),
        "v2_fail": bool(viol)}
(CW/"iv3"/"iv3-audit.json").write_text(json.dumps(out, indent=1) + "\n")
from collections import Counter
print("audited:", len(out), "of population", len(pop), "(demo", len(DEMO & set(pop)),
      "+ IV2", len(iv2 & set(pop)), "excluded)")
print("v2 fail:", sum(v["v2_fail"] for v in out.values()),
      "body fail:", sum(v["v2_body_fail"] for v in out.values()))
c = Counter()
for v in out.values():
    for x in v["violations"]: c[x] += 1
print("violation classes:", dict(c))
