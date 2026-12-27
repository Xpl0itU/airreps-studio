#!/usr/bin/env python3
"""hm_census1 — Task HM item 1 pattern census.

The gen_band flag-model defect (RESULTS-HL exp 1): a
non-S adc/sbc whose rendered block writes the modelled
flags. Census rule (mechanical, vintage-independent):
for every census record, take its current candidate
source (the probe_source of the NEWEST adjudication /
population payload that carries one; for promoted
records the decomp/src header names its source of
record), scan the source's own header disassembly for
adc/sbc instructions whose mnemonic carries no 's'
(non-S), and check the rendered block for that
instruction (text between its L<addr> label and the
next label) for a flag write (fC = / fN = / fZ = /
fV =). A record is in the item-1 population iff it has
>= 1 such block.

Output: hm-census1.json {addr: {source, size,
size_correction, census_row, form, sites:[...]}}.
"""
import json
import re
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"

# tranche order, oldest -> newest (newest prior wins)
ORDER = ["fp", "fq", "fr", "fs", "ft", "fv", "fw", "fx",
         "fy", "fz", "gc", "gd", "ge", "gh", "gi", "gj",
         "gt", "gu", "gw", "gx", "gy", "gz", "ha", "hb",
         "hc", "hd", "he", "hf", "hg", "hh", "hi", "hj",
         "hk", "hl"]


def load_rows(path):
    try:
        d = json.loads(path.read_text())
    except Exception:
        return []
    rows = d.get("functions") or d.get("adjudications") or d
    if isinstance(rows, list):
        return [r for r in rows if isinstance(r, dict)]
    if isinstance(rows, dict):
        out = []
        for k, v in rows.items():
            if isinstance(v, dict):
                v = dict(v)
                v.setdefault("address", k)
                out.append(v)
        return out
    return []


def collect_priors():
    priors = {}   # addr -> (rank, prior, size)
    files = []
    for i, t in enumerate(ORDER):
        for pat in (f"population-{t}*.json",
                    f"adjudication-{t}*.json"):
            for f in sorted(CW.glob(pat)):
                files.append((i, f))
    for rank, f in files:
        for r in load_rows(f):
            addr = r.get("address")
            if not addr:
                continue
            prior = r.get("prior") or r
            src = prior.get("probe_source")
            if not src:
                continue
            cur = priors.get(addr)
            if cur is None or rank >= cur[0]:
                priors[addr] = (rank, prior, r.get("size"))
    return priors


HDR_INSN = re.compile(
    r"^\s*\*\s+0x([0-9a-f]{8})\s+(\S+)\s+(.+)$", re.M)
LABEL = re.compile(r"^L([0-9a-f]{8}):", re.M)
# one addsub brace block + the assignment of its result
ADDSUB = re.compile(
    r"\{ (?:uint64_t _s|int64_t _d) = [^\n]*\n"
    r"(?P<body>(?:[^\n]*\n)*?)"
    r"\s*(?P<dst>r\d+|lr_) = _res;")


def affected_sites(src_text):
    """[(addr, mnemonic)] of non-S adc/sbc whose rendered
    block writes flags. The rendered block for an
    instruction is the basic-block chunk (label with the
    greatest address <= the instruction's); inside it,
    the instruction's own emission is the addsub brace
    block whose carry-in expression (+ fC for adc,
    - (1 - fC) for sbc) is present and whose result is
    assigned to the instruction's destination register.
    It is a defect site iff that brace block also writes
    a flag (fC = / fN = / fZ = / fV =)."""
    insns = {}
    for m in HDR_INSN.finditer(src_text):
        insns[int(m.group(1), 16)] = (m.group(2), m.group(3))
    labels = [(m.start(), int(m.group(1), 16))
              for m in LABEL.finditer(src_text)]
    labels.sort()
    out = []
    for a, (mn, op_str) in insns.items():
        base = mn.replace(".w", "")
        if base not in ("adc", "sbc"):
            continue
        dst = op_str.split(",")[0].strip()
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
        carry = "+ fC" if base == "adc" else "- (1 - fC)"
        for m in ADDSUB.finditer(chunk):
            blk = m.group(0)
            if carry in blk and m.group("dst") == dst and \
                    re.search(r"f[NCZV] = ", blk):
                out.append((a, mn))
                break
    return out


def main():
    led = json.loads((DECOMP / "ledger.json").read_text())
    priors = collect_priors()
    # promoted records: the staged source's header names
    # its source of record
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
    (CW / "hm-census1.json").write_text(json.dumps(
        {"checked_sources": checked, "population": pop},
        indent=1))
    from collections import Counter
    print(f"checked {checked} candidate sources; "
          f"population {len(pop)} records; "
          f"sites {sum(len(v['sites']) for v in pop.values())}")
    print("by form:", Counter(v["form"] for v in pop.values()))


if __name__ == "__main__":
    main()
