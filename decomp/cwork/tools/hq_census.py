#!/usr/bin/env python3
"""hq_census — Task HQ pattern census for the gen_band
umlal/smlal/umaal carry-loss defect (convicted by Task
HP on the boot track, fixed at the single emission site
in gen_band.py).

Census rule (mechanical, vintage-independent, the
hm_census1 shape): for every census record, take its
current candidate source (newest payload prior; for
promoted records the staged source's source-of-record),
scan the source's own header disassembly for
umlal/smlal/umaal instructions, and check the rendered
block for that instruction for the BUGGY accumulator
form: `_p = ((uint64_t)rhi << 32) | (uint64_t)rlo + ...`
(the low word's carry into the high word is lost: the
unparenthesised accumulator parses as
(rhi<<32) | (rlo + prod)). The fixed form closes the
accumulator parenthesis before the `+`:
`_p = (((uint64_t)rhi << 32) | (uint64_t)rlo) + ...`.
A record is in the HQ population iff it has >= 1 buggy
site.

Output: hq-census.json {checked_sources, population:
{addr: {source, size, size_correction, census_row,
form, sites:[...]}}}.
"""
import json
import re
import sys
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"
sys.path.insert(0, str(HERE))

import hm_census1 as hc1  # noqa: E402  (collect_priors)

# extend the prior order through the H-series
hc1.ORDER = hc1.ORDER + ["hm", "ha", "hb", "hd", "he",
                         "hg", "hl"]

HDR_INSN = hc1.HDR_INSN
LABEL = hc1.LABEL
MNEMS = ("umlal", "smlal", "umaal")
BUGGY = re.compile(r"<< 32\) \| \(uint64_t\)[A-Za-z0-9_]+ \+")
FIXED = re.compile(r"<< 32\) \| \(uint64_t\)[A-Za-z0-9_]+\) \+")


def affected_sites(src_text):
    """[(addr, mnemonic)] of umlal-class instructions
    whose rendered block carries the buggy (carry-loss)
    accumulator form."""
    insns = {}
    for m in HDR_INSN.finditer(src_text):
        insns[int(m.group(1), 16)] = (m.group(2), m.group(3))
    labels = [(m.start(), int(m.group(1), 16))
              for m in LABEL.finditer(src_text)]
    labels.sort()
    out = []
    for a, (mn, _ops) in insns.items():
        if mn.replace(".w", "") not in MNEMS:
            continue
        chunk = None
        for j, (pos, la) in enumerate(labels):
            if la <= a:
                end = labels[j + 1][0] if j + 1 < len(labels) \
                    else len(src_text)
                chunk = src_text[pos:end]
            else:
                break
        if chunk is None:
            continue
        for line in chunk.splitlines():
            if "_p =" in line and "<< 32" in line:
                if BUGGY.search(line):
                    out.append((a, mn))
                break
    return out


def main():
    led = json.loads((DECOMP / "ledger.json").read_text())
    priors = hc1.collect_priors()
    promoted_src = {}
    for f in (DECOMP / "src").rglob("*.c"):
        t = f.read_text(errors="replace")
        m = re.search(r"source of record for the proof is\s+"
                      r"(cwork/\S+)", t)
        if m:
            mm = re.search(r"app_fn_([0-9A-F]{8})|"
                           r"at 0x([0-9A-F]{8})", t)
            if mm:
                a = "0x" + (mm.group(1) or mm.group(2)).lower()
                promoted_src[a] = m.group(1)
    pop = {}
    checked = 0
    for addr_s, row in sorted(led.items()):
        cc = row.get("c_conversion")
        form = cc.get("form") if isinstance(cc, dict) else None
        src = promoted_src.get(addr_s)
        prior = priors.get(addr_s)
        if src is None and prior:
            src = prior[1].get("probe_source")
        if not src:
            continue
        p = DECOMP / src
        if not p.exists():
            continue
        checked += 1
        sites = affected_sites(p.read_text(errors="replace"))
        if sites:
            pop[addr_s] = {
                "source": src,
                "size": row["size"],
                "size_correction":
                    (prior[1].get("size_correction")
                     if prior else None),
                "census_row": True,
                "form": form,
                "sites": [f"0x{a:08x}:{mn}" for a, mn in sites],
            }
    (CW / "hq-census.json").write_text(json.dumps(
        {"checked_sources": checked, "population": pop},
        indent=1))
    print(f"checked {checked} candidate sources; "
          f"population {len(pop)} records; "
          f"sites {sum(len(v['sites']) for v in pop.values())}")
    print("by form:", Counter(v["form"] for v in pop.values()))


if __name__ == "__main__":
    main()
