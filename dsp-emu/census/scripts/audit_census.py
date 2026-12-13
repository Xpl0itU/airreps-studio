#!/usr/bin/env python3
"""Census audit: classify the undecided bytes, decompose the
unmodelled-density (dens?) population, investigate 'ill' decodes,
derive the XCHAL config fingerprint, the AE inventory, the model
deltas, and the Route E tranche sizing.

Reads the merged tables produced by merge_census.py plus the raw
decoder outputs. Writes tables/audit.json, tables/config_fingerprint
.json, tables/ae_inventory.json, tables/tranches.tsv.
"""
import json
import math
import struct
import sys
from collections import Counter, defaultdict
from pathlib import Path

HERE = Path(__file__).resolve().parent
CENSUS = HERE.parent
TABLES = CENSUS / "tables"
RAW = CENSUS / "raw"
sys.path.insert(0, str(HERE))
from xtensa_elf import parse_elf, section_bytes  # noqa: E402
import capstone
from capstone import Cs, CS_ARCH_XTENSA, CS_MODE_LITTLE_ENDIAN

IMAGES = ["main_s865", "main_s705", "main_s605"] + \
         [f"dso{i:02d}" for i in range(11)]
MD = Cs(CS_ARCH_XTENSA, CS_MODE_LITTLE_ENDIAN)


def load_spec(name):
    return json.loads((TABLES / "seeds" / f"{name}.json").read_text())


def image_bytes(spec):
    raw = Path(spec["file"]).read_bytes()
    if spec["kind"] == "raw":
        return raw, 0
    elf = parse_elf(raw)
    text = {s["name"]: s for s in elf["sections"]}[".text"]
    return section_bytes(raw, text), spec["ghidra_base"] + text["addr"]


def region_of(spec):
    if spec["kind"] == "raw":
        return tuple(spec["region"])
    lo = spec["ghidra_base"] + spec["text_vaddr"][0]
    return lo, lo + (spec["text_vaddr"][1] - spec["text_vaddr"][0])


def entropy(chunk):
    if not chunk:
        return 0.0
    cnt = Counter(chunk)
    n = len(chunk)
    return -sum((c / n) * math.log2(c / n) for c in cnt.values())


def densx_sweep(data, base, start, end):
    """Greedy linear decode with the density-completion rule.
    Returns bytes consumed before the first hard failure."""
    a = start
    while a < end:
        off = a - base
        chunk = data[off:off + 16]
        if not chunk:
            break
        got = None
        for ins in MD.disasm(chunk, a, count=1):
            got = ins.size
            break
        if got is None:
            if (chunk[0] & 0x0F) in range(0x8, 0xE):
                got = 2
            else:
                break
        a += got
    return a - start


audit = {}
dens_patterns = Counter()
dens_total = 0
ill_info = Counter()
ill_bytes = Counter()
for name in IMAGES:
    spec = load_spec(name)
    data, base = image_bytes(spec)
    lo, hi = region_of(spec)
    runs = []
    total_und = 0
    likely_data = 0
    possible_code = 0
    for line in (TABLES / f"coverage_{name}.tsv").read_text().splitlines():
        if line.startswith("start") or not line.strip():
            continue
        s, ln, cl, _tag = line.split("\t")
        s, ln, cl = int(s, 16), int(ln), int(cl)
        if cl != 0:
            continue
        total_und += ln
        off = s - base
        chunk = data[off:off + ln]
        ent = sum(1 for i in range(len(chunk) - 2)
                  if chunk[i] == 0x36 and (chunk[i + 1] & 0x0F) == 0x01)
        # sweep probe: best of starting at s, s+1, s+2 (only worth it
        # for runs >= 32 bytes; smaller runs are pool/padding scale)
        sweep = 0
        if ln >= 32:
            sweep = max(densx_sweep(data, base, s + k, min(s + ln, hi))
                        for k in (0, 1, 2))
        is_code = ent > 0 or (ln >= 32 and sweep > 0.8 * ln)
        if is_code:
            possible_code += ln
        else:
            likely_data += ln
        runs.append({"start": s, "len": ln, "entry_patterns": ent,
                     "entropy": round(entropy(chunk), 2),
                     "sweep_consumed": sweep,
                     "verdict": "possible-code" if is_code
                     else "likely-data"})
    audit[name] = {"undecided_bytes": total_und,
                   "likely_data_bytes": likely_data,
                   "possible_code_bytes": possible_code,
                   "runs": sorted(runs, key=lambda r: -r["len"])[:12]}
    # dens? pattern decomposition from the densx pass
    p = RAW / "capstone_x" / f"{name}.insns.tsv"
    if p.exists():
        for line in p.read_text().splitlines():
            if line.startswith("addr"):
                continue
            a, sz, mn, _f = line.rstrip("\n").split("\t")
            if mn == "dens?":
                a = int(a, 16)
                off = a - base
                b0, b1 = data[off], data[off + 1]
                dens_patterns[(b1 >> 4, b0 >> 4)] += 1
                dens_total += 1
    # ill investigation across both reference outputs
    for src in ("ghidra", "capstone_x"):
        p = RAW / src / f"{name}.insns.tsv"
        if not p.exists():
            continue
        for line in p.read_text().splitlines():
            if line.startswith("addr"):
                continue
            parts = line.rstrip("\n").split("\t")
            if parts[2] == "ill":
                ill_info[(name, src)] += 1
                a = int(parts[0], 16)
                off = a - base
                ill_bytes[data[off:off + 3].hex()] += 1

(TABLES / "audit.json").write_text(json.dumps(audit, indent=1))
print("dens? total:", dens_total,
      "patterns (byte1hi, byte0hi):",
      {f"{k[0]:x}/{k[1]:x}": v for k, v in
       dens_patterns.most_common(12)})
print("ill by (image,decoder):", dict(ill_info))
print("ill byte patterns:", ill_bytes.most_common(8))
for name in IMAGES:
    a = audit[name]
    print(f"{name}: undecided={a['undecided_bytes']} "
          f"likely_data={a['likely_data_bytes']} "
          f"possible_code={a['possible_code_bytes']}")
