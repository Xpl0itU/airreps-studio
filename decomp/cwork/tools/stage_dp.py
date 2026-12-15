#!/usr/bin/env python3
"""Task DP staging: land adjudicated outcomes into the work ledger +
src/unassigned/. Promotions: the two loop-walk records (item 1,
root-caused to a harness instruction-cap artefact), three bespoke-
steered band stays (item 2), and the six standalone "other"
fragments (item 3). Mirrors stage_do.py."""
import json
from pathlib import Path

DECOMP = Path(__file__).resolve().parents[2]
LEDGER = DECOMP / "ledger.json"
SRC = DECOMP / "src" / "unassigned"
BAND = DECOMP / "cwork" / "band3" / "band-sim"
DPD = DECOMP / "cwork" / "dp"

HDR = """/*
 * {name} -- S865 stock function at {addr} (ledger extent {size} bytes).
 *
 * C conversion (Task DP, 2026-12-15) -- promoted to C-semantic under
 * the no-assembly rule. Acceptance is behavioural equivalence on the
 * emulator differential runner, NOT byte identity.
 * {proof}
 * Callees are external symbols (ext_*), resolved by the link map.
 */
"""

CAP_NOTE = ("DO's reported candidate non-return was a harness "
            "artefact, root-caused in DP: the directed runner's "
            "40,000-instruction cap sits just above the originals' "
            "cyclic-walk completion counts (36,520 and 39,159 "
            "instructions) while the sim-backend candidates need "
            "~1.6x the instructions per walk iteration (57,976 and "
            "59,658). At a 300,000 cap both candidates complete "
            "every case with identical results; no translation "
            "divergence exists. ")

PROMO = {
    "0x0827928c": dict(
        src=BAND / "func_0827928c__0827928c.c",
        proof="Proof (verify_dp.py, 2026-12-15): standard 128-case "
              "seeded differential PASS (Task DO); generic directed "
              "corpus re-run at a 300,000-instruction cap: 148 "
              "compared cases, zero failures; bespoke valid-object "
              "corpus (4 cases: type-0x20 record loop incl. the "
              "no-table-match tail, type-0x40 one- and two-node "
              "walks) zero failures; block coverage 25/25. "
              + CAP_NOTE),
    "0x0827a8a0": dict(
        src=BAND / "func_0827a8a0__0827a8a0.c",
        proof="Proof (verify_dp.py, 2026-12-15): standard 128-case "
              "seeded differential PASS (Task DO); generic directed "
              "corpus re-run at a 300,000-instruction cap: 145 "
              "compared cases, zero failures; bespoke valid-object "
              "corpus (8 cases: type-4 byte dispatch incl. the "
              "callee-unlink paths, type-2 bit-1 scan, loop-B "
              "callee-compare exit) zero failures; block coverage "
              "31/31. The bespoke corpus aliases the head struct "
              "onto its first node (node at head+4) so the modelled "
              "callee unlink writes, which can only target AAPCS "
              "argument registers, land on the head pointer the "
              "loop reloads. " + CAP_NOTE),
    "0x0827a5f0": dict(
        src=BAND / "func_0827a5f0__0827a5f0.c",
        proof="Proof (verify_dp.py, 2026-12-15): standard 128-case "
              "seeded differential PASS and generic directed corpus "
              "148 compared, zero failures (Task DO, blocks 22/23); "
              "bespoke case modelling ext_081fd9d0's contract (it "
              "stores a table pointer into the caller's slot and "
              "returns a count; the table's first entry matches the "
              "a1 key) reaches the match-found exit 0x0827a728, "
              "zero failures; block coverage 23/23."),
    "0x082186b8": dict(
        src=BAND / "func_082186b8__082186b8.c",
        proof="Proof (verify_dp.py, 2026-12-15): standard 128-case "
              "seeded differential PASS and generic directed corpora "
              "244 compared, zero failures (Task DO, blocks 61/64 "
              "at the CO span 458); bespoke corpus zeroing the RAM "
              "entry table at 0x14233170 via pokes (the field-zero "
              "variant at offsets +0x238/+0x240) across 13 dispatch "
              "values, zero failures; block coverage 64/64."),
    "0x08293718": dict(
        src=BAND / "func_08293718__08293718.c",
        proof="Proof (verify_dp.py, 2026-12-15): standard 128-case "
              "seeded differential PASS and generic directed corpora "
              "244 compared, zero failures (Task DO, blocks 13/16 "
              "at the CO span 290); bespoke record-stream corpus "
              "(TBB tag values 1, 2 and 12 at byte[record+4], "
              "0x0d-tagged record) reaches 0x082937bc, 0x082937de "
              "and 0x08293836, zero failures; block coverage 16/16."),
    "0x08219a4c": dict(
        src=DPD / "func_08219a4c__08219a4c.c",
        proof="Proof (adjudicate_dp.py, 2026-12-15): standalone "
              "'other' fragment per the Task DO census -- a complete "
              "mini-function at its ledger extent (22 bytes, 1 "
              "block). Standard 128-case seeded differential PASS; "
              "block coverage 1/1."),
    "0x082652f0": dict(
        src=DPD / "func_082652f0__082652f0.c",
        proof="Proof (adjudicate_dp.py, 2026-12-15): standalone "
              "'other' fragment per the Task DO census -- a complete "
              "mini-function at its ledger extent (10 bytes, 1 "
              "block). Standard 128-case seeded differential PASS; "
              "block coverage 1/1."),
    "0x082752d4": dict(
        src=DPD / "func_082752d4__082752d4.c",
        proof="Proof (adjudicate_dp.py, 2026-12-15): standalone "
              "'other' fragment per the Task DO census -- a complete "
              "mini-function at its ledger extent (26 bytes, 3 "
              "blocks). Standard 128-case seeded differential PASS; "
              "block coverage 3/3."),
    "0x0827607c": dict(
        src=DPD / "func_0827607c__0827607c.c",
        proof="Proof (adjudicate_dp.py, 2026-12-15): standalone "
              "'other' fragment per the Task DO census -- a complete "
              "mini-function at its ledger extent (30 bytes, 3 "
              "blocks). Standard 128-case seeded differential PASS; "
              "block coverage 3/3."),
    "0x08281984": dict(
        src=DPD / "func_08281984__08281984.c",
        proof="Proof (adjudicate_dp.py, 2026-12-15): standalone "
              "'other' fragment per the Task DO census -- a complete "
              "mini-function at its ledger extent (30 bytes, 6 "
              "blocks). Standard 128-case seeded differential PASS "
              "(126 compared, 2 skipped); block coverage 6/6."),
    "0x082d5528": dict(
        src=DPD / "func_082d5528__082d5528.c",
        proof="Proof (adjudicate_dp.py, 2026-12-15): standalone "
              "'other' fragment per the Task DO census -- a complete "
              "mini-function at its ledger extent (26 bytes, 1 "
              "block). Standard 128-case seeded differential PASS; "
              "block coverage 1/1."),
}


def main():
    led = json.loads(LEDGER.read_text())
    by_addr = led["functions"]
    staged = []
    for addr_s, spec in PROMO.items():
        fn = by_addr[addr_s]
        cur = fn.get("c_conversion")
        assert cur is None or cur["form"] == "asm", (addr_s, cur)
        body = spec["src"].read_text()
        cut = body.find("*/")
        assert cut > 0, addr_s
        body = body[cut + 2:].lstrip("\n")
        name = fn.get("name") or f"func_{addr_s[2:]}"
        hdr = HDR.format(name=name, addr=addr_s, size=fn["size"],
                         proof=spec["proof"])
        out = SRC / f"{name}__{addr_s[2:]}.c"
        out.write_text(hdr + body)
        fn["c_conversion"] = {
            "form": "C-semantic",
            "source": f"src/unassigned/{out.name}",
            "proof": "emulator differential (verify_dp.py / "
                     "adjudicate_dp.py): see source header",
            "by": "Task DP (C-conversion tranche 4)",
            "date": "2026-12-15",
        }
        staged.append(out.name)
        print("promoted", addr_s, "->", out.name)
    LEDGER.write_text(json.dumps(led, indent=1) + "\n")
    print("staged", len(staged), "promotions")


if __name__ == "__main__":
    main()
