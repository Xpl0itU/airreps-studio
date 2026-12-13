#!/usr/bin/env python3
"""render_modules — re-render decomp/MODULES.md grade counts and
member tables from src/modules.json + names.json (Task AR).

The Task Q-era tables described the 454-function population; the
manifest has since grown to the full promoted set. This script
regenerates the §1 result paragraph and the whole of §7 from the
current manifest, and replaces the stale Task Y note with a
re-render note. Method/attribution prose is untouched.
"""
import json
import re
from pathlib import Path

DECOMP = Path(__file__).resolve().parent.parent.parent
mods = json.loads((DECOMP / "src/modules.json").read_text())
names = json.loads((DECOMP / "names.json").read_text())
fns = mods["functions"]
views = mods["decompiled_views"]

import collections
grades = collections.Counter()
for e in list(fns.values()) + list(views.values()):
    grades[e["attribution"]] += 1
total = len(fns) + len(views)


def disp_name(addr, ent):
    n = names.get(addr, {}).get("name")
    return n if n else ent.get("symbol", "—")


def file_rows(entries):
    by_file = collections.defaultdict(list)
    for addr, e in entries.items():
        by_file[e["file"]].append((int(addr, 16), addr, e))
    for f in by_file:
        by_file[f].sort()
    return by_file


fn_files = file_rows(fns)
view_files = file_rows(views)

lines = []
lines.append("## 7. Member tables")
lines.append("")
lines.append("Generated from `src/modules.json` + `names.json`. Full "
             "per-function rows for the small modules; per-file "
             "summaries for the band-filed modules (every member is "
             "listed in `modules.json`).")
lines.append("")
lines.append("### startup / nvdm / bt-dm2l (full member lists)")
lines.append("")
lines.append("| Address | Name | Grade | File |")
lines.append("|---|---|---|---|")
full_prefixes = ("startup/", "nvdm/", "bt/dm2l/")
for f in sorted(fn_files):
    rel = f[len("src/"):] if f.startswith("src/") else f
    if not rel.startswith(full_prefixes):
        continue
    for _, addr, e in fn_files[f]:
        lines.append(f"| {addr.upper().replace('X', 'x')} | "
                     f"{disp_name(addr, e)} | {e['attribution']} | "
                     f"{rel} |")
for f in sorted(view_files):
    rel = f[len("src/"):] if f.startswith("src/") else f
    if "bt/dm2l/" not in rel:
        continue
    for _, addr, e in view_files[f]:
        lines.append(f"| {addr.upper().replace('X', 'x')} | "
                     f"{disp_name(addr, e)} | {e['attribution']} | "
                     f"{rel} — readable-C view |")
lines.append("")
lines.append("### bt/lc (per-file summary)")
lines.append("")
lines.append("| File | Members | Address range |")
lines.append("|---|---|---|")
for f in sorted(fn_files):
    rel = f[len("src/"):] if f.startswith("src/") else f
    if not rel.startswith("bt/lc/"):
        continue
    rows = fn_files[f]
    lines.append(f"| {rel} | {len(rows)} | "
                 f"{rows[0][1].upper().replace('X', 'x')} – "
                 f"{rows[-1][1].upper().replace('X', 'x')} |")
for f in sorted(view_files):
    rel = f[len("src/"):] if f.startswith("src/") else f
    if "bt/lc/" not in rel:
        continue
    for _, addr, e in view_files[f]:
        lines.append(f"| {rel} | 1 | "
                     f"{addr.upper().replace('X', 'x')} – "
                     f"{addr.upper().replace('X', 'x')} |")
lines.append("")
lines.append("### unassigned (per-file summary)")
lines.append("")
lines.append("| File | Members | Address range |")
lines.append("|---|---|---|")
for f in sorted(view_files):
    rel = f[len("src/"):] if f.startswith("src/") else f
    if "unassigned/" not in rel:
        continue
    for _, addr, e in view_files[f]:
        lines.append(f"| {rel} | 1 | "
                     f"{addr.upper().replace('X', 'x')} – "
                     f"{addr.upper().replace('X', 'x')} |")
for f in sorted(fn_files):
    rel = f[len("src/"):] if f.startswith("src/") else f
    if not rel.startswith("unassigned/"):
        continue
    rows = fn_files[f]
    lines.append(f"| {rel} | {len(rows)} | "
                 f"{rows[0][1].upper().replace('X', 'x')} – "
                 f"{rows[-1][1].upper().replace('X', 'x')} |")
lines.append("")

doc = (DECOMP / "MODULES.md").read_text()
head, sep, _ = doc.partition("## 7. Member tables")
assert sep
doc = head + "\n".join(lines)

result_para = (
    f"Result for the {total} mapped functions ({len(fns)} in the "
    f"promoted set — 999 byte-identical plus the NVDM candidate — "
    f"and {len(views)} decompiled-only views): **known "
    f"{grades['known']}, evidence {grades['evidence']}, locality "
    f"{grades['locality']}, unassigned {grades['unassigned']}.** "
    "*(Re-rendered by Task AR, 2026-12-13, from the current "
    "`src/modules.json`; the tables in §7 are the same re-render. "
    "The Task Q-era text described the original 454-function "
    "population.)* The unassigned majority is the honest state of "
    "the evidence: most of the app segment (everything below "
    "~0x0829B000 and the app's own code throughout) contains no "
    "path strings at all — only the DM2L/LC controller components "
    "were built with full assert paths — and tiny leaves carry no "
    "references of their own. Unassigned functions are grouped by "
    "address band purely for navigation; the grouping claims "
    "nothing.")
doc = re.sub(r"Result for the 454 mapped functions.*?claims nothing\.",
             result_para, doc, flags=re.S)
(DECOMP / "MODULES.md").write_text(doc)
print("grades:", dict(grades), "total:", total)
print("MODULES.md re-rendered")
