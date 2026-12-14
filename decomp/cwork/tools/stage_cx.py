#!/usr/bin/env python3
"""stage_cx — Task CX landing step for the Freebuff residue batch 2.

Reads the ae2_probe results (results-residue2-full.json), the
verify_band adjudications (adjudication-residue2.json) and the CV
dispositions (dispositions-residue2.json), then:

  * stages every proven conversion into src/unassigned/
    <symbol>__<addr>.c with a Task CX proof header (stage_band
    conventions; the candidate bodies come from the externally
    generated candidates in cwork/residue/, gated by the ladder);
  * writes a c_conversion record into ledger.json for every one of
    the 40 adjudicated functions — C-byte / C-semantic with proof
    and coverage, or asm with the recorded reason;
  * writes cwork/staged-cx.json (addr -> staged path).

A disposition "form" wins over the adjudication (used for the
0x08303ab0 VFP override). Run with system python3 from decomp/.
"""
import json
import re
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"
DATE = "2026-12-14"
TASK = "Task CX"
RESULTS = "decomp/cwork/results-residue2-full.json"
ADJ = "decomp/cwork/adjudication-residue2.json"


def main():
    funcs = json.loads((CW / "results-residue2-full.json").read_text())["functions"]
    adj = json.loads((CW / "adjudication-residue2.json").read_text())["adjudications"]
    disp = json.loads((CW / "dispositions-residue2.json").read_text())
    names = json.loads((DECOMP / "names.json").read_text())
    mods = json.loads((DECOMP / "src/modules.json").read_text())
    modfns = mods["functions"]
    ledger = json.loads((DECOMP / "ledger.json").read_text())
    led = ledger["functions"]

    staged = {}
    counts = {"C-byte": 0, "C-semantic": 0, "asm": 0}

    def symbol_for(addr_s):
        ent = names.get(addr_s)
        if ent and ent.get("name"):
            nm = ent["name"]
            suffix = "__" + addr_s[2:]
            if nm.endswith(suffix):
                return nm[: -len(suffix)]
            return nm
        return f"func_{addr_s[2:]}"

    def record(addr_s, rec):
        key = None
        for k in (addr_s, str(int(addr_s, 16))):
            if k in led:
                key = k
                break
        if key is None:
            for k, row in led.items():
                if row.get("address") == int(addr_s, 16):
                    key = k
                    break
        if key is None:
            raise KeyError(f"ledger row not found for {addr_s}")
        led[key]["c_conversion"] = rec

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
            ment = modfns.get(addr_s, {})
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
                         + (a.get("extended_detail")
                            or rec.get("semantic_detail") or ""))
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
                       "ae2_probe.py"
                       + (" + verify_band.py" if a else "")
                       + f"; record: {RESULTS}"
                       + (f", {ADJ}." if a else "."))
            hdr.append(f" * {sym} — S865 CM4 image, flash "
                       f"{addr_s.upper().replace('X', 'x')}, "
                       f"{rec['size']} bytes.")
            hdr.append(f" * Module: {ment.get('module', 'unassigned')}"
                       f" [{ment.get('attribution', 'unassigned')}]."
                       " Names registry: names.json.")
            hdr.append(" * Candidate generated externally (Freebuff "
                       "batch 2) from the original disassembly and "
                       "proof-gated by Task CX; candidate source: "
                       f"decomp/{rec['source']}.")
            if listing:
                hdr.append(" *")
                hdr.append(" * Original disassembly:")
                hdr.extend(listing)
            hdr.append(" */")
            if rec["symbol"] != sym:
                body = re.sub(rf"\b{re.escape(rec['symbol'])}\s*\(",
                              f"{sym}(", body)
            out_path.parent.mkdir(parents=True, exist_ok=True)
            out_path.write_text("\n".join(hdr) + body)
            staged[addr_s] = out_rel
            crec = {"form": form, "source": out_rel, "proof": proof,
                    "by": TASK, "date": DATE, "results": RESULTS}
            if cov:
                crec["coverage"] = cov
            if d.get("proof_extra"):
                crec["note"] = d["proof_extra"]
            record(addr_s, crec)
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
            record(addr_s, {"form": "asm", "reason": reason,
                            "by": TASK, "date": DATE,
                            "results": RESULTS})
            counts["asm"] += 1

    (CW / "staged-cx.json").write_text(json.dumps(staged, indent=1))
    (DECOMP / "ledger.json").write_text(json.dumps(ledger, indent=1))
    print(counts, "staged:", len(staged))


if __name__ == "__main__":
    main()
