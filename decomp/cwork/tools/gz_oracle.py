#!/usr/bin/env python3
"""gz_oracle — Task GZ phase 1: the stronger extent oracle.

GY's parent test failed because it only tried census and
Ghidra heads, capped closure at the next rooted head or
16,384 B, and had no code-vs-data discrimination (gen_band
descent "closes" over string tables). This oracle fuses
independent extent evidence segment-wide:

  roots (tiered votes): known/vector entries (T0), Ghidra
  entries (T1), ledger call-graph membership — caller_count
  or called-by (T2), address-taken targets (aligned word ==
  addr|1 anywhere in the segment) corroborated by a
  prologue or >=2 references (T3), and prologue-scan starts
  in bytes no earlier closure covered (T4).
  closure: gen_band.Func reachable set over a 64 KiB
  window with NO next-root cap; the extent is the reachable
  end. Returns present, instruction count, external calls,
  crossed roots and an ASCII-density data-suspect score
  are recorded per root — a closure over a string table
  scores as data, not code.
  proven spans: declared size corrections in the tranche
  payloads, GC adjudicated spans, and ledger sizes of
  C-form rows whose proofs ran at their own span. Proven
  spans OVERRIDE the oracle extent in the map (proven
  wins); the calibration section compares the pre-override
  oracle against every proven span and classes every
  disagreement.

Outputs: extent-oracle-gz.json (the map + summaries) and
calibration-gz.json (per-proven-row comparisons).
Run with the decomp-tools venv python.
"""
import glob
import json
import struct
import sys
from collections import Counter, defaultdict
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import gen_band  # noqa: E402

CW = DECOMP / "cwork"
APP_LO, APP_HI = 0x081CA000, 0x081CA000 + 0x19D000
REGION = (0x08313424, 0x083394E0)
WINDOW = 0x10000

IMG = gen_band.IMAGE.read_bytes()
FL = gen_band.FLASH_OF_RAW0
gen_band.img_bytes = lambda a, n: IMG[a - FL:a - FL + n]  # noqa: E731
gen_band.pool_word = lambda a: struct.unpack(  # noqa: E731
    "<I", IMG[a - FL:a - FL + 4])[0]


def hx(a):
    return f"0x{a:08x}"


def main():
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, \
        CS_MODE_MCLASS
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True

    led = json.loads((DECOMP / "ledger.json").read_text())
    cen = {f["address"]: f
           for f in json.loads((DECOMP / "census-s865.json")
                               .read_text())["functions"]}
    gh = json.loads(Path("/home/hatch/workspace/airreps/"
                         "ghidra-pilot/gc-ghidra-bodies.json")
                    .read_text())
    gh_bodies = {b["entry"]: b for b in gh
                 if APP_LO <= b["entry"] < APP_HI
                 and not b["external"]}

    # ---------------- proven spans --------------------------------
    proven = {}          # addr -> (span, source)
    for f in sorted(glob.glob(str(CW / "adjudication-*.json"))):
        try:
            d = json.loads(Path(f).read_text())
        except Exception:
            continue
        rows = d.get("adjudications", d) if isinstance(d, dict) \
            else {}
        if not isinstance(rows, dict):
            continue
        for a_s, e in rows.items():
            if not isinstance(e, dict):
                continue
            sc = e.get("size_correction")
            if sc and sc.get("adjudicated_span") and \
                    str(e.get("verdict", "")).startswith("PROMOTE"):
                proven[int(a_s, 16)] = (sc["adjudicated_span"],
                                        Path(f).name)
    ext_gc = json.loads((CW / "extent-gc.json").read_text())
    for sec in ("units", "rows"):
        for a_s, rec in ext_gc[sec].items():
            a = int(a_s, 16)
            cc = (led.get(a_s) or {}).get("c_conversion") or {}
            if rec.get("adjudicated_span") and \
                    str(cc.get("form", "")).startswith("C-"):
                proven.setdefault(a, (rec["adjudicated_span"],
                                      "extent-gc"))
    UNITISH = ("unit", "enclosing", "part of", "fragment")
    for a_s, r in led.items():
        cc = r.get("c_conversion") or {}
        if not str(cc.get("form", "")).startswith("C-"):
            continue
        a = int(a_s, 16)
        if a in proven:
            continue
        proof = str(cc.get("proof", "")).lower()
        if any(w in proof for w in UNITISH):
            continue
        proven[a] = (r["size"], "ledger-size")
    print("proven spans:", len(proven), flush=True)

    # ---------------- root votes ----------------------------------
    called = set()
    for r in led.values():
        called.update(r.get("calls") or [])
    # address-taken references: aligned words == addr|1
    refs = Counter()
    app = IMG[APP_LO - FL:APP_HI - FL]
    for off in range(0, len(app) - 4, 4):
        v = struct.unpack_from("<I", app, off)[0]
        if v & 1 and APP_LO <= (v & ~1) < APP_HI:
            refs[v & ~1] += 1

    def prologue_lr(a):
        blob = IMG[a - FL:a - FL + 16]
        for ins in md.disasm(blob, a, count=1):
            reads = set()
            for op in ins.operands:
                if op.type == 1 and (op.access & 1):
                    reads.add(ins.reg_name(op.reg))
            return ins.mnemonic in ("push", "stmdb") \
                and "lr" in reads
        return False

    votes = defaultdict(list)
    tier = {}
    def add_root(a, t, vote):
        if not (APP_LO <= a < APP_HI):
            return
        votes[a].append(vote)
        if a not in tier or t < tier[a]:
            tier[a] = t
    for a, name in gen_band.__dict__.get("KNOWN", {}).items() \
            if False else []:
        pass
    for a in (0x081CA000, 0x081CA180, 0x081CA190, 0x08261ABC,
              0x08266268, 0x08266298, 0x081E64C0, 0x081F7E14):
        add_root(a, 0, "known")
    # vector-table translated entries (census evidence)
    for a, f in cen.items():
        if "vector_table" in f.get("evidence", []):
            add_root(a, 0, "vector")
    for e in gh_bodies:
        add_root(e, 1, "ghidra-entry")
    for a_s, r in led.items():
        a = int(a_s, 16)
        if r.get("caller_count"):
            add_root(a, 2, "ledger-callers")
        if a in called:
            add_root(a, 2, "ledger-called")
    for a, n in refs.items():
        if n >= 2:
            add_root(a, 3, f"addr-taken x{n}")
        elif prologue_lr(a):
            add_root(a, 3, "addr-taken x1 + prologue")
    # every census entry is itself a vote (GY's rooted test
    # excluded uncalled census rows; a clean closure with a
    # return is a plausible parent regardless of callers)
    for a in cen:
        add_root(a, 3, "census-entry")
    print("roots T0-T3:", len(tier), Counter(tier.values()),
          flush=True)

    # ---------------- closure -------------------------------------
    roots_sorted = sorted(tier)
    def closure(a):
        size = min(WINDOW, APP_HI - a)
        try:
            fn = gen_band.Func(a, size, md)
        except Exception as e:
            return {"error": f"{type(e).__name__}: {e}"}
        end = max(x + i.size for x, i in fn.insns.items())
        rets = 0
        for i in fn.insns.values():
            if i.mnemonic in ("bx",) and \
                    i.op_str.strip() == "lr":
                rets += 1
            elif i.mnemonic.replace(".w", "") == "pop" and \
                    "pc" in i.op_str:
                rets += 1
            elif i.mnemonic == "mov" and \
                    i.op_str.replace(" ", "") == "pc,lr":
                rets += 1
        blob = IMG[a - FL:end - FL]
        asc = sum(1 for b in blob
                  if 0x20 <= b <= 0x7E or b in (0, 9, 10, 13))
        return {"span": end - a, "end": end, "insns": len(fn.insns),
                "returns": rets,
                "ext_calls": sorted(fn.ext_calls),
                "ascii_frac": round(asc / max(len(blob), 1), 3),
                "open": end >= a + size}

    extents = {}
    for n, a in enumerate(roots_sorted):
        c = closure(a)
        rec = {"entry": hx(a), "tier": tier[a],
               "votes": sorted(set(votes[a])),
               "in_region": REGION[0] <= a < REGION[1],
               "census_row": hx(a) in led,
               "ghidra_body_bytes":
                   (sum(hi - lo + 1 for lo, hi
                        in gh_bodies[a]["ranges"])
                    if a in gh_bodies else None)}
        rec.update(c)
        if "span" in c:
            inside = [x for x in roots_sorted
                      if a < x < c["end"]]
            rec["crosses_roots"] = len(inside)
            ds = c["ascii_frac"] >= 0.55 and c["span"] >= 32
            rec["data_suspect"] = ds
            if a in proven:
                rec["confidence"] = "proven"
            elif ds:
                rec["confidence"] = "data-suspect"
            elif tier[a] <= 2 and c["returns"] >= 1 \
                    and not c["open"]:
                rec["confidence"] = "strong"
            elif tier[a] == 3 and c["returns"] >= 1 \
                    and not c["open"]:
                rec["confidence"] = "moderate"
            else:
                rec["confidence"] = "weak"
            rec["oracle_span"] = c["span"]
            if a in proven:
                rec["span"] = proven[a][0]
                rec["proven_source"] = proven[a][1]
        else:
            rec["confidence"] = "error"
        extents[hx(a)] = rec
        if n % 2000 == 0:
            print(f"closure {n}/{len(roots_sorted)}", flush=True)

    # T4: prologue-scan starts in bytes no T0-T3 closure covers
    covered = bytearray(APP_HI - APP_LO)
    for rec in extents.values():
        if "span" in rec and rec["confidence"] != "data-suspect":
            a = int(rec["entry"], 16)
            for x in range(a - APP_LO,
                           a - APP_LO + rec["oracle_span"]):
                covered[x] = 1
    t4 = 0
    for off in range(0, len(app) - 4, 2):
        a = APP_LO + off
        if covered[off] or a in tier:
            continue
        hw = struct.unpack_from("<H", app, off)[0]
        hw2 = struct.unpack_from("<I", app, off)[0]
        if 0xB500 <= hw <= 0xB5FF or \
                hw2 & 0xFFFFFE00 == 0xE92D4000:
            tier[a] = 4
            votes[a].append("prologue-scan")
            c = closure(a)
            rec = {"entry": hx(a), "tier": 4,
                   "votes": ["prologue-scan"],
                   "in_region": REGION[0] <= a < REGION[1],
                   "census_row": hx(a) in led,
                   "ghidra_body_bytes": None}
            rec.update(c)
            if "span" in c:
                rec["crosses_roots"] = 0
                rec["data_suspect"] = c["ascii_frac"] >= 0.55 \
                    and c["span"] >= 32
                rec["oracle_span"] = c["span"]
                rec["confidence"] = "data-suspect" \
                    if rec["data_suspect"] else "weak"
                if a in proven:
                    rec["confidence"] = "proven"
                    rec["span"] = proven[a][0]
                    rec["proven_source"] = proven[a][1]
            else:
                rec["confidence"] = "error"
            extents[hx(a)] = rec
            t4 += 1
    print("T4 prologue roots:", t4, flush=True)

    # ---------------- calibration ---------------------------------
    calib = {}
    cls_count = Counter()
    for a, (span, src) in sorted(proven.items()):
        rec = extents.get(hx(a))
        if rec is None:
            cls = "no-root"
            orc = None
        elif "oracle_span" not in rec:
            cls = "closure-error"
            orc = None
        else:
            orc = rec["oracle_span"]
            d = orc - span
            if d == 0:
                cls = "exact"
            elif abs(d) <= 8:
                cls = "within-8"
            elif d > 0:
                cls = "oracle-larger"
            else:
                cls = "oracle-smaller"
        cls_count[cls] += 1
        calib[hx(a)] = {"proven_span": span, "proven_source": src,
                        "oracle_span": orc, "class": cls,
                        "confidence": (rec or {}).get("confidence"),
                        "tier": (rec or {}).get("tier")}
    agree = cls_count["exact"] + cls_count["within-8"]
    calib_doc = {"task": "GZ", "proven_count": len(proven),
                 "classes": dict(cls_count),
                 "agreement_exact_or_8": agree,
                 "agreement_rate": round(agree / max(len(proven), 1), 4),
                 "rows": calib}
    (CW / "calibration-gz.json").write_text(
        json.dumps(calib_doc, indent=1))

    # ---------------- bogus census --------------------------------
    bogus = {"corrected": 0, "delta_hist": Counter(),
             "rows": {}}
    for a_s, r in led.items():
        a = int(a_s, 16)
        rec = extents.get(a_s)
        if not rec or "oracle_span" not in rec:
            continue
        if rec["confidence"] not in ("strong", "moderate"):
            continue
        if a in proven:
            continue
        d = rec["oracle_span"] - r["size"]
        if d != 0:
            bogus["corrected"] += 1
            bogus["delta_hist"][f"{d:+d}"] += 1
            bogus["rows"][a_s] = {"ledger_size": r["size"],
                                  "oracle_span": rec["oracle_span"],
                                  "confidence": rec["confidence"]}
    bogus["delta_hist"] = dict(bogus["delta_hist"])
    doc = {"task": "GZ", "kind": "extent-oracle",
           "method": "tiered fused roots (known/vector, Ghidra, "
                     "ledger call-graph, address-taken, "
                     "prologue-scan); gen_band reachable closure "
                     "over a 64 KiB window, no next-root cap; "
                     "proven spans override; ASCII-density "
                     "data-suspect score",
           "roots": len(extents),
           "root_tiers": dict(Counter(
               r["tier"] for r in extents.values())),
           "confidence": dict(Counter(
               r["confidence"] for r in extents.values())),
           "calibration": {"proven_count": len(proven),
                           "classes": dict(cls_count),
                           "agreement_rate":
                               calib_doc["agreement_rate"]},
           "bogus_census": {k: v for k, v in bogus.items()
                            if k != "rows"},
           "bogus_rows": bogus["rows"],
           "extents": extents}
    (CW / "extent-oracle-gz.json").write_text(
        json.dumps(doc, indent=1))
    print("calibration:", dict(cls_count),
          "agreement:", calib_doc["agreement_rate"])
    print("bogus corrected (strong/moderate, non-proven):",
          bogus["corrected"])
    print("confidence:", Counter(
        r["confidence"] for r in extents.values()))


if __name__ == "__main__":
    main()
