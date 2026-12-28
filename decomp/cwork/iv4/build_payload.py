#!/usr/bin/env python3
"""Build adjudication-iv4.json + per-keep stats from the iv4 table.

Keep rule is the runner's own decision (iv4_run.py: variant tier >=
baseline tier, comparable equal, 0 failures, blocks covered >=
baseline); this script does not re-decide, it only accounts.
Unsafe before counts come from iv3-audit.json; after counts are
recomputed on the variant source with the audit's own span counter.
Axis-2 after grades come from the JM grader (iv3/audit_axis2.py).
"""
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
IV4 = ROOT / "decomp/cwork/iv4"
IV3 = ROOT / "decomp/cwork/iv3"
sys.path.insert(0, str(IV3))
from audit_axis2 import grade as axis2_grade  # noqa: E402
from build_payload import unsafe_counts  # noqa: E402


def main():
    audit = json.loads((IV3 / "iv3-audit.json").read_text())
    axis2_before = json.loads((IV3 / "iv3-axis2.json").read_text())
    table = json.loads((IV4 / "iv4-table.json").read_text())
    payload = {}
    stats = []
    for row in table["rows"]:
        addr = row["address"]
        b, v = row["baseline"], row.get("variant")
        keep = row.get("decision") == "keep"
        entry = {
            "address": addr,
            "symbol": row["var_symbol"],
            "keep": keep,
            "decision": row.get("decision"),
            "baseline": b,
            "variant": v,
        }
        if v:
            a = audit[addr]
            var_text = (IV4 / "variants" / f"{row['var_symbol']}.rs").read_text()
            blocks, lines = unsafe_counts(var_text)
            entry["unsafe_before"] = [a["unsafe_blocks"], a["unsafe_lines"]]
            entry["unsafe_after"] = [blocks, lines]
            entry["size_delta"] = v["cand_text_bytes"] - b["cand_text_bytes"]
            entry["axis2_unjustified_before"] = len(
                axis2_before[addr]["unjustified_blocks"])
            entry["axis2_unjustified_after"] = len(
                axis2_grade(var_text)["unjustified_blocks"])
        stats.append(entry)
        if keep:
            bb, bl = entry["unsafe_before"]
            ab, al = entry["unsafe_after"]
            verdict = (
                "PROMOTE C-semantic: standing restated under Task IV4 Rust "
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
                f"unsafe lines {bl} -> {al}; source is the Task IV4 v2 "
                "rewrite of the standing Rust port"
            )
            payload[addr] = {
                "census_row": True,
                "source": audit[addr]["source"],
                "verdict": verdict,
            }
    (ROOT / "decomp/cwork/adjudication-iv4.json").write_text(
        json.dumps(payload, indent=1, sort_keys=True) + "\n"
    )
    (IV4 / "keep-stats.json").write_text(json.dumps(stats, indent=1) + "\n")
    keeps = [s for s in stats if s["keep"]]
    print(f"rows {len(stats)} keeps {len(keeps)} payload {len(payload)}")


if __name__ == "__main__":
    main()
