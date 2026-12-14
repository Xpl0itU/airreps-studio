#!/usr/bin/env python3
"""stage_cx_rerun — Task CX landing step for the 0x0825c4bc re-run.

Task CV left 0x0825c4bc asm on coverage alone (1/5 blocks
unexercised: 0x0825c4d0, the return-3 block for a0 == a1 == 0).
Task CX re-ran it with directed cases (tools/verify_cx_directed.py;
record cwork/adjudication-cx-0825c4bc.json): 128-case VMA
differential PASS, 16 directed a0 == a1 == 0 cases PASS, block
coverage 5/5. This script stages the batch-1 candidate into
src/unassigned/ with a Task CX proof header and replaces the
ledger's Task CV asm record with the C-semantic record.
Run with system python3 from decomp/.
"""
import json
import re
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"
DATE = "2026-12-14"
ADDR_S = "0x0825c4bc"
RESULTS = "decomp/cwork/adjudication-cx-0825c4bc.json"


def main():
    adj = json.loads((CW / "adjudication-cx-0825c4bc.json")
                     .read_text())["adjudications"][ADDR_S]
    assert adj["adjudication"] == "confirmed C-semantic", adj
    names = json.loads((DECOMP / "names.json").read_text())
    mods = json.loads((DECOMP / "src/modules.json").read_text())
    ledger = json.loads((DECOMP / "ledger.json").read_text())
    led = ledger["functions"]

    ent = names[ADDR_S]
    sym = ent["name"][: -len("__0825c4bc")]
    ment = mods["functions"].get(ADDR_S, {})
    out_rel = f"src/unassigned/{sym}__0825c4bc.c"
    src_path = CW / "residue/fn_0825c4bc__0825c4bc.c"
    text = src_path.read_text()
    head_end = text.index("*/") + 2
    header, body = text[:head_end], text[head_end:]
    listing = []
    in_list = False
    for ln in header.splitlines():
        if "Original disassembly:" in ln:
            in_list = True
            continue
        if in_list:
            m = re.match(r"\s\*\s+(.*\S)\s*$", ln)
            if m:
                listing.append(" *   " + m.group(1))
    proof = (f"semantic PASS (gcc13@-Os): {adj['extended_detail']}; "
             f"directed re-run: {adj['directed_detail']}")
    cov = (f"basic-block coverage {adj['blocks_covered']}/"
           f"{adj['blocks_total']} blocks over the verify_band "
           f"coverage case set plus directed a0==a1==0 cases "
           f"({adj['coverage_cases_completed']} completed runs); "
           f"the previously uncovered return-3 block 0x0825c4d0 is "
           f"exercised by the directed cases")
    hdr = ["/*",
           f" * Conversion proof (Task CX, {DATE}): C-semantic — "
           f"{proof}",
           " * Proof tools: decomp/cwork/tools/verify_cx_directed.py"
           f" (+ ae2_probe.py/verify_band.py machinery); record: "
           f"{RESULTS}.",
           f" * {sym} — S865 CM4 image, flash 0x0825C4BC, 24 bytes.",
           f" * Module: {ment.get('module', 'unassigned')} "
           f"[{ment.get('attribution', 'unassigned')}]."
           " Names registry: names.json.",
           " * Candidate generated externally (Freebuff batch 1),"
           " held by Task CV on coverage alone (return-3 block"
           " 0x0825c4d0 unexercised), and proof-gated by the Task CX"
           " directed re-run; candidate source:"
           " decomp/cwork/residue/fn_0825c4bc__0825c4bc.c."]
    if listing:
        hdr.append(" *")
        hdr.append(" * Original disassembly:")
        hdr.extend(listing)
    hdr.append(" */")
    body = re.sub(r"\bfn_0825c4bc\s*\(", f"{sym}(", body)
    out_path = DECOMP / out_rel
    out_path.write_text("\n".join(hdr) + body)

    crec = {"form": "C-semantic", "source": out_rel, "proof": proof,
            "by": "Task CX", "date": DATE, "results": RESULTS,
            "coverage": cov,
            "note": "Supersedes the Task CV asm record: the hold was "
                    "coverage-only (uncovered return-3 block "
                    "0x0825c4d0); the CX directed a0==a1==0 cases "
                    "exercise it and the differential passes there."}
    key = None
    for k in (ADDR_S, str(int(ADDR_S, 16))):
        if k in led:
            key = k
            break
    if key is None:
        for k, row in led.items():
            if row.get("address") == int(ADDR_S, 16):
                key = k
                break
    assert key is not None
    led[key]["c_conversion"] = crec
    (CW / "staged-cx-rerun.json").write_text(
        json.dumps({ADDR_S: out_rel}, indent=1))
    (DECOMP / "ledger.json").write_text(json.dumps(ledger, indent=1))
    print("staged", out_rel)


if __name__ == "__main__":
    main()
