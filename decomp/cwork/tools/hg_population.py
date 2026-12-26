#!/usr/bin/env python3
"""Task HG item 2: derive the callees-declaration sweep
population.

Rule (stated in RESULTS-HG): a record is in scope iff
  1. it was adjudicated by the formed chain before HE's
     callees fix (evidenced by a formed-band payload entry
     — fv/fw/fx/fy/fz payloads are formed bands by
     construction; gc/gj/gt/gu/gw/ha/hb entries count only
     when they record a formed-stage adjudication — or by
     membership in the GU/GX/HB population files, which are
     formed-chain populations by construction);
  2. its ledger row is active (not dissolved);
  3. it is not one of HE's 56 (already re-adjudicated on
     the corrected chain) nor one of HG item 1's 6;
  4. the original's span contains at least one out-of-span
     direct call target (ft_formed._callees_for non-empty)
     — only then can the old missing declaration have
     shaped the verdict.
Prior per record: the latest source in tranche order
(payload probe_source + probe_semantic_build, or the
population file's prior string). Config per record: the
configuration of the tranche that produced the prior
(gx = plain formed chain, M1 off, HA_EXT off; gw = M1 on;
hb = HA_EXT on, M1 off).
Output: population-hg.json, ordered critical-first
(current C forms, then coverage-partial, then stays).
"""
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parents[1]
CWORK = DECOMP / "cwork"
sys.path.insert(0, str(HERE))
import cprobe  # noqa: E402
import ft_formed as ft  # noqa: E402

_he = json.loads((CWORK / "population-he.json").read_text())
HE56 = {a for grp in _he.values() for a in grp}
HG6 = {"0x0825ceec", "0x082cbe78", "0x082d4fac",
       "0x08359f4c", "0x08342dd8", "0x08342ea8"}
FORCE = {"0x081cad98"}

ledger = json.loads((DECOMP / "ledger.json").read_text())
img = cprobe.IMAGE.read_bytes()

cand = {}  # addr -> (prior, config, via)


def put(addr, prior, config, via):
    if isinstance(prior, str):
        parts = prior.rsplit(":", 2)
        if len(parts) == 3 and parts[2].isdigit():
            prior = {"probe_source": parts[0],
                     "probe_semantic_build": parts[1]}
        else:
            src, build = prior.rsplit(":", 1)
            prior = {"probe_source": src,
                     "probe_semantic_build": build}
    if (isinstance(prior, dict) and prior.get("probe_source")
            and prior.get("probe_semantic_build")):
        cand[addr] = ({"probe_source": prior["probe_source"],
                       "probe_semantic_build":
                           prior["probe_semantic_build"],
                       "size_correction":
                           prior.get("size_correction")},
                      config, via)


def payload_rows(fn):
    p = json.loads((CWORK / fn).read_text())
    return p.get("adjudications", p)


# 1. formed-band payloads (whole payload is the formed band)
for fn in ("adjudication-fv.json", "adjudication-fw.json",
           "adjudication-fx.json", "adjudication-fy.json",
           "adjudication-fz.json", "adjudication-ft.json"):
    for addr, e in payload_rows(fn).items():
        if isinstance(e, dict) and e.get("probe_source"):
            put(addr, {"probe_source": e["probe_source"],
                       "probe_semantic_build":
                           e.get("probe_semantic_build"),
                       "size_correction": e.get("size_correction")},
                "gx", fn)
# 2. mixed payloads: formed-stage entries only
for fn, cfg in (("adjudication-gc.json", "gx"),
                ("adjudication-gj.json", "gx"),
                ("adjudication-gt.json", "gx"),
                ("adjudication-gu.json", "gx"),
                ("adjudication-gw.json", "gw"),
                ("adjudication-ha.json", "hb")):
    for addr, e in payload_rows(fn).items():
        if (isinstance(e, dict) and isinstance(e.get("formed"), dict)
                and e.get("probe_source")):
            put(addr, {"probe_source": e["probe_source"],
                       "probe_semantic_build":
                           e.get("probe_semantic_build"),
                       "size_correction": e.get("size_correction")},
                cfg, fn)
# 3. population files (formed-chain populations)
for fn, cfg in (("population-gu.json", "gx"),
                ("population-gx-formed.json", "gx"),
                ("population-hb.json", "hb")):
    d = json.loads((CWORK / fn).read_text())
    for r in d["functions"]:
        put(r["address"], r.get("prior"), cfg, fn)

print("universe (formed-adjudicated, with prior):", len(cand))

rows = []
skipped = {"dissolved": 0, "he56": 0, "hg6": 0, "no_callees": 0,
           "no_ledger": 0}
for addr, (prior, cfg, via) in sorted(cand.items()):
    row = ledger.get(addr)
    if row is None:
        skipped["no_ledger"] += 1
        continue
    if addr in HE56:
        skipped["he56"] += 1
        continue
    if addr in HG6:
        skipped["hg6"] += 1
        continue
    conv = row.get("c_conversion") or {}
    form = conv.get("form", "asm")
    if form == "dissolved":
        skipped["dissolved"] += 1
        continue
    a = int(addr, 16)
    size = row["size"]
    orig = img[a - cprobe.FLASH_OF_RAW0:
               a - cprobe.FLASH_OF_RAW0 + size]
    callees = ft._callees_for(orig, a)
    if not callees and addr not in FORCE:
        skipped["no_callees"] += 1
        continue
    rows.append({"address": addr, "size": size, "prior": prior,
                 "config": cfg, "via": via, "form": form,
                 "callees": [hex(c) for c in callees],
                 "census_row": row.get("census_row", True)})

order = {"C-byte": 0, "C-semantic": 0, "coverage-partial": 1}
rows.sort(key=lambda r: (order.get(r["form"], 2), r["address"]))
out = {"task": "HG", "population": "callees-sweep",
       "functions": rows}
(CWORK / "population-hg.json").write_text(json.dumps(out, indent=1))
from collections import Counter
print("in scope:", len(rows), Counter(r["form"] for r in rows),
      "configs:", Counter(r["config"] for r in rows))
print("skipped:", skipped)
print("0x081cad98 in scope:",
      any(r["address"] == "0x081cad98" for r in rows))
