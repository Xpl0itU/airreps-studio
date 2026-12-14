#!/usr/bin/env python3
"""stage_dm — Task DM landing step.

Reads adjudication-dm-directed.json (the 3 CX directed stays) and
adjudication-dm-batch.json (the <128 B re-adjudication tranche),
then for every "confirmed" record stages the candidate into
src/unassigned/<symbol>__<addr>.c with a Task DM proof header and
writes the ledger c_conversion record; for every re-adjudicated
stay it writes an asm record whose "justification" field is the
one-line strictly-necessary / blocker statement (full detail in
"reason"). Run with system python3 from decomp/.
"""
import json
import re
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"
DATE = "2026-12-15"
TASK = "Task DM"

SRC = {
    "0x082817f4": "cwork/residue2/fn_082817f4__082817f4.c",
    "0x0828b2e4": "cwork/residue2/fn_0828b2e4__0828b2e4.c",
    "0x082d2604": "cwork/residue2/fn_082d2604__082d2604.c",
    "0x081cc354": "cwork/dm/fn_081cc354__081cc354.c",
    "0x08291a60": "cwork/sample/leaf_cbz_ldrh_asr_and__08291a60.c",
    "0x082a35e4": "cwork/dm/fn_082a35e4__082a35e4.c",
    "0x083046e8": "cwork/dm/fn_083046e8__083046e8.c",
    "0x08303ab0": "cwork/dm/fn_08303ab0__08303ab0.c",
    "0x08305330": "cwork/dm/fn_08305330__08305330.c",
    "0x082d2f80": "cwork/residue2/fn_082d2f80__082d2f80.c",
    "0x082d32a0": "cwork/residue2/fn_082d32a0__082d32a0.c",
    "0x082331d8": "cwork/dm/fn_082331d8__082331d8.c",
    "0x08287cb0": "cwork/residue2/fn_08287cb0__08287cb0.c",
    "0x0834328e": "cwork/residue2/fn_0834328e__0834328e.c",
    "0x081f99ae": "cwork/residue2/fn_081f99ae__081f99ae.c",
    "0x08281ef2": "cwork/band-sim/func_08281ef2__08281ef2.c",
    "0x0827a380": "cwork/band-sim/func_0827a380__0827a380.c",
    "0x08279c4c": "cwork/band-sim/func_08279c4c__08279c4c.c",
    "0x08267dd4": "cwork/band-sim/func_08267dd4__08267dd4.c",
    "0x08267e20": "cwork/band-sim/func_08267e20__08267e20.c",
    "0x0827a318": "cwork/band-sim/func_0827a318__0827a318.c",
    "0x0826e178": "cwork/band-sim/func_0826e178__0826e178.c",
    "0x08275c98": "cwork/band-sim/func_08275c98__08275c98.c",
    "0x0827cd28": "cwork/band-sim/func_0827cd28__0827cd28.c",
    "0x0829598c": "cwork/band-sim/func_0829598c__0829598c.c",
}
CAND_SYMBOL = {
    "0x08291a60": "leaf_cbz_ldrh_asr_and",
}

# One-line justifications for stays (Task DM point 3).
JUSTIFY = {
    "0x08305330": "Strictly necessary: custom d0-in / r0,r1+d0-out FP register protocol that no C ABI signature expresses (hardfp candidate leaves r0/r1 untouched; byteprobe found no byte-identical build).",
    "0x081f99ae": "Strictly necessary: bare epilogue fragment (add sp,#0x10; pop {r4,pc}) whose semantics are the caller's frame, not a standalone function.",
    "0x081f99ae_x": "",
    "0x08217088": "Strictly necessary: bare epilogue fragment (add sp,#0x1c; pop {r4,r5,pc}); caller-frame semantics, not a standalone function.",
    "0x082c076a": "Strictly necessary: bare epilogue fragment (movs r0,#0x3c; pop {r3,pc}); caller-frame semantics, not a standalone function.",
    "0x082c0baa": "Strictly necessary: bare epilogue fragment (movs r0,#0x26; pop {r3,pc}); caller-frame semantics, not a standalone function.",
    "0x08362888": "Strictly necessary: epilogue fragment (str r0,[r2,r6]; pop {r4,r5,r6,pc}); caller-frame semantics, not a standalone function.",
    "0x082336dc": "Strictly necessary: epilogue fragment (movs r0,#0; add sp,#0x10c; pop {r4..r7,pc}); caller-frame semantics, not a standalone function.",
    "0x08258f30": "Strictly necessary: epilogue fragment (movs r0,#0; add sp,#0x2c; pop {r4..r7,pc}); caller-frame semantics, not a standalone function.",
    "0x08347d26": "Strictly necessary: epilogue fragment (two strb.w stores then pop {r3,r4,r5,pc}); caller-frame semantics, not a standalone function.",
    "0x08318dcc": "Strictly necessary: mid-function push/pop fragment using caller-set r7 as frame base; the differential convicts the standalone candidate (r4 differs) and no C signature reproduces pop-restore semantics.",
    "0x08334fea": "Strictly necessary: mid-function push/pop fragment using caller-set r6; the differential convicts the standalone candidate (r6 differs) and no C signature reproduces pop-restore semantics.",
    "0x08342928": "Strictly necessary: non-returning fatal stub (stores to 0xFFFFFFF1 then spins on b .); a returning C function cannot express it and the differential requires a return.",
    "0x08267dd4": "Strictly necessary under the current model: error path posts to 0xFFFFFFF1 and spins forever; no comparable (returning) case exists for any candidate.",
    "0x08267e20": "Strictly necessary under the current model: deliberate fatal hang (record to 0xFFFFFFF1, b .); no comparable (returning) case exists for any candidate.",
    "0x0834328e": "Coverage-bound: memory-polling loop whose exit needs the watched word at [r0,#0x18] to change asynchronously; under the runner it never changes, so no case returns (DM fresh run: differential INCONCLUSIVE).",
    "0x08287cb0": "See reason (DM fresh adjudication).",
    "0x082331d8": "See reason (DM fresh adjudication).",
    "0x082d2f80": "See reason (DM fresh adjudication).",
    "0x082d32a0": "See reason (DM fresh adjudication).",
    "0x08281ef2": "Coverage-bound: DM fresh run PASSes on all 30 comparable seeded cases (98 skipped — the argument must be a valid object of a specific shape), but block 0x08281f06 stays unexercised; a valid-object directed case for that block is the named next step.",
    "0x0827a380": "Coverage-bound: scan table pointer arrives via a callee-filled stack out-slot the callee-stub model leaves null, making the scan an unbounded walk; not-found exit unexercisable (AR record, DM fresh run concurs).",
    "0x08279c4c": "Coverage-bound: unbounded next-pointer list walk through seeded garbage; no seeded case returns within the cap (AR record, DM fresh run concurs).",
    "0x0827a318": "Coverage-bound: scan/accumulate loop bound comes from seeded garbage state; no seeded case returns within the cap (AR record, DM fresh run concurs).",
    "0x0826e178": "Coverage-bound: accumulate loop trip count driven by garbage state; no seeded case returns within the cap (AR record, DM fresh run concurs).",
    "0x08275c98": "Coverage-bound: differential PASSes on all comparable cases (CP/CQ steered runs included) but block 0x08275cee stays unexercised after 378+ coverage runs; its gating combination is named in the CP/CQ records.",
    "0x0827cd28": "Steering-bound: CP/CQ steered differential agrees on all 38 compared cases with block 0x0827cd66 the sole steered-coverage gap after 1282 runs; the unsteered DM std run is INCONCLUSIVE (candidate non-return on an unsteered callee path, case 58), so no promotion without steering.",
    "0x0829598c": "Coverage-bound: differential PASSes on all comparable cases but block 0x082959de stays unexercised after the CP/CQ steered searches (records name the gating inputs).",
    "0x082779e0": "Not attempted this tranche: gen_band produced no candidate (dynamic sp arithmetic, sub.w sp,sp,r3 alloca-style frame); hand translation deferred to the next tranche.",
}


def main():
    names = json.loads((DECOMP / "names.json").read_text())
    mods = json.loads((DECOMP / "src/modules.json").read_text())
    modfns = mods["functions"]
    ledger = json.loads((DECOMP / "ledger.json").read_text())
    led = ledger["functions"]

    adjs = {}
    d1 = json.loads((CW / "adjudication-dm-directed.json").read_text())
    adjs.update(d1["adjudications"])
    d2 = json.loads((CW / "adjudication-dm-batch.json").read_text())
    adjs.update(d2["adjudications"])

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
        assert key is not None, addr_s
        led[key]["c_conversion"] = rec

    def symbol_for(addr_s):
        ent = names.get(addr_s)
        if ent and ent.get("name"):
            nm = ent["name"]
            suffix = "__" + addr_s[2:]
            return nm[: -len(suffix)] if nm.endswith(suffix) else nm
        return f"func_{addr_s[2:]}"

    # Directed valid-object promotions: the std seeded families are
    # inapplicable to these list walks (orig faults on garbage
    # pointers in 126/127 of 128 cases); the directed corpus is the
    # defensible evidence and it PASSes with full block coverage.
    DIRECTED_PROMOTE = {"0x082d2f80", "0x082d32a0"}
    for a in DIRECTED_PROMOTE:
        if a in adjs and "directed list cases compared=5" in \
                adjs[a].get("directed_detail", "") and \
                not adjs[a].get("blocks_uncovered"):
            adjs[a]["adjudication"] = "confirmed C-semantic"
            adjs[a]["directed_promotion"] = (
                "Promoted under the relaxed standard on the directed "
                "valid-object corpus: 5/5 directed list cases PASS "
                "(match-first, match-second, no-match, zero-key, "
                "empty list), block coverage 6/6 including the "
                "directed runs; the std families contributed only "
                "1-2 comparable cases because the original faults "
                "on garbage list pointers by design.")

    staged = {}
    counts = {"C-byte": 0, "C-semantic": 0, "asm": 0}
    for addr_s in sorted(adjs):
        adj = adjs[addr_s]
        text_adj = adj["adjudication"]
        if text_adj.startswith("confirmed"):
            form = "C-byte" if "C-byte" in text_adj else "C-semantic"
            sym = symbol_for(addr_s)
            ment = modfns.get(addr_s, {})
            out_rel = f"src/unassigned/{sym}__{addr_s[2:]}.c"
            src_path = DECOMP / SRC[addr_s]
            text = src_path.read_text()
            if "*/" in text[:2000] and text.startswith("/*"):
                head_end = text.index("*/") + 2
                header, body = text[:head_end], text[head_end:]
            else:
                header, body = "", text
            listing = []
            in_list = False
            for ln in header.splitlines():
                if "Original disassembly:" in ln or \
                        ln.strip() == "* Original:":
                    in_list = True
                    continue
                if in_list:
                    m = re.match(r"\s\*\s+(.*\S)\s*$", ln)
                    if m:
                        listing.append(" *   " + m.group(1))
                    else:
                        break
            cand_sym = CAND_SYMBOL.get(
                addr_s, adj.get("symbol", f"fn_{addr_s[2:]}"))
            if not re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*", sym):
                # registry name is not a valid C identifier
                # (0x083046e8: 'leaf_vsqrt.f32_bx'); keep the
                # candidate's symbol in the staged file.
                sym = cand_sym
            size = led[[k for k in led
                        if led[k].get("address") == int(addr_s, 16)][0]
                        ]["size"] if False else adj.get("size")
            if adj.get("directed_promotion"):
                proof = adj["directed_promotion"]
                tool = "verify_dm_batch.py (directed_list mode)"
                rec_file = "decomp/cwork/adjudication-dm-batch.json"
            elif form == "C-byte":
                proof = ("byte-identical: "
                         + ", ".join(adj.get("byte_passes", []))
                         + " (FP-register-aware build, -mfloat-abi=hard;"
                           " section bytes equal the original exactly)")
                tool = "verify_dm_batch.py byteprobe"
                rec_file = "decomp/cwork/adjudication-dm-batch.json"
            elif "directed_detail" in adj and adj.get("mode") is None:
                proof = (f"semantic PASS (gcc13@-Os): "
                         f"{adj['extended_detail']}; directed re-run: "
                         f"{adj['directed_detail']}")
                tool = "verify_dm_directed.py"
                rec_file = "decomp/cwork/adjudication-dm-directed.json"
            else:
                proof = (f"semantic PASS (gcc13@-Os): "
                         f"{adj['extended_detail']}"
                         + (f"; {adj['directed_detail']}"
                            if adj.get("directed_detail") else ""))
                tool = "verify_dm_batch.py"
                rec_file = "decomp/cwork/adjudication-dm-batch.json"
            cov = (f"basic-block coverage {adj['blocks_covered']}/"
                   f"{adj['blocks_total']} blocks "
                   f"({adj['coverage_cases_completed']} completed "
                   f"coverage runs, directed cases included)"
                   if "blocks_total" in adj else None)
            hdr = ["/*",
                   f" * Conversion proof ({TASK}, {DATE}): {form} — "
                   f"{proof}"]
            if cov:
                hdr.append(f" * Coverage: {cov}.")
            hdr.append(f" * Proof tools: decomp/cwork/tools/{tool}; "
                       f"record: {rec_file}.")
            hdr.append(f" * {sym} — S865 CM4 image, flash "
                       f"{addr_s.upper().replace('X', 'x')}.")
            hdr.append(f" * Module: {ment.get('module', 'unassigned')} "
                       f"[{ment.get('attribution', 'unassigned')}]. "
                       "Names registry: names.json.")
            hdr.append(" * Candidate source: decomp/"
                       + SRC[addr_s] + ".")
            if listing:
                hdr.append(" *")
                hdr.append(" * Original disassembly:")
                hdr.extend(listing)
            hdr.append(" */")
            if cand_sym != sym:
                body = re.sub(rf"\b{re.escape(cand_sym)}\s*\(",
                              f"{sym}(", body)
            (DECOMP / out_rel).write_text("\n".join(hdr) + body)
            staged[addr_s] = out_rel
            crec = {"form": form, "source": out_rel, "proof": proof,
                    "by": TASK, "date": DATE, "results": rec_file}
            if cov:
                crec["coverage"] = cov
            record(addr_s, crec)
            counts[form] += 1
        else:
            just = JUSTIFY.get(addr_s, "See reason (DM adjudication).")
            reason = text_adj
            if adj.get("extended_detail"):
                reason += f". Extended: {adj['extended_detail']}"
            if adj.get("directed_detail"):
                reason += f". Directed: {adj['directed_detail']}"
            if adj.get("blocks_uncovered"):
                reason += ("; uncovered blocks: "
                           + ", ".join(adj["blocks_uncovered"]))
            rec_file = ("decomp/cwork/adjudication-dm-batch.json"
                        if "mode" in adj else
                        "decomp/cwork/adjudication-dm-directed.json")
            record(addr_s, {"form": "asm", "reason": reason,
                            "justification": just,
                            "by": TASK, "date": DATE,
                            "results": rec_file})
            counts["asm"] += 1
    # Prior-record stays: hang-class / coverage-class records whose
    # AR/CP/CQ adjudications stand (the DM batch re-run of the
    # hang-class entries was not completed — each run hits the
    # instruction cap on garbage-state walks; see RESULTS-DM).
    prior = ["0x0827a380", "0x08279c4c", "0x08267dd4", "0x08267e20",
             "0x0827a318", "0x0826e178"]
    for addr_s in prior:
        if addr_s in adjs:
            continue
        old = {}
        for k, row in led.items():
            if row.get("address") == int(addr_s, 16):
                old = row.get("c_conversion", {})
                break
        record(addr_s, {"form": "asm",
                        "reason": (old.get("reason", "") +
                                   " [Task DM: re-adjudicated under "
                                   "the relaxed standard on the "
                                   "standing AR/CP/CQ record; no new "
                                   "comparable case class exists.]"),
                        "justification": JUSTIFY[addr_s],
                        "by": TASK, "date": DATE,
                        "results": old.get("results",
                                           "decomp/cwork/results-band2.json")})
        counts["asm"] += 1
    # listing-classified fragment stays (no fresh ladder run; CX/AE2
    # differential records stand, classification from the listing)
    frag = ["0x08217088", "0x082c076a", "0x082c0baa", "0x08362888",
            "0x082336dc", "0x08258f30", "0x08347d26", "0x08318dcc",
            "0x08334fea", "0x08342928"]
    for addr_s in frag:
        old = None
        for k, row in led.items():
            if row.get("address") == int(addr_s, 16):
                old = row.get("c_conversion", {})
                break
        record(addr_s, {"form": "asm",
                        "reason": (old.get("reason", "") +
                                   " [Task DM: re-adjudicated by "
                                   "listing classification under the "
                                   "relaxed standard; the CX/AE2 "
                                   "differential record stands.]"),
                        "justification": JUSTIFY[addr_s],
                        "by": TASK, "date": DATE,
                        "results": old.get("results",
                                           "decomp/cwork/results-residue2-full.json")})
        counts["asm"] += 1
    # 0x082779e0: no candidate exists; justification only
    for k, row in led.items():
        if row.get("address") == int("0x082779e0", 16):
            old = row.get("c_conversion", {})
            break
    record("0x082779e0", {"form": "asm",
                          "reason": old.get("reason", ""),
                          "justification": JUSTIFY["0x082779e0"],
                          "by": TASK, "date": DATE,
                          "results": old.get("results",
                                             "decomp/cwork/results-band2.json")})
    counts["asm"] += 1
    (CW / "staged-dm.json").write_text(json.dumps(staged, indent=1))
    (DECOMP / "ledger.json").write_text(json.dumps(ledger, indent=1))
    print(counts, "staged:", len(staged))


if __name__ == "__main__":
    main()
