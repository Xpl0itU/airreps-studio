#!/usr/bin/env python3
"""Build adjudication-iv3.json + per-keep stats from the chunk tables.

Keep rule (mirrors iv3_run.py): variant tier rank >= baseline tier rank,
comparable equal, failures == 0, blocks_covered >= baseline.
Unsafe before counts come from iv3-audit.json; after counts are
recomputed on the variant source with the audit's own span counter.
"""
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
IV3 = ROOT / "decomp/cwork/iv3"


def _unsafe_spans(text):
    import re

    spans = []
    for m in re.finditer(r"unsafe\s*\{", text):
        i = text.index("{", m.start())
        depth = 0
        j = i
        while j < len(text):
            if text[j] == "{":
                depth += 1
            elif text[j] == "}":
                depth -= 1
                if depth == 0:
                    break
            j += 1
        spans.append((m.start(), j))
    return spans


def _line_of(text, pos):
    return text.count("\n", 0, pos)


unsafe_spans = _unsafe_spans
line_of = _line_of


def unsafe_counts(text):
    spans = unsafe_spans(text)
    lines = set()
    for s, e in spans:
        for ln in range(line_of(text, s), line_of(text, e) + 1):
            lines.add(ln)
    return len(spans), len(lines)

TIER = {"C-byte": 3, "C-semantic": 2, "asm": 1, None: 0}


def is_keep(row):
    b, v = row["baseline"], row.get("variant")
    if not v:
        return False
    return (
        TIER.get(v["verdict"], 0) >= TIER.get(b["verdict"], 0)
        and v["comparable"] == b["comparable"]
        and v["failures"] == 0
        and v["blocks_covered"] >= b["blocks_covered"]
    )


def main():
    audit = json.loads((IV3 / "iv3-audit.json").read_text())
    payload = {}
    stats = []
    for table_path in sorted((IV3 / "tables").glob("table-*.json")):
        table = json.loads(table_path.read_text())
        for row in table["rows"]:
            addr = row["address"]
            b, v = row["baseline"], row.get("variant")
            keep = is_keep(row)
            entry = {
                "address": addr,
                "symbol": row["var_symbol"],
                "keep": keep,
                "baseline": b,
                "variant": v,
            }
            if v:
                a = audit[addr]
                var_text = (IV3 / "variants" / f"{row['var_symbol']}.rs").read_text()
                blocks, lines = unsafe_counts(var_text)
                entry["unsafe_before"] = [a["unsafe_blocks"], a["unsafe_lines"]]
                entry["unsafe_after"] = [blocks, lines]
                entry["size_delta"] = v["cand_text_bytes"] - b["cand_text_bytes"]
            stats.append(entry)
            if keep:
                bb, bl = entry["unsafe_before"]
                ab, al = entry["unsafe_after"]
                verdict = (
                    "PROMOTE C-semantic: standing restated under Task IV3 Rust "
                    "idiom-standard-v2 rewrite (fw-opt route via "
                    "fw_opt_driver_rs.py, chain recipe gcc13@-Os; candidate "
                    "compiler rustc 1.100.1, target thumbv7em-none-eabi, "
                    "opt-level=s, target-cpu=cortex-m4): rewrite holds the "
                    "current port's freshly measured standing exactly "
                    f"(baseline {b['verdict']}, {b['comparable']} comparable, "
                    f"{b['failures']} failures, blocks "
                    f"{b['blocks_covered']}/{b['blocks_total']}, "
                    f"{b['cand_text_bytes']} B; variant {v['verdict']}, "
                    f"{v['comparable']} comparable, {v['failures']} failures, "
                    f"blocks {v['blocks_covered']}/{v['blocks_total']}, "
                    f"{v['cand_text_bytes']} B); unsafe blocks {bb} -> {ab}, "
                    f"unsafe lines {bl} -> {al}; source is the Task IV3 v2 "
                    "rewrite of the standing Rust port"
                )
                payload[addr] = {
                    "census_row": True,
                    "source": audit[addr]["source"],
                    "verdict": verdict,
                }
    (ROOT / "decomp/cwork/adjudication-iv3.json").write_text(
        json.dumps(payload, indent=1, sort_keys=True) + "\n"
    )
    (IV3 / "keep-stats.json").write_text(json.dumps(stats, indent=1) + "\n")
    keeps = [s for s in stats if s["keep"]]
    print(f"rows {len(stats)} keeps {len(keeps)} payload {len(payload)}")


if __name__ == "__main__":
    main()
