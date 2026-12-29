#!/usr/bin/env python3
"""MW-SPIKE3 verification: for every BSim proposal at similarity
>= 0.70, compare query (S865 sample) and matched function from the
raw segment bytes with capstone: size, mnemonic-sequence similarity,
immediate-constant overlap, and census callee overlap (callee names
resolved in the matched function's own model registry).

Verdict rule (stated before scoring): VERIFIED if the mnemonic
sequence ratio >= 0.85, or >= 0.70 with at least one corroborating
channel (shared named callee, or immediate-overlap >= 0.5, or exact
size match). Otherwise REJECTED. Byte-identical spans (modulo the
matched model's own bytes being a different model's build) are
reported in the evidence.

Run with the decomp-tools venv python (capstone 5.0.7).
Inputs: results JSONL from QueryBSim.java + scratch dir from
prep_mw3.py. Output: mw3-results.json in this directory.
"""
import difflib
import json
import re
import sys
from pathlib import Path

from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
SCRATCH = Path(sys.argv[1]) if len(sys.argv) > 1 else \
    Path.home() / "workspace/airreps/mw3-scratch"
QUERY_JSONL = SCRATCH / "query_results.jsonl"
THRESH = 0.70

sys.path.insert(0, str(HERE))
from prep_mw3 import decided_names  # noqa: E402

CENSUS = {}
SEGS = {}
BASE = {}
for model in ("s865", "s705", "s605", "boot"):
    c = json.loads((DECOMP / f"census-{model}.json").read_text()) \
        if model != "boot" else json.loads(
            (DECOMP / "census-bootregion.json").read_text())
    CENSUS[model] = {f["address"]: f for f in c["functions"]}
    SEGS[model] = (SCRATCH / "segs" / f"cm4_{model}.bin").read_bytes()
    BASE[model] = 0x08003000 if model == "boot" else \
        c["summary"]["segment"]["base"]
DECIDED = {m: decided_names(m) for m in CENSUS}
EXE_MODEL = {"cm4_s865.bin": "s865", "cm4_s705.bin": "s705",
             "cm4_s605.bin": "s605", "cm4_boot.bin": "boot"}

md = Cs(CS_ARCH_ARM, CS_MODE_THUMB)
md.detail = False


def disasm(model, addr, size):
    off = addr - BASE[model]
    code = SEGS[model][off:off + size]
    mnems, imms = [], []
    for ins in md.disasm(code, addr):
        mnems.append(ins.mnemonic)
        imms += [int(x, 0) for x in
                 re.findall(r"#(-?0x[0-9a-f]+|-?\d+)", ins.op_str)]
    return mnems, imms


def callees(model, addr):
    f = CENSUS[model].get(addr)
    return set(f["calls"]) if f else set()


def main():
    sample = json.loads(
        (DECOMP / "cwork/mw-spike3-sample.json").read_text())
    queries = {}
    for line in QUERY_JSONL.read_text().splitlines():
        if line.strip():
            row = json.loads(line)
            queries[row["sample"]] = row.get("matches", [])
    rows, n_prop, n_ver = [], 0, 0
    s865_addrs = sorted(CENSUS["s865"])
    for s in sample:
        addr = int(s, 16)
        qf = CENSUS["s865"].get(addr)
        if qf is None:
            # Sample callee target is not a census entry (2 of 30):
            # body bounded by the next census entry, same rule the
            # query program was built with (disclosed in RESULTS).
            import bisect
            nxt = s865_addrs[bisect.bisect_right(s865_addrs, addr)]
            qf = {"size": nxt - addr, "calls": []}
        rows_note = qf
        qmn, qim = disasm("s865", addr, qf["size"])
        matches = sorted(queries.get(s, []),
                         key=lambda m: -m["sim"])
        props = []
        for m in matches:
            if m["sim"] < THRESH:
                continue
            model = EXE_MODEL.get(m["exe"])
            if model is None:
                continue
            maddr = int(m["addr"], 16)
            mf = CENSUS[model].get(maddr)
            if mf is None:
                continue
            mmn, mim = disasm(model, maddr, mf["size"])
            seq = difflib.SequenceMatcher(None, qmn, mmn).ratio()
            qs, ms = set(qim), set(mim)
            imm_ov = (len(qs & ms) / max(1, min(len(qs), len(ms)))
                      if qs and ms else 0.0)
            qc, mc = callees("s865", addr), callees(model, maddr)
            # cross-model callees sit at different addresses; compare
            # callee *names* via each model's decided registry instead
            qcn = {DECIDED["s865"][f"0x{c:08x}"] for c in qc
                   if f"0x{c:08x}" in DECIDED["s865"]}
            mcn = {DECIDED[model][f"0x{c:08x}"] for c in mc
                   if f"0x{c:08x}" in DECIDED[model]}
            shared_named = sorted(qcn & mcn)
            size_eq = qf["size"] == mf["size"]
            verified = seq >= 0.85 or (seq >= 0.70 and (
                shared_named or imm_ov >= 0.5 or size_eq))
            n_prop += 1
            n_ver += bool(verified)
            props.append({
                "exe": m["exe"], "name": m["name"], "addr": m["addr"],
                "sim": m["sim"], "signif": m["signif"],
                "matched_size": mf["size"], "query_size": qf["size"],
                "seq_ratio": round(seq, 3),
                "imm_overlap": round(imm_ov, 3),
                "shared_named_callees": shared_named,
                "verified": verified,
                "evidence": (
                    f"seq {seq:.2f}, size {qf['size']}->{mf['size']}, "
                    f"imm-overlap {imm_ov:.2f}, "
                    f"shared named callees {shared_named or '[]'}"),
            })
        best = matches[0] if matches else None
        rows.append({
            "sample": s, "size": qf["size"],
            "best_match": ({"exe": best["exe"], "name": best["name"],
                            "addr": best["addr"], "sim": best["sim"],
                            "signif": best["signif"]} if best else None),
            "proposals_ge_070": props,
            "verified_identification": any(
                p["verified"] for p in props),
        })
    out = {
        "threshold": THRESH,
        "samples": len(rows),
        "proposals_ge_070": n_prop,
        "verified_proposals": n_ver,
        "precision": (n_ver / n_prop) if n_prop else None,
        "yield_verified_samples": sum(
            1 for r in rows if r["verified_identification"]),
        "rows": rows,
    }
    (HERE / "mw3-results.json").write_text(json.dumps(out, indent=1))
    print(f"proposals {n_prop} verified {n_ver} "
          f"precision {out['precision']} "
          f"yield {out['yield_verified_samples']}/{len(rows)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
