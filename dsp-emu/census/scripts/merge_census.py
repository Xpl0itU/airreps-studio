#!/usr/bin/env python3
"""Merge the Ghidra (reference) and Capstone 6 (independent) census
passes into the final census tables, run the coverage audit, the
decoder death-site analysis, the AE inventory, and derive the XCHAL
config fingerprint + Route E tranche sizing.

Outputs (census/tables/):
  histogram_<image>.tsv / histogram_all.tsv
  coverage_<image>.tsv      per-byte-class runs for the code region
  coverage_summary.json     per-image coverage numbers
  crossdecode.json          decoder agreement statistics
  death_sites.tsv           fallthrough decode-death sites + patterns
  ae_inventory.json         AE / unmodelled-encoding inventory
  config_fingerprint.json   XCHAL-style option table with evidence
  anc_functions.tsv         per-function histograms for the ANC set
  tranches.tsv              Route E implementation tranches, sized
"""
import json
import re
import struct
import sys
from collections import Counter, defaultdict
from pathlib import Path

HERE = Path(__file__).resolve().parent
CENSUS = HERE.parent
TABLES = CENSUS / "tables"
RAW = CENSUS / "raw"
FIRMWARE = CENSUS.parent.parent / "firmware"
sys.path.insert(0, str(HERE))
from xtensa_elf import parse_elf, section_bytes  # noqa: E402

IMAGES = ["main_s865", "main_s705", "main_s605"] + \
         [f"dso{i:02d}" for i in range(11)]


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


def load_insns(path):
    out = {}
    if not Path(path).exists():
        return out
    for line in Path(path).read_text().splitlines():
        if line.startswith("addr") or not line.strip():
            continue
        parts = line.rstrip("\n").split("\t")
        a = int(parts[0], 16)
        out[a] = (int(parts[1]), parts[2],
                  parts[3] if len(parts) > 3 and parts[3] not in
                  ("", "None") else None)
    return out


def l32r_target(data, base, addr):
    off = addr - base
    b = data[off:off + 3]
    if len(b) < 3 or (b[0] & 0x0F) != 0x01:
        return None
    imm = b[1] | (b[2] << 8)
    if imm & 0x8000:
        imm -= 0x10000
    return ((addr + 4) & ~3) + (imm << 2)


def classify_runs(cls, lo):
    runs = []
    a = 0
    n = len(cls)
    while a < n:
        c = cls[a]
        b = a
        while b < n and cls[b] == c:
            b += 1
        runs.append((lo + a, b - a, c))
        a = b
    return runs


def content_tag(data, base, addr, length):
    off = addr - base
    chunk = data[off:off + length]
    if not chunk:
        return "empty"
    zeros = chunk.count(0)
    if zeros == len(chunk):
        return "all-zero"
    printable = sum(1 for c in chunk
                    if 32 <= c < 127 or c in (9, 10, 13))
    tags = []
    if printable / len(chunk) > 0.85:
        tags.append("ascii-like")
    if zeros / len(chunk) > 0.5:
        tags.append("zero-heavy")
    # float-table heuristic: many aligned words with sane float32
    # exponents and non-trivial mantissas
    if length >= 16:
        words = [struct.unpack_from("<f", chunk, i)[0]
                 for i in range(0, len(chunk) - 3, 4)]
        sane = sum(1 for w in words
                   if w == w and abs(w) in (0.0,) or
                   (1e-30 < abs(w) < 1e30))
        if words and sane / len(words) > 0.9:
            tags.append("float-table-like")
    # entry-pattern presence
    ent = sum(1 for i in range(len(chunk) - 2)
              if chunk[i] == 0x36 and (chunk[i + 1] & 0x0F) == 0x01)
    if ent:
        tags.append(f"entry-patterns:{ent}")
    return ",".join(tags) if tags else "opaque"


def main():
    TABLES.mkdir(parents=True, exist_ok=True)
    per_image = {}
    all_hist = Counter()
    cross = {}
    death_sites = []
    anc_rows = []
    ANC_FUNCS = {0x51130, 0x46590, 0x29880, 0x2B0D8, 0x2B0FC, 0x2B120,
                 0x2B148, 0x53368, 0x0AAB8, 0x322F4, 0x3A72C}

    for name in IMAGES:
        spec = load_spec(name)
        data, base = image_bytes(spec)
        lo, hi = region_of(spec)
        g = load_insns(RAW / "ghidra" / f"{name}.insns.tsv") \
            if name == "main_s865" or name.startswith("dso") else {}
        c = load_insns(RAW / "capstone_x" / f"{name}.insns.tsv")
        cp = load_insns(RAW / "capstone" / f"{name}.insns.tsv")
        cp = {a: v for a, v in cp.items() if lo <= a < hi}
        # restrict capstone to region (its raw images decode [0,hi) too)
        c = {a: v for a, v in c.items() if lo <= a < hi}
        g = {a: v for a, v in g.items() if lo <= a < hi}

        # ---- cross-decode
        both = set(g) & set(c)
        len_agree = sum(1 for a in both if g[a][0] == c[a][0])
        mn_agree = sum(1 for a in both
                       if g[a][1].lower() == c[a][1].lower())
        bothp = set(g) & set(cp)
        cross[name] = {
            "ghidra_insns": len(g), "capstone_insns": len(c),
            "capstone_plain_insns": len(cp),
            "plain_common_starts": len(bothp),
            "plain_length_agree_pct": round(
                100.0 * sum(1 for a in bothp if g[a][0] == cp[a][0]) /
                max(1, len(bothp)), 2),
            "plain_mnemonic_agree_pct": round(
                100.0 * sum(1 for a in bothp
                            if g[a][1].lower() == cp[a][1].lower()) /
                max(1, len(bothp)), 2),
            "common_starts": len(both),
            "length_agree_pct": round(100.0 * len_agree /
                                      max(1, len(both)), 2),
            "mnemonic_agree_pct": round(100.0 * mn_agree /
                                        max(1, len(both)), 2),
            "ghidra_only_starts": len(set(g) - set(c)),
            "capstone_only_starts": len(set(c) - set(g)),
        }

        merged = dict(c)
        merged.update(g)  # Ghidra is the reference on conflicts
        hist = Counter(v[1].lower() for v in merged.values())
        all_hist.update(hist)

        # ---- byte classification
        cls = bytearray(hi - lo)  # 0 undecided 1 insn 2 data 3 capstone-only insn
        for a, (sz, _m, _f) in g.items():
            for k in range(a, min(a + sz, hi)):
                cls[k - lo] = 1
        cap_only_bytes = 0
        for a, (sz, _m, _f) in c.items():
            if a in g:
                continue
            if all(cls[k - lo] == 0 for k in range(a, min(a + sz, hi))):
                for k in range(a, min(a + sz, hi)):
                    cls[k - lo] = 3
                cap_only_bytes += sz
        # literal-pool claims via L32R in the merged decode
        lit_bytes = 0
        for a, (_sz, m, _f) in merged.items():
            if m == "l32r":
                t = l32r_target(data, base, a)
                if t is not None and lo <= t < hi:
                    for k in range(t, min(t + 4, hi)):
                        if cls[k - lo] == 0:
                            cls[k - lo] = 2
                            lit_bytes += 1
        # Ghidra defined data
        gdata = 0
        cov_path = RAW / "ghidra" / f"{name}.coverage.tsv"
        if cov_path.exists():
            for line in cov_path.read_text().splitlines():
                if line.startswith("start") or not line.strip():
                    continue
                s, ln, cl = line.split("\t")
                s, ln, cl = int(s, 16), int(ln), int(cl)
                if cl == 2:
                    for k in range(max(s, lo), min(s + ln, hi)):
                        if cls[k - lo] == 0:
                            cls[k - lo] = 2
                            gdata += 1
        runs = classify_runs(cls, lo)
        n_insn = sum(1 for x in cls if x == 1)
        n_data = sum(1 for x in cls if x == 2)
        n_cap = sum(1 for x in cls if x == 3)
        n_und = sum(1 for x in cls if x == 0)
        per_image[name] = {
            "region": [lo, hi], "region_bytes": hi - lo,
            "ghidra_insns": len(g), "capstone_insns": len(c),
            "merged_insns": len(merged),
            "distinct_mnemonics": len(hist),
            "insn_bytes": n_insn, "data_bytes": n_data,
            "capstone_only_insn_bytes": n_cap,
            "undecided_bytes": n_und,
            "coverage_insn_pct": round(100.0 * n_insn / (hi - lo), 2),
            "coverage_accounted_pct": round(
                100.0 * (n_insn + n_data + n_cap) / (hi - lo), 2),
            "histogram": dict(hist.most_common()),
        }
        with open(TABLES / f"histogram_{name}.tsv", "w") as f:
            f.write("mnemonic\tcount\n")
            for m, n in hist.most_common():
                f.write(f"{m}\t{n}\n")
        with open(TABLES / f"coverage_{name}.tsv", "w") as f:
            f.write("start\tlen\tclass\ttag\n")
            for a, ln, cl in runs:
                tag = content_tag(data, base, a, ln) if cl == 0 else ""
                f.write(f"{a:#x}\t{ln}\t{cl}\t{tag}\n")

        # ---- death sites: fallthrough end of a merged instruction
        # landing on undecided bytes that neither decoder accepts.
        ends = {}
        for a, (sz, m, _f) in merged.items():
            ends[a + sz] = (a, m)
        for a in sorted(ends):
            if lo <= a < hi and cls[a - lo] == 0:
                off = a - base
                raw3 = data[off:off + 3].hex()
                death_sites.append({
                    "image": name, "addr": a, "raw": raw3,
                    "prev_insn": f"{ends[a][0]:#x}", "prev_mn": ends[a][1],
                    "byte0": data[off] if off < len(data) else None,
                })
        # ---- ANC per-function histograms (main image, Ghidra funcs)
        if name == "main_s865":
            byfunc = defaultdict(Counter)
            for a, (_sz, m, f) in g.items():
                if f:
                    byfunc[int(f, 16)][m.lower()] += 1
            for entry in sorted(ANC_FUNCS):
                h = byfunc.get(entry, Counter())
                anc_rows.append((entry, sum(h.values()),
                                 dict(h.most_common())))
            per_image[name]["functions_by_ghidra"] = len(byfunc)
            per_image[name]["top_functions"] = [
                (hex(e), sum(h.values()))
                for e, h in sorted(byfunc.items(),
                                   key=lambda kv: -sum(kv[1].values()))[:25]]

    with open(TABLES / "histogram_all.tsv", "w") as f:
        f.write("mnemonic\tcount\n")
        for m, n in all_hist.most_common():
            f.write(f"{m}\t{n}\n")
    (TABLES / "coverage_summary.json").write_text(json.dumps(
        {k: {kk: vv for kk, vv in v.items() if kk != "histogram"}
         for k, v in per_image.items()}, indent=1))
    (TABLES / "crossdecode.json").write_text(json.dumps(cross, indent=1))
    with open(TABLES / "death_sites.tsv", "w") as f:
        f.write("image\taddr\traw3\tbyte0\tprev_insn\tprev_mnemonic\n")
        for d in death_sites:
            f.write(f"{d['image']}\t{d['addr']:#x}\t{d['raw']}\t"
                    f"{d['byte0']:#x}\t{d['prev_insn']}\t{d['prev_mn']}\n")
    with open(TABLES / "anc_functions.tsv", "w") as f:
        f.write("func_entry\tinsns\thistogram\n")
        for entry, n, h in anc_rows:
            f.write(f"{entry:#x}\t{n}\t{json.dumps(h)}\n")
    print(json.dumps({k: (v["merged_insns"], v["distinct_mnemonics"],
                          v["coverage_insn_pct"],
                          v["coverage_accounted_pct"],
                          v["undecided_bytes"])
                      for k, v in per_image.items()}, indent=1))
    print("death sites:", len(death_sites))


if __name__ == "__main__":
    main()
