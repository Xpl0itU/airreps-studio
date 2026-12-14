#!/usr/bin/env python3
"""stage_band — band landing step (Task AR; generalised Task CO).

Reads the merged probe results, the verify_band adjudications,
any steer-recovery adjudications and any special dispositions,
then:

  * stages every confirmed conversion into
    src/<module-dir>/<symbol>__<addr>.c with a proof header
    (AE2 staging conventions);
  * writes a c_conversion record into ledger.json for every
    tranche target — C-byte / C-semantic with proof and
    coverage, or asm with the recorded reason;
  * writes the staged list (addr -> staged path).

Defaults reproduce the Task AR tranche-2 landing; tranche 3
(Task CO) passes its own file set. A steer-recovery verdict of
"recovered C-semantic" promotes a verify_band coverage
downgrade; a "stays asm" steer verdict is appended to the asm
reason with its uncovered blocks and gating.

Usage: stage_band.py [--dry-run] [--results F] [--adjudication F]
       [--steer F] [--skipped F] [--staged F] [--dispositions F]
       [--date D] [--task "Task CO"]
Run with the decomp-tools venv python (or system python3).
"""
import argparse
import json
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"
DATE = "2026-12-13"
RESULTS = "decomp/cwork/results-band2.json"
TASK = "Task AR"
DRY = False


def main():
    global DATE, RESULTS, TASK, DRY
    ap = argparse.ArgumentParser()
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--results", default="cwork/results-band4.json")
    ap.add_argument("--adjudication",
                    default="cwork/adjudication-band4.json")
    ap.add_argument("--steer", default=None,
                    help="steer-recovery adjudication JSON")
    ap.add_argument("--skipped", default="cwork/band4/band-skipped.json")
    ap.add_argument("--staged", default="cwork/staged-cq.json")
    ap.add_argument("--dispositions",
                    default="cwork/dispositions-band4.json")
    ap.add_argument("--addrs", default=None,
                    help="comma-separated address subset")
    ap.add_argument("--date", default=DATE)
    ap.add_argument("--task", default=TASK)
    args = ap.parse_args()
    DRY, DATE, TASK = args.dry_run, args.date, args.task
    RESULTS = "decomp/" + args.results
    merged = json.loads((DECOMP / args.results).read_text())
    funcs = merged["functions"]
    adj = {}
    adjp = DECOMP / args.adjudication
    if adjp.exists():
        adj = json.loads(adjp.read_text())["adjudications"]
    steer = {}
    if args.steer and (DECOMP / args.steer).exists():
        steer = json.loads((DECOMP / args.steer).read_text())
        if "adjudications" in steer:
            steer = steer["adjudications"]
    disp = {}
    dispp = DECOMP / args.dispositions
    if dispp.exists():
        disp = json.loads(dispp.read_text())
    skipped = json.loads((DECOMP / args.skipped).read_text())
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

    only = set(args.addrs.split(",")) if args.addrs else None
    for addr_s, rec in sorted(funcs.items()):
        if only is not None and addr_s not in only:
            continue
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
        st = steer.get(addr_s, {})
        if st.get("verdict") == "recovered C-semantic" \
                and "form" not in d:
            form = "C-semantic"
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
            if st.get("verdict") == "recovered C-semantic" \
                    and not d.get("proof"):
                proof = (
                    f"semantic PASS under the Task CQ coverage "
                    f"machinery ({TASK}, {DATE}): full basic-block "
                    f"coverage ({st['blocks_total']}/"
                    f"{st['blocks_total']} blocks: the verify_band "
                    f"coverage set plus {st['coverage_runs']} "
                    f"machinery runs) and steered differential "
                    f"agreement \u2014 {st['diff_compared']} compared "
                    f"cases, original vs candidate identical on "
                    f"AAPCS-observable state under identical "
                    f"steering. Machinery: valid-object seeds "
                    f"(argument/global/callee-returned objects and, "
                    f"new in Task CQ, the stk family \u2014 the "
                    f"function's own stack frame materialised at "
                    f"the entry stack pointer) plus combination-"
                    f"aware directed search with channel-sharing "
                    f"constraint propagation and conflict-directed "
                    f"backjumping; on top of the ladder + unsteered "
                    f"differential record in "
                    f"decomp/{args.results}.")
                if st.get("frame_delta") is not None:
                    proof += (
                        f" Frame-address caveat: in "
                        f"{st['diff_caveat_cases']} compared cases "
                        f"the only divergence is r0 holding the "
                        f"function's own frame address echoed "
                        f"through the callee abstraction, constant "
                        f"delta {st['frame_delta']:#x}.")
            cov = d.get("coverage")
            if st.get("verdict") == "recovered C-semantic":
                cov = (f"basic-block coverage "
                       f"{st['blocks_total']}/{st['blocks_total']} "
                       f"blocks (verify_band set + CQ machinery, "
                       f"{st['coverage_runs']} coverage runs); "
                       f"steered differential: "
                       f"{st['diff_compared']} compared cases")
            elif addr_s in adj:
                a = adj[addr_s]
                cov = (f"basic-block coverage "
                       f"{a['blocks_covered']}/{a['blocks_total']} "
                       f"blocks over the verify_band coverage case "
                       f"set ({a['coverage_cases_completed']} "
                       f"completed runs); extended differential: "
                       f"{a['extended_detail']}")
            hdr = ["/*",
                   f" * Conversion proof ({TASK}, {DATE}): {form} — "
                   f"{proof}"]
            if d.get("proof_extra"):
                hdr.append(f" * {d['proof_extra']}")
            hdr.append(" * Proof tools: decomp/cwork/tools/"
                       "ae2_probe.py" +
                       (" + verify_band.py" if addr_s in adj else "") +
                       (" + cp_recovery.py"
                        if st.get("verdict") else "")
                       + f"; record: {RESULTS}" +
                       (f", decomp/{args.adjudication}."
                        if addr_s in adj else ".") +
                       (f" CQ record: decomp/{args.steer}."
                        if st.get("verdict") else ""))
            if rec.get("extent_extended"):
                hdr.append(
                    f" * Extent: ledger span {rec['ledger_size']} B "
                    f"ends at the main body; cold blocks past it "
                    f"are part of the function, so the proof span "
                    f"is the CFG closure, {rec['size']} B.")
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
            # rename the definition (and any self-call) to the
            # registry symbol
            if rec["symbol"] != sym:
                body = re.sub(rf"\b{re.escape(rec['symbol'])}\s*\(",
                              f"{sym}(", body)
            new_text = "\n".join(hdr) + body
            if not DRY:
                out_path.parent.mkdir(parents=True, exist_ok=True)
                out_path.write_text(new_text)
            staged[addr_s] = out_rel
            crec = {"form": form, "source": out_rel, "proof": proof,
                    "by": TASK, "date": DATE, "results": RESULTS}
            if rec.get("extent_extended"):
                crec["note"] = (
                    f"ledger extent {rec['ledger_size']} B excludes "
                    f"cold blocks past the main body; proof span "
                    f"is the CFG closure ({rec['size']} B)")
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
            if st.get("verdict"):
                sr = st["verdict"]
                if st.get("uncovered_after"):
                    sr += ("; still uncovered: " +
                           ", ".join(st["uncovered_after"]))
                gating = st.get("gating") or {}
                gs = "; ".join(f"{b}: {g}" for b, g in
                               sorted(gating.items()) if g)
                if gs:
                    sr += f"; gating: {gs}"
                if st.get("diff_fail"):
                    sr += f"; steered differential: {st['diff_fail']}"
                reason = (reason + ". Steer recovery: " + sr) \
                    if reason else sr
            if not reason:
                reason = rec.get("semantic_detail") or \
                    "ladder produced no passing candidate"
            crec = {"form": "asm", "reason": reason,
                    "by": TASK, "date": DATE,
                    "results": RESULTS}
            if st:
                crec["cq_recovery"] = {
                    "verdict": st.get("verdict"),
                    "blocks_total": st.get("blocks_total"),
                    "uncovered_after": st.get("uncovered_after"),
                    "coverage_runs": st.get("coverage_runs"),
                    "diff_compared": st.get("diff_compared"),
                    "diff_fail": st.get("diff_fail"),
                    "cq_stats": st.get("cq_stats"),
                    "record": args.steer}
            record(addr_s, crec)
            counts["asm"] += 1

    for s in skipped["skipped"]:
        addr_s = s["address"]
        if addr_s in funcs:
            continue
        if only is not None and addr_s not in only:
            continue
        record(addr_s, {
            "form": "asm",
            "reason": ("gen_band produced no candidate: " +
                       s["reason"] +
                       ". Stays asm until the generator grows "
                       "support for this shape."),
            "by": TASK, "date": DATE, "results": RESULTS})
        counts["asm"] += 1

    if not DRY:
        (DECOMP / args.staged).write_text(
            json.dumps(staged, indent=1))
        (DECOMP / "ledger.json").write_text(
            json.dumps(ledger, indent=1))
    print(counts, "staged:", len(staged), "dry" if DRY else "written")


if __name__ == "__main__":
    main()
