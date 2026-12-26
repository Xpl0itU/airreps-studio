#!/usr/bin/env python3
"""Task HE candidate regeneration.

Two sets:
  lr   — the 10 newly declared entry-LR records: regenerate
         with gen_band.ENTRY_REGS populated (render seeds
         lr_ from the runner's entry page) at census size.
  frag — the 6 no-return-path fragment records: regenerate
         at the fuller extent (GZ oracle span when present,
         else the candidate-source header span).

Output: sources under cwork/he-gen/{sim,nat}/ and
he-gen-manifest.json {addr: {source, build, size, kind}}.
Generation only — adjudication is he_readjudicate.py's.
"""
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

import gen_band  # noqa: E402
import fp_probe  # noqa: E402
import ft_formed as ft  # noqa: E402
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS  # noqa: E402

HERE = Path(__file__).resolve().parent
CW = HERE.parent
MD = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
MD.detail = True

LR10 = ["0x08298b3c", "0x0833efe4", "0x08342dd8", "0x08342ea8",
        "0x083466c8", "0x08346810", "0x0834714c", "0x08362458",
        "0x0836248c", "0x083624bc"]
FRAG = {  # addr: fuller extent
    "0x0830e3d6": 176, "0x0830f55c": 236, "0x0830c414": 108,
    "0x083115f6": 652, "0x083127d2": 742, "0x08313296": 888}

pop = {}
for r in json.loads((CW / "population-gx-formed.json")
                    .read_text())["functions"]:
    pop[r["address"]] = r
LED = json.loads((CW.parent / "ledger.json").read_text())


def ledger_row(addr_s):
    return LED[addr_s]


def backend_of(prior):
    src = prior["probe_source"]
    return "nat" if "/nat/" in src else "sim"


def symbol_of(addr_s):
    return Path(pop[addr_s]["prior"]["probe_source"]).stem.split("__")[0]


def main():
    out = {}
    root = CW / "he-gen"
    # --- LR set
    gen_band.ENTRY_REGS.update(ft.ENTRY_LR_RECORDS)
    for addr_s in LR10:
        row = ledger_row(addr_s)
        grow = {"address": addr_s, "size": row["size"],
                "symbol": symbol_of(addr_s)}
        cands, err = fp_probe.gen_candidates(grow, root, MD)
        if err or not cands:
            out[addr_s] = {"kind": "lr", "error": str(err)}
            print(addr_s, "LR regen failed:", err, flush=True)
            continue
        be = backend_of(pop[addr_s]["prior"])
        ent = next((c for c in cands
                    if f"/{be}/" in c["source"].replace(
                        "fp-band1", "he-gen")), cands[0])
        src = (f"cwork/he-gen/{be}/"
               f"{symbol_of(addr_s)}__{int(addr_s, 16):08x}.c")
        out[addr_s] = {
            "kind": "lr", "source": src,
            "build": pop[addr_s]["prior"]["probe_semantic_build"],
            "size": row["size"]}
        print(addr_s, "LR regenerated ->", src, flush=True)
    # --- fragment set (no ENTRY_REGS declarations)
    gen_band.ENTRY_REGS.clear()
    for addr_s, full in FRAG.items():
        row = ledger_row(addr_s)
        grow = {"address": addr_s, "size": full,
                "symbol": symbol_of(addr_s)}
        cands, err = fp_probe.gen_candidates(grow, root, MD)
        if err or not cands:
            out[addr_s] = {"kind": "frag", "error": str(err)}
            print(addr_s, "frag regen failed:", err, flush=True)
            continue
        be = backend_of(pop[addr_s]["prior"])
        src = (f"cwork/he-gen/{be}/"
               f"{symbol_of(addr_s)}__{int(addr_s, 16):08x}.c")
        out[addr_s] = {
            "kind": "frag", "source": src,
            "build": pop[addr_s]["prior"]["probe_semantic_build"],
            "size": full}
        print(addr_s, "frag regenerated ->", src, flush=True)
    (CW / "he-gen-manifest.json").write_text(json.dumps(out, indent=1))


if __name__ == "__main__":
    main()
