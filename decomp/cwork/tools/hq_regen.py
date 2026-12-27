#!/usr/bin/env python3
"""hq_regen — Task HQ regeneration.

1. The sweep target 0x081ca518 (the descent census's
   only main-track record with umlal-class sites in its
   body; GT-era verdict: no candidate, both backends
   unsupported — the pre-HO generator had no umlal
   emission at all): generate with the FIXED gen_band
   into cwork/hq-gen/ and write population-hq.json
   (hm shape).
2. Regression sample: HM-era records (generated with
   the gen_band of cff5957f; since then gen_band changed
   ONLY in the two umlal commits dc6ca2f5 + 4b2ebd91)
   regenerated into cwork/hq-reg/ — for non-umlal
   bodies the regenerated sim candidate must be
   byte-identical to the source of record, proving the
   generator change is pattern-scoped. Also writes
   population-hqreg.json (original sources) for a
   verdict-reproduction re-adjudication subset.
"""
import json
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"
sys.path.insert(0, str(HERE))

from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, \
    CS_MODE_MCLASS  # noqa: E402
import fp_probe  # noqa: E402

MD = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
MD.detail = True

TARGET = "0x081ca518"
REG_SAMPLE = [
    # spread over HM outcomes (promotions + stays)
    "0x08223954",  # HM PROMOTE (item 2)
    "0x082174a8",  # HM PROMOTE (item 3)
    "0x081e412c",  # HM PROMOTE (item 4)
    "0x082b9adc",  # HM reconfirmed C-semantic (item 1)
    "0x081ca76c",  # HM item-1 specimen, CP stay
    "0x0824cec0",  # HM FAIL -> CP (item 3)
    "0x0824f230",  # HM FAIL stay (item 3 remainder)
    "0x081cad98",  # HM FAIL stay
]
REG_RUN = REG_SAMPLE[:6]


def gen_size_of(src_path):
    m = re.search(r"flash 0x[0-9a-fA-F]+, (\d+) bytes",
                  src_path.read_text(errors="replace"))
    return int(m.group(1))


def main():
    led = json.loads((DECOMP / "ledger.json").read_text())
    # --- target ---
    sym = "fn_081ca518"
    out, err = fp_probe.gen_candidates(
        {"address": TARGET, "symbol": sym,
         "size": led[TARGET]["size"]}, CW / "hq-gen", MD)
    print("target gen:", out, err, flush=True)
    src = f"cwork/hq-gen/sim/{sym}__{TARGET[2:]}.c"
    assert (DECOMP / src).exists(), "target candidate missing"
    text = (DECOMP / src).read_text()
    assert "(((uint64_t)" in text and "<< 32) | (uint64_t)" in text
    rows = [{
        "address": TARGET,
        "size": led[TARGET]["size"],
        "size_correction": None,
        "prior": {"probe_source": src,
                  "probe_semantic_build": "gcc13@-Os",
                  "size_correction": None},
        "hq_sites": ["0x081ca562:umlal", "0x081ca56a:umlal",
                     "0x081ca572:umlal"],
    }]
    (CW / "population-hq.json").write_text(json.dumps(
        {"functions": rows}, indent=1))
    print("population-hq.json: 1 row; fixed-form render present")

    # --- regression sample: regen + byte diff ---
    hm = json.loads((CW / "adjudication-hm.json").read_text())
    hm = hm.get("adjudications", hm)
    pops = {}
    for f in ("population-hm1.json", "population-hm2.json",
              "population-hm3v.json", "population-hm4.json",
              "population-hm4b.json"):
        d = json.loads((CW / f).read_text())
        for r in d["functions"]:
            pops[r["address"]] = r
    diffs = {}
    reg_rows = []
    for addr_s in REG_SAMPLE:
        e = hm[addr_s]
        src_rel = e["probe_source"]
        src_path = DECOMP / src_rel
        gs = gen_size_of(src_path)
        sym = src_path.stem.split("__")[0]
        fp_probe.gen_candidates(
            {"address": addr_s, "symbol": sym, "size": gs},
            CW / "hq-reg", MD)
        new = CW / "hq-reg" / "sim" / \
            f"{sym}__{addr_s[2:]}.c"
        same = new.exists() and \
            new.read_bytes() == src_path.read_bytes()
        diffs[addr_s] = {"source": src_rel, "gen_size": gs,
                         "byte_identical": same}
        print(addr_s, "regen byte-identical:", same, flush=True)
        if addr_s in REG_RUN:
            rec = pops[addr_s]
            reg_rows.append({
                "address": addr_s,
                "size": rec["size"],
                "size_correction":
                    rec.get("size_correction"),
                "prior": rec.get("prior") or rec,
                "census_row": True,
            })
    (CW / "hq-regen-diff.json").write_text(json.dumps(
        diffs, indent=1))
    (CW / "population-hqreg.json").write_text(json.dumps(
        {"functions": reg_rows}, indent=1))
    print("population-hqreg.json:", len(reg_rows), "rows")


if __name__ == "__main__":
    main()
