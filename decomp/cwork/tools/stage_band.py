#!/usr/bin/env python3
"""stage_band — Task AR landing step.

Reads the merged probe results (results-band2.json), the
verify_band adjudications (adjudication-band2.json) and any
special dispositions (dispositions-band2.json), then:

  * stages every confirmed conversion into
    src/<module-dir>/<symbol>__<addr>.c with an AR proof header
    (AE2 staging conventions);
  * writes a c_conversion record into ledger.json for every one
    of the 162 tranche targets — C-byte / C-semantic with proof
    and coverage, or asm with the recorded reason;
  * writes cwork/staged-band2.json (addr -> staged path).

Usage: stage_band.py [--dry-run]
Run with the decomp-tools venv python (or system python3).
"""
import json
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"
DATE = "2026-12-13"
RESULTS = "decomp/cwork/results-band2.json"

DRY = "--dry-run" in sys.argv


def main():
    merged = json.loads((CW / "results-band2.json").read_text())
    funcs = merged["functions"]
    adj = {}
    adjp = CW / "adjudication-band2.json"
    if adjp.exists():
        adj = json.loads(adjp.read_text())["adjudications"]
    disp = {}
    dispp = CW / "dispositions-band2.json"
    if dispp.exists():
        disp = json.loads(dispp.read_text())
    skipped = json.loads((CW / "band-skipped.json").read_text())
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
            # ledger keys are hex strings in this tree; find by addr
            for k, row in led.items():
                if row.get("address") == int(addr_s, 16):
                    key = k
                    break
        if key is None:
            raise KeyError(f"ledger row not found for {addr_s}")
        led[key]["c_conversion"] = rec

    for addr_s, rec in sorted(funcs.items()):
        addr = int(addr_s, 16)
        tier = rec["tier"]
        d = disp.get(addr_s, {})
        form = d.get("form", tier)
        if addr_s in adj:
            a = adj[addr_s]
            if a["adjudication"].startswith("confirmed"):
                if "form" not in d:
                    form = "C-semantic"
            elif tier == "C-semantic" and "form" not in d:
                form = "asm"
        if form in ("C-byte", "C-semantic"):
            # stage the file
            sym = symbol_for(addr_s)
            ment = modfns.get(addr_s, {})
            moddir = str(Path(ment.get("file", "unassigned/x.S"))
                         .parent)
            out_rel = f"src/{moddir}/{sym}__{addr_s[2:]}.c"
            out_path = DECOMP / out_rel
            src_path = Path(rec["source"])
            if not src_path.is_absolute():
                src_path = DECOMP / src_path
            text = src_path.read_text()
            head_end = text.index("*/") + 2
            header, body = text[:head_end], text[head_end:]
            listing = [l for l in header.splitlines()
                       if re.match(r"\s\*\s+0x[0-9a-f]{8}\s", l)]
            if d.get("proof"):
                proof = d["proof"]
            elif form == "C-byte":
                proof = "byte-identical: " + ", ".join(
                    rec["byte_passes"])
            else:
                proof = (f"semantic PASS ({rec['semantic_build']}): "
                         + (adj.get(addr_s, {}).get(
                             "extended_detail")
                            or rec.get("semantic_detail") or ""))
            cov = d.get("coverage")
            if addr_s in adj:
                a = adj[addr_s]
                cov = (f"basic-block coverage "
                       f"{a['blocks_covered']}/{a['blocks_total']} "
                       f"blocks over the verify_band coverage case "
                       f"set ({a['coverage_cases_completed']} "
                       f"completed runs); extended differential: "
                       f"{a['extended_detail']}")
            hdr = ["/*",
                   f" * Conversion proof (Task AR, {DATE}): {form} — "
                   f"{proof}"]
            if d.get("proof_extra"):
                hdr.append(f" * {d['proof_extra']}")
            hdr.append(" * Proof tools: decomp/cwork/tools/"
                       "ae2_probe.py" +
                       (" + verify_band.py" if addr_s in adj else "")
                       + f"; record: {RESULTS}" +
                       (", decomp/cwork/adjudication-band2.json."
                        if addr_s in adj else "."))
            hdr.append(f" * {sym} — S865 CM4 image, flash "
                       f"{addr_s.upper().replace('X', 'x')}, "
                       f"{rec['size']} bytes.")
            hdr.append(f" * Module: {ment.get('module', 'unassigned')}"
                       f" [{ment.get('attribution', 'unassigned')}]."
                       " Names registry: names.json.")
            hdr.append(f" * Generated by decomp/cwork/tools/"
                       f"gen_band.py ({rec['backend']} backend) from "
                       "the byte-identical original.")
            if listing:
                hdr.append(" *")
                hdr.append(" * Original disassembly:")
                hdr.extend(listing)
            hdr.append(" */")
            # rename the definition if a registry name exists
            body = body.replace(f"func_{addr_s[2:]}(", f"{sym}(", 1)
            new_text = "\n".join(hdr) + body
            if not DRY:
                out_path.parent.mkdir(parents=True, exist_ok=True)
                out_path.write_text(new_text)
            staged[addr_s] = out_rel
            crec = {"form": form, "source": out_rel, "proof": proof,
                    "by": "Task AR", "date": DATE, "results": RESULTS}
            if cov:
                crec["coverage"] = cov
            if d.get("proof_extra"):
                crec["note"] = d["proof_extra"]
            record(addr_s, crec)
            counts[form] += 1
        else:
            reason = d.get("reason")
            if addr_s in adj:
                a = adj[addr_s]
                ar = a["adjudication"]
                if a.get("blocks_uncovered"):
                    ar += ("; uncovered blocks: " +
                           ", ".join(a["blocks_uncovered"]))
                reason = (ar + ". " + reason) if reason else ar
                if d.get("proof_extra"):
                    reason += " " + d["proof_extra"]
            if not reason:
                reason = rec.get("semantic_detail") or \
                    "ladder produced no passing candidate"
            record(addr_s, {"form": "asm", "reason": reason,
                            "by": "Task AR", "date": DATE,
                            "results": RESULTS})
            counts["asm"] += 1

    for s in skipped["skipped"]:
        addr_s = s["address"]
        if addr_s in funcs:
            continue
        record(addr_s, {
            "form": "asm",
            "reason": ("gen_band produced no candidate: " +
                       s["reason"] +
                       ". Stays asm until the generator grows "
                       "support for this shape."),
            "by": "Task AR", "date": DATE, "results": RESULTS})
        counts["asm"] += 1

    if not DRY:
        (CW / "staged-band2.json").write_text(
            json.dumps(staged, indent=1))
        (DECOMP / "ledger.json").write_text(
            json.dumps(ledger, indent=1))
    print(counts, "staged:", len(staged), "dry" if DRY else "written")


if __name__ == "__main__":
    main()
