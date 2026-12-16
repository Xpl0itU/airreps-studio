#!/usr/bin/env python3
"""stage_ek — Task EK landing step for the S705 Freebuff batch.

Reads results-s705-full.json (probe), adjudication-s705.json
(verify_band via verify_ek) and dispositions-ek-final.json
(EK overrides: VFP-artefact refusals + any per-record form/reason
that must win over the ladder), then:

  * stages every proven conversion into src/unassigned/
    <symbol>__<addr>.c with a Task EK proof header (stage_cv
    conventions). If that filename already exists with different
    content (an S865 staging of a same-address function), the S705
    file is staged as <symbol>__<addr>_s705.c instead;
  * writes a c_conversion record into ledger-s705.json for every
    adjudicated function — C-byte / C-semantic with proof and
    coverage, or asm with the recorded reason;
  * writes cwork/staged-ek.json (addr -> staged path).

A disposition "form" wins over the adjudication (stage_cv rule).
Run with system python3 from decomp/.
"""
import json
import re
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"
DATE = "2026-12-16"
TASK = "Task EK"
RESULTS = "decomp/cwork/results-s705-full.json"
ADJ = "decomp/cwork/adjudication-s705.json"


def main():
    funcs = json.loads((CW / "results-s705-full.json").read_text())["functions"]
    adj = {}
    adjp = CW / "adjudication-s705.json"
    if adjp.exists():
        adj = json.loads(adjp.read_text())["adjudications"]
    disp = {}
    dispp = CW / "dispositions-ek-final.json"
    if dispp.exists():
        disp = json.loads(dispp.read_text())
    ledger = json.loads((DECOMP / "ledger-s705.json").read_text())
    led = ledger["functions"]

    staged = {}
    counts = {"C-byte": 0, "C-semantic": 0, "asm": 0}

    def symbol_for(addr_s):
        row = led.get(addr_s, {})
        nm = row.get("name")
        if nm and not nm.startswith("fn_") and nm != "unknown":
            return nm
        return f"fn_{addr_s[2:]}"

    for addr_s, rec in sorted(funcs.items()):
        tier = rec["tier"]
        d = disp.get(addr_s, {})
        form = d.get("form", tier)
        a = adj.get(addr_s)
        if a and "form" not in d:
            if a["adjudication"].startswith("confirmed"):
                form = "C-semantic"
            elif tier == "C-semantic":
                form = "asm"
        if form in ("C-byte", "C-semantic"):
            sym = symbol_for(addr_s)
            out_rel = f"src/unassigned/{sym}__{addr_s[2:]}.c"
            out_path = DECOMP / out_rel
            src_path = DECOMP / rec["source"]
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
            if d.get("proof"):
                proof = d["proof"]
            elif form == "C-byte":
                proof = "byte-identical: " + ", ".join(rec["byte_passes"])
            else:
                proof = (f"semantic PASS ({rec['semantic_build']}): "
                         + (a.get("extended_detail") if a
                            else rec.get("semantic_detail") or ""))
            cov = None
            if a:
                cov = (f"basic-block coverage {a['blocks_covered']}/"
                       f"{a['blocks_total']} blocks over the "
                       f"verify_band coverage case set "
                       f"({a['coverage_cases_completed']} completed "
                       f"runs); extended differential: "
                       f"{a['extended_detail']}")
            hdr = ["/*",
                   f" * Conversion proof ({TASK}, {DATE}): {form} — "
                   f"{proof}"]
            if d.get("proof_extra"):
                hdr.append(f" * {d['proof_extra']}")
            hdr.append(" * Proof tools: decomp/cwork/tools/"
                       "probe_ek.py (ae2_probe ladder, S705 image)"
                       + (" + verify_ek.py (verify_band)" if a else "")
                       + f"; record: {RESULTS}"
                       + (f", {ADJ}." if a else "."))
            hdr.append(f" * {sym} — S705 CM4 image, flash "
                       f"{addr_s.upper().replace('X', 'x')}, "
                       f"{rec['size']} bytes.")
            hdr.append(" * Module: unassigned [unassigned]."
                       " Names registry: census-s705.json.")
            hdr.append(" * Candidate generated externally (Freebuff "
                       "S705 batch) from the original disassembly "
                       "and proof-gated by Task EK; candidate source: "
                       f"decomp/{rec['source']}.")
            if listing:
                hdr.append(" *")
                hdr.append(" * Original disassembly:")
                hdr.extend(listing)
            hdr.append(" */")
            if rec["symbol"] != sym:
                body = re.sub(rf"\b{re.escape(rec['symbol'])}\s*\(",
                              f"{sym}(", body)
            new_text = "\n".join(hdr) + body
            if out_path.exists() and out_path.read_text() != new_text:
                out_rel = f"src/unassigned/{sym}__{addr_s[2:]}_s705.c"
                out_path = DECOMP / out_rel
            out_path.parent.mkdir(parents=True, exist_ok=True)
            out_path.write_text(new_text)
            staged[addr_s] = out_rel
            crec = {"form": form, "source": out_rel, "proof": proof,
                    "by": TASK, "date": DATE, "results": RESULTS}
            if cov:
                crec["coverage"] = cov
            if d.get("proof_extra"):
                crec["note"] = d["proof_extra"]
            led[addr_s]["c_conversion"] = crec
            counts[form] += 1
        else:
            reason = d.get("reason")
            if a:
                ar = a["adjudication"]
                if a.get("blocks_uncovered"):
                    ar += ("; uncovered blocks: "
                           + ", ".join(a["blocks_uncovered"]))
                reason = (ar + ". " + reason) if reason else ar
                if d.get("proof_extra") and not d.get("reason"):
                    reason += " " + d["proof_extra"]
            if not reason:
                reason = rec.get("semantic_detail") or \
                    "ladder produced no passing candidate"
            led[addr_s]["c_conversion"] = {
                "form": "asm", "reason": reason,
                "by": TASK, "date": DATE, "results": RESULTS}
            counts["asm"] += 1

    (CW / "staged-ek.json").write_text(json.dumps(staged, indent=1))
    (DECOMP / "ledger-s705.json").write_text(json.dumps(ledger, indent=1))
    print(counts, "staged:", len(staged))


if __name__ == "__main__":
    main()
