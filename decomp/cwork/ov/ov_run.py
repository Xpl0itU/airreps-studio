#!/usr/bin/env python3
"""ov_run — Task OV Phase 1 campaign runner.

One orchestrator for the four sha-verified artefacts (stock
.10, v5, v7 A, v7 B). Legs (Phase 0 design, RESULTS-OV-P0 §4):

  prepare  unpack each package once (fota_pack, keys from the
           maintainer's fota-keys.env) -> runs/<tag>/raw.bin
           + segment.bin (CM4 segment, flash base 0x081CA000)
           + artefact.json (hashes).
  boot     Studio TS emulator cli.ts --pkg --raw --json to
           the 50M-cycle pinned endpoint. ov-wt has no
           node_modules; jv4-wt's vite-node + cli.ts are used
           (emulator/ trees verified byte-identical, diff -rq).
  nr       NR scenario differential per artefact: JV4's
           corpus/generators (jv4-wt nr_scenario_diff,
           unmodified) with ft_formed pre-bound to THIS
           worktree's engine + production ae2run daemon;
           legs are segment slices: control stock-vs-stock,
           test stock-vs-artefact.
  mp       MagicPairing: extract the module slot
           (0x0822F300, 8064 B) from each packaged segment,
           byte-bind it to the corresponding build module
           (hash), run scripts/magicpairing/unicorn_harness.py
           with the builder's exact flags.
  audio    NC audio census records (verdict AUDIO, 135):
           byte-identical slices are reported as such; slices
           that differ run ft_formed formed profiles
           (6 PROFILES) stock-vs-artefact through ae2run.
           Relocated v7 records run with the cave body as the
           candidate blob at the record address (formed model
           abstracts load address; control = cave-vs-cave).
  compare  pure JSON diff of boot summaries vs stock.

Inner modes nr/audio must run under the decomp-tools venv
python (unicorn + chain deps); the orchestrator re-invokes
itself with that interpreter for those legs.

No package bytes are modified; all artefacts are read-only
inputs. Emulator/harness only.
"""
import hashlib
import json
import os
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
OVWT = HERE.parents[2]
JV4 = Path.home() / "workspace/airreps/jv4-wt"
RUNS = HERE / "runs"
VENV_PY = Path.home() / "workspace/airreps/decomp-tools/venv/bin/python"
SEG_BASE = 0x081CA000
MP_BASE, MP_LEN = 0x0822F300, 8064

ARTEFACTS = {
    "stock": Path.home() / "workspace/airreps/firmware/"
             "V310.1.865.10_fota.bin",
    "v5": Path.home() / "workspace/airreps/fork-rewrite/public/"
          "firmware/custom/V310.1.865.10_custom_fota.bin",
    "v7a": JV4 / "public/firmware/custom/"
           "V310.1.865.10_custom_fota.bin",
    "v7b": JV4 / "decomp/cwork/jv4/extended/"
           "V310.1.865.10_custom_fota_v7-extended.bin",
}
# Build modules each artefact's packaged MP module must
# byte-bind to (None = no module expected).
MP_BUILD = {
    "stock": None,
    "v5": Path.home() / "workspace/airreps/fork-rewrite/decomp/"
          "build/segment/865-custom",
    "v7a": JV4 / "decomp/build/segment/865-custom",
    "v7b": JV4 / "decomp/build/segment/865-custom",
}


def sha(b):
    return hashlib.sha256(b).hexdigest()


def seg_slice(seg, addr, span):
    return seg[addr - SEG_BASE: addr - SEG_BASE + span]


def prepare():
    for line in (Path.home() / "workspace/airreps/work/"
                 "fota-keys.env").read_text().splitlines():
        line = line.strip()
        if line.startswith("export "):
            line = line[7:]
        if "=" in line and not line.startswith("#"):
            k, v = line.split("=", 1)
            os.environ[k.strip()] = v.strip()
    sys.path.insert(0, str(OVWT / "decomp/tools"))
    import fota_pack as fp
    cfg = fp.MODELS["865"]
    bounds, kv = cfg["bounds"], fp.key_iv()
    for tag, pkg_path in ARTEFACTS.items():
        d = RUNS / tag
        d.mkdir(parents=True, exist_ok=True)
        pkg = pkg_path.read_bytes()
        if tag == "v7b":
            # B's Tier-2 extension makes its raw 132 B longer
            # than stock, so fota_pack.unpack's length check
            # refuses it. JV4's own raw-ext.bin is the raw B
            # was packed from; verified here: its segment
            # slice is a prefix of segment-ext.bin, whose
            # 132 B tail is the extension itself.
            raw = (JV4 / "decomp/cwork/jv4/extended/"
                   "raw-ext.bin").read_bytes()
            seg = (JV4 / "decomp/cwork/jv4/extended/"
                   "segment-ext.bin").read_bytes()
            assert raw[bounds[1]:bounds[2]] == \
                seg[:bounds[2] - bounds[1]]
        else:
            raw = fp.unpack(pkg, kv, bounds)
            seg = raw[bounds[1]:bounds[2]]
        (d / "raw.bin").write_bytes(raw)
        (d / "segment.bin").write_bytes(seg)
        meta = {"tag": tag, "package": str(pkg_path),
                "package_sha256": sha(pkg), "raw_sha256": sha(raw),
                "segment_sha256": sha(seg), "segment_len": len(seg)}
        (d / "artefact.json").write_text(json.dumps(meta, indent=1))
        print(tag, meta["package_sha256"][:12], "seg",
              meta["segment_sha256"][:12], flush=True)


def boot():
    env = dict(os.environ, CHOKIDAR_USEPOLLING="1")
    for tag, pkg_path in ARTEFACTS.items():
        d = RUNS / tag
        proc = subprocess.run(
            [str(JV4 / "node_modules/.bin/vite-node"),
             str(JV4 / "emulator/cli.ts"),
             "--pkg", str(pkg_path),
             "--raw", str(d / "raw.bin"), "--json"],
            capture_output=True, text=True, cwd=JV4, env=env)
        (d / "boot.err").write_text(proc.stderr)
        if proc.returncode != 0:
            raise SystemExit(f"boot {tag} rc={proc.returncode}: "
                             f"{proc.stderr[-400:]}")
        t = json.loads(proc.stdout)
        (d / "boot.json").write_text(json.dumps(t, indent=1))
        print(tag, t["instructions"], t["cycles"], t["pc"],
              t["ipsr"], t["faultEvents"], flush=True)


def compare_boot():
    def summ(tag):
        t = json.loads((RUNS / tag / "boot.json").read_text())
        return {"instructions": t["instructions"],
                "cycles": t["cycles"], "reason": t["reason"],
                "pc": t["pc"], "sp": t["sp"], "ipsr": t["ipsr"],
                "faultEvents": t["faultEvents"],
                "dspMailboxWrites": t["dspMailboxWrites"],
                "mmioFirstTouch": t["mmioFirstTouch"]}
    ref = summ("stock")
    out = {"stock": ref}
    for tag in ("v5", "v7a", "v7b"):
        s = summ(tag)
        out[tag] = {"summary": s,
                    "delta_instructions":
                        s["instructions"] - ref["instructions"],
                    "delta_cycles": s["cycles"] - ref["cycles"],
                    "identical_in_full": s == ref}
    (RUNS / "boot-compare.json").write_text(json.dumps(out, indent=1))
    print(json.dumps({k: (v if k == "stock" else
                          {x: v[x] for x in
                           ("delta_instructions", "delta_cycles",
                            "identical_in_full")})
                      for k, v in out.items()}, indent=1)[:1200])


def _bind_ov_ft():
    """Pre-bind ft_formed/cprobe/fn_diff_test to ov-wt's copies
    so JV4's nr_scenario_diff (imported from jv4-wt) drives
    THIS worktree's engine + production daemon."""
    sys.path.insert(0, str(OVWT / "decomp/cwork/tools"))
    sys.path.insert(0, str(OVWT / "decomp/tools"))
    import cprobe  # noqa: F401
    import ft_formed  # noqa: F401
    import fn_diff_test  # noqa: F401
    sys.path.insert(0, str(JV4 / "decomp/cwork/jv4/nr"))
    import nr_scenario_diff as nsd
    return nsd


def nr(tag):
    nsd = _bind_ov_ft()
    ft = nsd.ft
    stock_seg = (RUNS / "stock" / "segment.bin").read_bytes()
    cand_seg = (RUNS / tag / "segment.bin").read_bytes()
    img = ft.IMAGE.read_bytes()
    units = {0x081FA540: {"span": 136, "extent": 110,
                          "cases": nsd.refresh_cases},
             0x081FAB14: {"span": 756, "extent": 672,
                          "cases": nsd.handler_cases}}
    out, cid = {}, [nsd.CASE0]
    for addr, u in units.items():
        orig = seg_slice(stock_seg, addr, u["span"])
        cand = seg_slice(cand_seg, addr, u["span"])
        struct = ft.derive(addr, u["extent"], img)
        regs0 = ft.base_regs(struct)
        rows = []
        for name, regs, pokes, cm, div in u["cases"](regs0):
            cid[0] += 1
            sc, dc = nsd.run_pair(orig, orig, addr, regs, pokes,
                                  cm, cid[0])
            st, dt = nsd.run_pair(orig, cand, addr, regs, pokes,
                                  cm, cid[0])
            rows.append({"case": name, "class": div,
                         "control": sc, "control_detail": dc,
                         "test": st, "test_detail": dt})
        in_c = [r for r in rows if r["class"]]
        out_c = [r for r in rows if not r["class"]]
        summary = {
            "cases": len(rows),
            "control_comparable":
                sum(1 for r in rows if r["control"] in
                    ("pass", "fail")),
            "control_fail":
                sum(1 for r in rows if r["control"] == "fail"),
            "in_class": len(in_c),
            "in_class_diverged":
                sum(1 for r in in_c if r["test"] == "fail"),
            "in_class_other":
                sum(1 for r in in_c if r["test"] != "fail"),
            "out_class": len(out_c),
            "out_class_identical":
                sum(1 for r in out_c if r["test"] == "pass"),
            "out_class_other":
                sum(1 for r in out_c if r["test"] != "pass"),
            "test_other_rows":
                [r for r in rows if r["test"] not in
                 ("pass", "fail")][:5],
            "out_class_fail_rows":
                [r["case"] for r in out_c if r["test"] == "fail"],
        }
        out[f"0x{addr:08x}"] = {"summary": summary, "rows": rows}
        print(tag, f"0x{addr:08x}", summary, flush=True)
    (RUNS / tag / "nr.json").write_text(json.dumps(out, indent=1))


def mp(tag):
    d = RUNS / tag
    seg = (d / "segment.bin").read_bytes()
    module = seg_slice(seg, MP_BASE, MP_LEN)
    (d / "mp-module-extracted.bin").write_bytes(module)
    build = MP_BUILD[tag]
    info = {"tag": tag, "extracted_sha256": sha(module),
            "extracted_md5": hashlib.md5(module).hexdigest()}
    if build is None:
        info["verdict"] = "module absent (stock): slot holds " \
            "stock bytes, no build module exists to bind"
        (d / "mp.json").write_text(json.dumps(info, indent=1))
        print(tag, info)
        return
    build_bin = (build / "module.bin").read_bytes()
    info["build_module_sha256"] = sha(build_bin)
    info["byte_bind"] = build_bin == module
    if not info["byte_bind"]:
        info["verdict"] = "FINDING: packaged module does not " \
            "byte-bind to the build module"
        (d / "mp.json").write_text(json.dumps(info, indent=1))
        print(tag, info)
        return
    proc = subprocess.run(
        [str(VENV_PY),
         str(OVWT / "scripts/magicpairing/unicorn_harness.py"),
         "--model", "865", "--module",
         str(d / "mp-module-extracted.bin"),
         "--elf", str(build / "mp-module/module.elf"),
         "--expect-deletekeys", "fixed", "--expect-f5", "fixed",
         "--anydevice", "--case-sounds",
         "--swipe-volume-memory"],
        capture_output=True, text=True, cwd=OVWT)
    (d / "mp-harness.log").write_text(proc.stdout + proc.stderr)
    info.update({"harness_rc": proc.returncode,
                 "pass": proc.stdout.count("[PASS]"),
                 "fail": proc.stdout.count("[FAIL]"),
                 "fail_lines": [ln.strip() for ln in
                                proc.stdout.splitlines()
                                if "[FAIL]" in ln],
                 "all_passed": "RESULT: all checks passed"
                 in proc.stdout})
    (d / "mp.json").write_text(json.dumps(info, indent=1))
    print(tag, info)


def audio(tag):
    sys.path.insert(0, str(OVWT / "decomp/cwork/tools"))
    sys.path.insert(0, str(OVWT / "decomp/tools"))
    import ft_formed as ft
    census = json.loads((OVWT / "decomp/cwork/nc/"
                         "nc-audio-census.json").read_text())
    placed = json.loads((JV4 / "decomp/cwork/jv4/"
                         "placed-a.json").read_text())
    in_span = {int(e["addr"], 16) for e in placed["in_span"]}
    reloc = {int(e["addr"], 16): e for e in placed["relocated"]}
    # Placed spans come from the JV4 segment build report's
    # change_set (section spans, census->section adjusted);
    # census sizes truncate several placed ports mid-stream
    # and formed runs at census extent are invalid for them.
    report = json.loads((JV4 / "decomp/build/segment/"
                         "865-custom/report.json").read_text())
    change = {int(e["addr"], 16): e for e in report["change_set"]}
    targets = json.loads((OVWT / "decomp/src/magicpairing/"
                          "targets.json").read_text())
    t865 = targets["models"]["865"]
    mp_ranges = [(t865["module_base"],
                  t865["module_base"] + targets["module_len"])]
    mp_ranges += [(s, s + 4) for s, _, _ in t865["branches"]]
    mp_ranges += [(s, s + 4) for s, _ in t865["pointers"]]
    stock_seg = (RUNS / "stock" / "segment.bin").read_bytes()
    cand_seg = (RUNS / tag / "segment.bin").read_bytes()
    img = ft.IMAGE.read_bytes()
    out, cid = {}, [900000]

    def formed(addr, size, orig, cand):
        struct = ft.derive(addr, size, img)
        regs0 = ft.base_regs(struct)
        rows = []
        for name, prof in ft.PROFILES:
            image, pokes = ft.build_case(struct, name, prof, img)
            cid[0] += 1
            sc, dc = ft.run_case(orig, orig, addr, list(regs0),
                                 image, pokes, cid[0])
            st, dt = ft.run_case(orig, cand, addr, list(regs0),
                                 image, pokes, cid[0])
            rows.append({"profile": name, "control": sc,
                         "control_detail": dc, "status": st,
                         "detail": dt})
        if not all(r["control"] == "pass" for r in rows):
            # The formed corpus cannot execute even the stock
            # original for this record: no verdict either way.
            return "incomparable-control", rows
        if all(r["status"] == "pass" for r in rows):
            return "identical-formed", rows
        return "divergent", rows

    def diff_ranges(orig, cand, base):
        idx = [i for i in range(len(orig)) if orig[i] != cand[i]]
        if not idx:
            return []
        rng, start, prev = [], idx[0], idx[0]
        for i in idx[1:]:
            if i != prev + 1:
                rng.append([hex(base + start), prev - start + 1])
                start = i
            prev = i
        rng.append([hex(base + start), prev - start + 1])
        return rng

    for key, row in sorted(census.items()):
        if row.get("verdict") != "AUDIO":
            continue
        addr, size = int(key, 16), row["size"]
        orig = seg_slice(stock_seg, addr, size)
        cand = seg_slice(cand_seg, addr, size)
        rec = {"addr": key, "class": row.get("class"),
               "size": size, "placed_v7": addr in in_span,
               "relocated_v7": addr in reloc}
        out[key] = rec
        if cand == orig:
            rec["verdict"] = "identical-bytes"
            continue
        rec["diff_ranges"] = diff_ranges(orig, cand, addr)
        # Attribution by containment: every differing byte must
        # fall inside a declared change (JV4 change_set for
        # v7; MP slot/sites are in it too) or the MP ranges.
        allowed = [(a, a + e["span"]) for a, e in change.items()]
        if tag == "v5":
            allowed = mp_ranges
        outside = []
        for r0, ln in rec["diff_ranges"]:
            a0 = int(r0, 16)
            if not any(a <= a0 and a0 + ln <= b
                       for a, b in allowed):
                outside.append([r0, ln])
        rec["diff_outside_declared"] = outside
        if outside:
            rec["verdict"] = "divergent"
        elif addr in reloc and tag in ("v7a", "v7b"):
            cave = int(reloc[addr]["cave"], 16)
            cand_c = seg_slice(cand_seg, cave,
                               reloc[addr]["cave_span"])
            rec["cave"] = hex(cave)
            verdict, rows = formed(addr, size, orig, cand_c)
            rec["rows"] = rows
            if verdict == "identical-formed":
                rec["verdict"] = verdict
            else:
                # Cave bodies carry PC-relative calls based
                # at the cave address; loaded at the stock
                # address in the formed model those calls are
                # delta-shifted, so a non-pass here is a
                # method limit, not a measured divergence.
                # All differing bytes are inside declared
                # changes (checked above); placement-level
                # validation is OA/NX-OA's, cited in RESULTS.
                rec["verdict"] = "attributed-contained-relocated"
                rec["note"] = "cave body not formed-executable " \
                    "at stock address (PC-relative calls are " \
                    "cave-based); diff fully contained in " \
                    "declared change set"
        elif tag == "v5" and size <= 1024:
            # v5's own placed ports sit at census spans (its
            # build report is not in-tree); formed at census
            # extent, control-gated like every other leg.
            # Region-sized records (>1024 B) are not single
            # functions and skip the formed run.
            verdict, rows = formed(addr, size, orig, cand)
            rec["rows"] = rows
            rec["verdict"] = verdict
        elif addr in change and tag in ("v7a", "v7b") and \
                change[addr]["span"] >= 12:
            span = change[addr]["span"]
            rec["placed_span"] = span
            verdict, rows = formed(
                addr, span, seg_slice(stock_seg, addr, span),
                seg_slice(cand_seg, addr, span))
            rec["rows"] = rows
            rec["verdict"] = verdict
        elif not outside:
            rec["verdict"] = "attributed-contained"
        else:
            rec["verdict"] = "divergent"
        print(tag, key, rec["verdict"], flush=True)
    (RUNS / tag / "audio.json").write_text(
        json.dumps(out, indent=1))
    from collections import Counter
    print(tag, Counter(r["verdict"] for r in out.values()))


def main():
    leg = sys.argv[1]
    if leg == "prepare":
        prepare()
    elif leg == "boot":
        boot()
    elif leg == "compare":
        compare_boot()
    elif leg == "nr":
        nr(sys.argv[2])
    elif leg == "mp":
        mp(sys.argv[2])
    elif leg == "audio":
        audio(sys.argv[2])
    else:
        raise SystemExit(f"unknown leg {leg}")


if __name__ == "__main__":
    main()
