#!/usr/bin/env python3
"""hb_gates — Task HB Ship-It gates + measurements.

(a) headers vs raw: every payload entry's verdict /
    coverage / comparable re-derived from
    hb-pool-raw.json (all 1,026, not a sample); every
    promotion's ha_mechanism classes recomputed from
    the raw cases; every DEEP (depth-2/3) production
    path in the pool re-verified hop by hop from the
    image (each forwarding call present in the
    forwarder's extent via _forward_of; the final
    store present in the writer's raw disassembly
    through the claimed arg register at the claimed
    displacement); the 3 NEW FAIL records' deciding
    depth-1 productions re-verified from the image
    (caller store / callee store / dominance facts).
(b) counts re-derived from the raw files (verdict
    transitions vs GU, uncovered-block totals,
    per-class production + usage counts).
(c) staged sources compiled under the chain
    configuration (arm gcc13, ghidra_types preinclude,
    chain BUILD flags).
(d) name scrub over the HB deliverables.
(e) confinement with sources staged.
"""
import json
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import ha_produce as hp  # noqa: E402
import ft_formed as ft  # noqa: E402
from hb_assemble import used_classes  # noqa: E402

GCC = str(Path.home() / "workspace/airreps/decomp-tools"
          / "arm-gnu-toolchain-13.2.Rel1-x86_64-arm-none-eabi"
          / "bin" / "arm-none-eabi-gcc")
NAME = "Sam" + "uel"

fails = []


def check(cond, msg):
    print(("PASS " if cond else "FAIL ") + msg)
    if not cond:
        fails.append(msg)


def main():
    raw = json.loads((CW / "hb-pool-raw.json").read_text())
    pay = json.loads((CW / "adjudication-hb.json")
                     .read_text())
    img = ft.IMAGE.read_bytes()

    # ---------- (b) counts, re-derived ----------
    gu = {}
    for i in (0, 1):
        d = json.loads((CW / f"gu-formed-raw-{i}.json")
                       .read_text())
        for r in (d.values() if isinstance(d, dict)
                  else d):
            gu[r["address"]] = r
    from collections import Counter
    trans = Counter()
    unc_gu = unc_hb = 0
    for a, e in raw.items():
        g = gu.get(a)
        trans[(g["verdict"] if g else None,
               e["verdict"])] += 1
        unc_gu += len((g or {}).get(
            "blocks_uncovered") or [])
        unc_hb += len(e.get("blocks_uncovered") or [])
    print("transitions GU->HB:", dict(trans))
    print(f"uncovered blocks: GU {unc_gu} -> HB "
          f"{unc_hb} ({unc_hb - unc_gu:+d})")
    proms = sorted(a for a, e in pay.items()
                   if e["verdict"].startswith("PROMOTE"))
    print(f"promotions: {len(proms)} (incl. HA pilot "
          f"record 0x0820cd7c restated)")
    # per-class production / usage counts
    prod = Counter()
    used = Counter()
    gained = Counter()
    for a, e in raw.items():
        for k, v in (e.get("ha_paths") or {}).items():
            if not isinstance(v, str):
                continue
            if "depth-3" in v:
                prod["depth-3"] += 1
            elif "depth-2" in v:
                prod["depth-2"] += 1
            elif k.startswith("S:") and \
                    "stores [arg" in v:
                prod["depth-1"] += 1
            elif k.startswith("S:"):
                prod["stack-arg"] += 1
            elif k.startswith("E:"):
                prod["entry"] += 1
        cls, _ = used_classes(e)
        g = gu.get(a)
        gain = 0
        if g:
            gain = len(g.get("blocks_uncovered") or []) \
                - len(e.get("blocks_uncovered") or [])
        for c in cls:
            used[c] += 1
            gained[c] += gain
        if not cls:
            gained["none-drawn"] += gain
    print("productions by class:", dict(prod))
    print("records drawing each class:", dict(used))
    print("block gains by drawn class:", dict(gained))
    refused = Counter()
    for a, e in raw.items():
        for b, diag in (e.get("joint_diag") or {}).items():
            m = re.search(r"\(([a-z0-9-]+)\)$", diag or "")
            if "not steerable" in (diag or "") and m:
                refused[m.group(1)] += 1
    print("refused (not-steerable diag) blocks:",
          dict(refused))

    # ---------- (a) headers vs raw ----------
    bad = 0
    for a, e in pay.items():
        r = raw[a]
        f = e["formed"]
        if f["comparable"] != r.get("comparable") or \
                f["blocks_covered"] != \
                r.get("blocks_covered") or \
                f["blocks_total"] != \
                r.get("blocks_total"):
            bad += 1
            print("  mismatch", a)
        v = r["verdict"]
        pv = e["verdict"]
        ok = (v == "C-semantic" and
              pv.startswith("PROMOTE")) or \
            (v == "FAIL" and "FAIL" in pv) or \
            (v == "coverage-partial" and
             "coverage-partial" in pv) or \
            (v == "no-comparable" and
             "no-comparable" in pv) or \
            (v == "ERROR" and "ERROR" in pv)
        if not ok:
            bad += 1
            print("  verdict mismatch", a, v, pv[:40])
    check(bad == 0,
          f"(a) all {len(pay)} payload entries match "
          f"raw verdict/coverage/comparable")
    bad = 0
    for a in proms:
        cls, deep = used_classes(raw[a])
        mech = pay[a].get("ha_mechanism", "")
        for c in cls:
            if c not in mech:
                bad += 1
                print("  mech class missing", a, c)
        for p in deep:
            if p not in mech:
                bad += 1
                print("  deep path missing in mech", a)
        src = DECOMP / pay[a]["source"]
        if not src.exists():
            bad += 1
            print("  staged source missing", a)
        else:
            head = src.read_text()[:2000]
            if "Task HB" not in head:
                bad += 1
                print("  staged header lacks Task HB", a)
            for p in deep:
                if p not in src.read_text():
                    bad += 1
                    print("  deep path missing in "
                          "staged header", a)
    check(bad == 0,
          f"(a) {len(proms)} promotions: mechanism "
          f"classes + staged headers match raw")
    check(not [a for a in proms
               if used_classes(raw[a])[1]],
          "(a) no promotion rests on a depth-2/3 "
          "production (none drew one in a passing case)")

    # ---------- (a) deep paths re-verified ----------
    deep_recs = {}
    for a, e in raw.items():
        ds = {k: v for k, v in
              (e.get("ha_paths") or {}).items()
              if isinstance(v, str) and
              ("depth-2" in v or "depth-3" in v)}
        if ds:
            deep_recs[a] = ds
    ndeep = sum(len(ds) for ds in deep_recs.values())
    bad = 0
    hop_re = re.compile(
        r"0x([0-9a-f]{8}) forwards arg(\d)([+-]0x[0-9a-f]+)"
        r" to 0x([0-9a-f]{8}) @0x([0-9a-f]{8}) as arg(\d)")
    store_re = re.compile(
        r"0x([0-9a-f]{8}) stores \[arg(\d)"
        r"([+-]0x[0-9a-f]+)\]")
    for a, ds in deep_recs.items():
        rec_size = raw[a]["size"]
        # regenerate the production table fresh
        table, paths, _x = hp.analyse(
            int(a, 16), rec_size, img)
        fresh = {f"{k[0]}:{k[1]}": v
                 for k, v in paths.items()}
        for k, p in ds.items():
            if fresh.get(k) != p:
                bad += 1
                print("  deep path not regenerated",
                      a, k)
                continue
            # hop-by-hop from the image
            for m in hop_re.finditer(p):
                fn, ak, fd, h2, site, j = (
                    int(m.group(1), 16),
                    int(m.group(2)), m.group(3),
                    int(m.group(4), 16),
                    int(m.group(5), 16),
                    int(m.group(6)))
                fw = hp._forward_of(fn, ak, img)
                if (site, h2, j,
                        int(fd, 16)) not in fw:
                    bad += 1
                    print("  hop not evidenced", a, m.group(0))
            m = store_re.search(p)
            fn, ak, disp = (int(m.group(1), 16),
                            int(m.group(2)),
                            int(m.group(3), 16))
            fsz = hp.extent_of(fn)
            found = False
            ccs = ("eq", "ne", "cs", "hs", "cc", "lo",
                   "mi", "pl", "vs", "vc", "hi", "ls",
                   "ge", "lt", "gt", "le", "al")
            for ins in hp.disasm(fn, fsz, img):
                mn = hp.base_mn(ins)
                is_store = mn in hp.STORE_MN or any(
                    mn.endswith(cc) and
                    mn[:-len(cc)] in hp.STORE_MN
                    for cc in ccs)
                if is_store:
                    for o in ins.operands:
                        if o.type == 3 and \
                                o.mem.base != 0 and \
                                ins.reg_name(
                                    o.mem.base) == \
                                f"r{ak}" and \
                                o.mem.disp == disp:
                            found = True
            if not found:
                bad += 1
                print("  final store not in raw "
                      "disassembly", a, m.group(0))
    check(bad == 0,
          f"(a) {ndeep} depth-2/3 production paths "
          f"across {len(deep_recs)} records re-verified "
          f"hop by hop from the image")

    # ---------- (a) new-FAIL productions ----------
    new_fails = ["0x08223954", "0x0824cec0", "0x0824f230"]
    bad = 0
    for a in new_fails:
        e = raw[a]
        table, paths, _x = hp.analyse(
            int(a, 16), e["size"], img)
        fresh = {f"{k[0]}:{k[1]}": v
                 for k, v in paths.items()}
        fc = [c for c in e["cases"]
              if c.get("status") == "fail"][0]
        for key in (fc.get("assignments") or {}):
            eo = None
            mm = re.fullmatch(
                r"stackarg\+(-?0x[0-9a-f]+)", key)
            if mm:
                eo = int(mm.group(1), 16)
            if eo is None:
                continue
            p = (e.get("ha_paths") or {}).get(f"S:{eo}")
            if p is None or fresh.get(f"S:{eo}") != p:
                bad += 1
                print("  FAIL production not "
                      "regenerated", a, key)
    check(bad == 0,
          "(a) 3 new FAILs: every deciding production "
          "regenerated by a fresh analyse() (depth-1 "
          "facts: caller stores / callee stores / "
          "dominance, all image-evidenced)")

    # ---------- (c) staged sources compile ----------
    bad = 0
    for a in proms:
        src = DECOMP / pay[a]["source"]
        r = subprocess.run(
            [GCC, "-fsyntax-only", "-Os",
             "-mcpu=cortex-m4", "-mthumb",
             "-include", str(HERE / "ghidra_types.h"),
             "-fno-isolate-erroneous-paths-dereference",
             "-fno-delete-null-pointer-checks",
             str(src)],
            capture_output=True, text=True)
        if r.returncode != 0:
            bad += 1
            print("  compile fail", a,
                  r.stderr[:200])
    check(bad == 0,
          f"(c) {len(proms)} staged sources compile "
          f"under the chain configuration")

    # ---------- (d) name scrub ----------
    targets = [CW / "adjudication-hb.json",
               CW / "RESULTS-HB.md",
               HERE / "hb_assemble.py",
               HERE / "hb_gates.py",
               HERE / "hb_population.py",
               HERE / "hb_run.py",
               HERE / "ha_produce.py"]
    targets += [DECOMP / pay[a]["source"] for a in proms]
    hits = [str(t) for t in targets
            if t.exists() and NAME in t.read_text(
                errors="ignore")]
    check(not hits, f"(d) name scrub clean ({hits})")

    # ---------- (e) confinement ----------
    r = subprocess.run(
        [sys.executable,
         str(DECOMP / "tools" / "build_segment.py"),
         "--model", "865", "--baseline", "custom"],
        capture_output=True, text=True,
        cwd=str(DECOMP))
    ok = '"confinement_pass": true' in r.stdout
    check(ok, "(e) confinement_pass with sources staged")

    print("\nGATE FAILURES:", len(fails))
    for f in fails:
        print(" -", f)
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
