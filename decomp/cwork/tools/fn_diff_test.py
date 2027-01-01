#!/usr/bin/env python3
"""fn_diff_test — per-function differential tester (Task LZ).

Tests ONE firmware function in isolation across its three
implementations — the stock bytes, the C candidate, and the
Rust port — over three corpora:

  (a) the record's existing gate corpus (the chain's own
      formed + steered adjudication, run per leg);
  (b) directed boundary cases derived from the function's
      derived argument structure (ft_formed.derive): scalar
      field boundary values, nulled pointer fields, argument
      register sweeps, and stack-window gradient cases that
      model leftover caller stack (the boot-exercised state
      the formed profiles never present);
  (c) entry states harvested from real execution traces
      (emulator/fn_diff_harvest.ts over a boot): the actual
      register file and memory windows at the function's
      entry, replayed as seeded cases.

Every execution runs through the chain's per-case runner
(ft_formed.run_case), which adjudicates in the native
ae2run daemon — this tool orchestrates and reports only;
it never adjudicates in Python (the Task JR settlement).
Comparisons are candidate-vs-stock per case (the daemon's
native pair shape); a Rust-vs-C divergence is a case where
exactly one of the two candidates passes against stock.

Per function the verdict is one of:
  IDENTICAL   — every comparable case agrees;
  DIVERGENT   — with the minimised failing case(s);
  UNTESTABLE  — with the named reason (no C counterpart in
                tree or git history, no Rust port, compile
                refusal, or no comparable case in any corpus).
Corpus (c) is per-record: a record the trace never enters
is UNTESTABLE-for-(c), stated, never silent.

Usage:
  fn_diff_test.py 0x0834615c [0x... ...]
  fn_diff_test.py --list addrs.txt [--harvest h.json]
                  [--corpora a,b,c] [--max-b 160]
                  [--out report.json]
Run with the decomp-tools venv python.
"""
import argparse
import hashlib
import importlib.util
import json
import os
import re
import subprocess
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
REPO = DECOMP.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))
sys.path.insert(0, str(DECOMP / "tools" / "fw-opt"))

import cprobe  # noqa: E402
import fw_readjudicate as fwr  # noqa: E402
import gi_formed  # noqa: E402
import ha_produce  # noqa: E402

ft = gi_formed.ft

# The standing chain configuration, exactly as
# fw_opt_driver.py sets it (the GU/HM recipe).
ft.BUILD_EXTRA_FLAGS = ["-fno-isolate-erroneous-paths-dereference",
                        "-fno-delete-null-pointer-checks"]
ft.PREFIX_MOD4_2 = True
ft.VMA_LINK = True
ft.FRAME_RELATIVIZE = True
ft.ENTRY_APSR = 0
ft.JOINT_STEERING = True
ft.JOINT_MAX_DEPTH = 12
ft.JOINT_BUDGET = 48
ft.GI_EXT = True
ft.M1 = False
_shifts = DECOMP / "cwork" / "hm-frame-shift.json"
if _shifts.exists():
    ft.S_FRAME_SHIFT = {int(a, 16): int(d) for a, d in
                        json.loads(_shifts.read_text()).items() if d}
MD = fwr.MD
ORIG_COMPILE = ft.compile_candidate

# Task PY P1-W4 (lever (e)): cross-invocation candidate
# compile cache. Task PY P2-W5: default ON (re-proven
# byte-identical on the final binary: control cold/warm
# cache + 40-record list vs uncached/production logs);
# AE2RUN_CCACHE=0 is the opt-out.
# compile_candidate is a pure function of the candidate
# source bytes + the full build configuration (cfg incl.
# the -include header's bytes, opt, symbol, addr, span and
# the ft hook globals); its result is the extracted section
# bytes. The cache key hashes every one of those inputs
# (tag excluded: it only names build temp files), so a hit
# returns exactly the bytes a fresh compile would produce.
# On-disk, ~/.cache/fn-diff-ccache (FDT_CCACHE_DIR
# override), bounded to 512 entries by mtime eviction.
_CCACHE_MAX = 512


def _ccache_dir():
    d = Path(os.environ.get(
        "FDT_CCACHE_DIR",
        str(Path.home() / ".cache" / "fn-diff-ccache")))
    d.mkdir(parents=True, exist_ok=True)
    return d


def _compile_cached(kind, fn, cfg, src, opt, symbol, addr,
                    span, tag, extra_key=""):
    src = Path(src)
    h = hashlib.sha256()
    h.update(kind.encode())
    h.update(src.read_bytes())
    h.update(json.dumps(cfg, sort_keys=True,
                        default=str).encode())
    for extra in cfg.get("extra", []):
        if isinstance(extra, str) and extra.endswith(".h") \
                and Path(extra).exists():
            h.update(Path(extra).read_bytes())
    h.update(json.dumps(
        {"opt": opt, "symbol": symbol, "addr": addr,
         "span": span, "cpu": cprobe.CPU_FLAGS,
         "prefix": ft.PREFIX_MOD4_2, "vma": ft.VMA_LINK,
         "build_extra": ft.BUILD_EXTRA_FLAGS,
         "extra_key": extra_key},
        sort_keys=True, default=str).encode())
    f = _ccache_dir() / h.hexdigest()
    if f.exists():
        f.touch()
        return f.read_bytes()
    data = fn(cfg, src, opt, symbol, addr, span, tag)
    tmp = f.with_suffix(f".tmp{os.getpid()}")
    tmp.write_bytes(data)
    tmp.rename(f)  # atomic: concurrent drivers never see half
    entries = sorted(_ccache_dir().iterdir(),
                     key=lambda p: p.stat().st_mtime)
    for old in entries[:-_CCACHE_MAX]:
        try:
            old.unlink()
        except OSError:
            pass
    return data


_CCACHE_ON = os.environ.get("AE2RUN_CCACHE") != "0"


def _cached_compile(cfg, src, opt, symbol, addr, span, tag):
    return _compile_cached("c", ORIG_COMPILE_RAW, cfg, src,
                           opt, symbol, addr, span, tag)


if _CCACHE_ON:
    ORIG_COMPILE_RAW = ft.compile_candidate
    ORIG_COMPILE = _cached_compile
    ft.compile_candidate = _cached_compile
    gi_formed.compile_candidate = _cached_compile
CSRC_CACHE = DECOMP / "cwork" / "lz" / "csrc"
CASE0 = 700000  # case-id base for fn_diff_test cases


def _load_rs_driver():
    spec = importlib.util.spec_from_file_location(
        "fw_opt_driver_rs", DECOMP / "tools" / "fw-opt" /
        "fw_opt_driver_rs.py")
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    if _CCACHE_ON:
        # The Rust leg is the same pure shape (source bytes
        # + cfg + symbol -> section bytes); key it with the
        # effective entry symbol and the rustc identity.
        raw = m.rs_compile_candidate

        def cached_rs(cfg, src, opt, symbol, addr, span,
                      tag, _raw=raw, _m=m):
            rustc = Path(_m.RUSTC)
            try:
                rst = rustc.stat()
                rid = f"{rustc}|{rst.st_mtime_ns}|{rst.st_size}"
            except OSError:
                rid = str(rustc)
            return _compile_cached(
                "rs", _raw, cfg, src, opt, symbol, addr,
                span, tag,
                extra_key=f"{_m.RS_ENTRY_SYMBOL}|{rid}")

        m.rs_compile_candidate = cached_rs
    return m


RS = None  # loaded lazily on first Rust leg


def registry():
    p = DECOMP / "cleanup" / "name-registry.json"
    if not p.exists():
        return {}
    return json.loads(p.read_text()).get("entries", {})


def ledger():
    return json.loads((DECOMP / "ledger.json").read_text())


def git(*args):
    return subprocess.run(["git", "-C", str(REPO), *args],
                          capture_output=True, text=True)


def recover_c_source(addr, ent=None):
    """C counterpart for a record: in-tree path, else the
    blob from git history (ports that kept had their C
    source of record removed — IR4 onward). Returns a
    DECOMP-relative path or None.

    Resolution order (PC repair, 2026-12-31): in-tree
    canonical path, in-tree named-clean path (registry
    clean_name, e.g. src/app/082a/index_code_table_write.c
    for 0x082aeb40), git history, and only then the lz
    cache. The cache is a write-through of git history,
    never an authority: the old order let a stale cache
    file (the unfixed IJ4 text of app_fn_082aeb40.c) win
    over the fixed in-tree source, and never looked for
    named-clean files at all (Task OY-A s4)."""
    bank = f"{addr >> 16:04x}"
    rels = [f"src/app/{bank}/app_fn_{addr:08x}.c"]
    clean = (ent or {}).get("clean_name")
    if clean:
        named = f"src/app/{bank}/{clean}.c"
        if named not in rels:
            rels.append(named)
    for rel in rels:
        if (DECOMP / rel).exists():
            return rel
    CSRC_CACHE.mkdir(parents=True, exist_ok=True)
    cache = CSRC_CACHE / f"app_fn_{addr:08x}.c"
    for rel in rels:
        # last commit that touched the path (deletion or not)
        log = git("log", "--all", "--format=%H", "-1", "--",
                  f"decomp/{rel}")
        rev = log.stdout.strip()
        if rev:
            # if the file was deleted at rev, take its parent
            show = git("show", f"{rev}:decomp/{rel}")
            if show.returncode != 0:
                show = git("show", f"{rev}^:decomp/{rel}")
            if show.returncode == 0 and show.stdout:
                cache.write_text(show.stdout)
                return f"cwork/lz/csrc/app_fn_{addr:08x}.c"
    if cache.exists():
        return f"cwork/lz/csrc/app_fn_{addr:08x}.c"
    return None


def resolve_record(addr, reg, led):
    """-> dict with size, build, c_src, c_symbol, rs_src,
    rs_symbol, or an 'untestable' reason."""
    row = led.get(f"0x{addr:08x}") or {}
    cc = row.get("c_conversion") or {}
    size = row.get("size")
    if not size:
        return {"untestable": "no ledger size for the record"}
    build = "gcc13@-Os"
    m = re.search(r"chain recipe ([A-Za-z0-9]+@[A-Za-z0-9-]+)",
                  cc.get("proof", ""))
    if m:
        build = m.group(1)
    ent = reg.get(f"0x{addr:08x}", {})
    out = {"size": size, "build": build}
    # Rust port: the registry's standing source, else a
    # src/rust file named for the address.
    rs_src = None
    if str(ent.get("source", "")).endswith(".rs"):
        rs_src = ent["source"]
        out["rs_symbol"] = ent.get("symbol")
    else:
        for p in sorted((DECOMP / "src" / "rust").glob(
                f"*__{addr:08x}.rs")) + \
                sorted((DECOMP / "src" / "rust").glob(
                    f"fn_{addr:08x}.rs")):
            rs_src = f"src/rust/{p.name}"
            out["rs_symbol"] = p.stem
            break
    out["rs_src"] = rs_src
    c_src = None
    if str(ent.get("source", "")).endswith(".c"):
        c_src = ent["source"]
    else:
        c_src = recover_c_source(addr, ent)
    out["c_src"] = c_src
    return out


def derive_symbol(src_text, addr, reg):
    """The entry symbol of a C candidate, mirroring
    gi_formed.adjudicate_sized's derivation (fn_/func_
    regex, then the __<addr> descriptive form, then the
    name registry)."""
    m = re.search(r"^uint32_t ((?:fn|func)_[0-9a-f]{8})"
                  r"\(uint32_t \w+", src_text, re.M)
    if m:
        return m.group(1)
    for m2 in re.finditer(r"^(?:uint32_t|void) (\w+)"
                          r"\(uint32_t \w+", src_text, re.M):
        if m2.group(1).endswith(f"_{addr:08x}"):
            return m2.group(1)
    ent = reg.get(f"0x{addr:08x}", {})
    if ent.get("symbol"):
        return ent["symbol"]
    return f"fn_{addr:08x}"


def adjudicate(addr, size, src_rel, build):
    img = ft.IMAGE.read_bytes()
    try:
        table, _p, _e = ha_produce.analyse(addr, size, img)
    except Exception:
        table = {}
    ft.HA_ENTRY = table
    ft.HA_EXT = True
    prior = {"probe_source": src_rel, "probe_semantic_build": build}
    return gi_formed.adjudicate_sized(f"0x{addr:08x}", prior,
                                      img, MD, size)


def corpus_a(addr, rec):
    """The gate corpus, per leg. Returns per-leg case lists
    of {case, status, detail}."""
    out = {}
    res = adjudicate(addr, rec["size"], rec["c_src"], rec["build"])
    out["C"] = res["cases"]
    if rec.get("rs_src"):
        global RS
        if RS is None:
            RS = _load_rs_driver()
        RS.RS_ENTRY_SYMBOL = rec.get("rs_symbol")
        ft.compile_candidate = RS.rs_compile_candidate
        gi_formed.compile_candidate = RS.rs_compile_candidate
        try:
            res_r = adjudicate(addr, rec["size"], rec["rs_src"],
                               rec["build"])
            out["R"] = res_r["cases"]
        finally:
            ft.compile_candidate = ORIG_COMPILE
            gi_formed.compile_candidate = ORIG_COMPILE
    return out


def compile_candidates(addr, rec, reg):
    img = ft.IMAGE.read_bytes()
    orig = img[addr - ft.FLASH: addr - ft.FLASH + rec["size"]]
    cname, opt = rec["build"].split("@")
    cfg = dict(cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(HERE / "ghidra_types.h")] + \
        list(ft.BUILD_EXTRA_FLAGS)
    c_bytes = None
    if rec.get("c_src"):
        src_text = (DECOMP / rec["c_src"]).read_text()
        sym = derive_symbol(src_text, addr, reg)
        c_bytes = ORIG_COMPILE(
            cfg, DECOMP / rec["c_src"], opt, sym, addr,
            rec["size"], f"lz_c_{addr:08x}")
    r_bytes = None
    if rec.get("rs_src"):
        global RS
        if RS is None:
            RS = _load_rs_driver()
        RS.RS_ENTRY_SYMBOL = rec.get("rs_symbol")
        # rs_compile_candidate is the driver's own candidate
        # builder (it delegates non-.rs sources to the C
        # path); call it directly — the module-level patch
        # is only installed while a driver main() runs.
        r_bytes = RS.rs_compile_candidate(
            cfg, DECOMP / rec["rs_src"], opt,
            rec.get("rs_symbol"), addr, rec["size"],
            f"lz_r_{addr:08x}")
    return orig, c_bytes, r_bytes


def boundary_cases(addr, rec, img, max_b):
    """Corpus (b): directed cases as dicts with keys
    name, overrides (build_case kwargs), reg (k, value) or
    None, pokes (extra), image_fill ('zero'|'pos')."""
    struct = ft.derive(addr, rec["size"], img)
    fields = ft._fields(struct)
    cases = []

    def bounds(w):
        return [0, 1, 2, (1 << (8 * w)) - 1, (1 << (8 * w)) - 2,
                1 << (8 * w - 1)]

    for (a, off), fv in sorted(fields.items()):
        if fv["pointer"] or not fv["scalar"]:
            continue
        for v in bounds(fv["width"]):
            cases.append({
                "name": f"b-field-a{a}-o{off}-{v}",
                "overrides": {"scalar_overrides": {(a, off): v}}})
    for (a, off), fv in sorted(fields.items()):
        if fv["pointer"]:
            cases.append({
                "name": f"b-null-a{a}-o{off}",
                "overrides": {"null_fields": frozenset({(a, off)})}})
    vals = ft.scalar_arg_values(struct, img)
    sweep = sorted(set(vals[:24]) |
                   {0, 1, 2, 0x14, 0x15, 0x20, 0x7FFFFFFF,
                    0xFFFFFFFF})
    for k in range(4):
        for v in sweep:
            cases.append({"name": f"b-arg{k}-{v}",
                          "overrides": {}, "reg": (k, v)})
    # Stack-window gradients (leftover caller stack): every
    # word in the frame window carries a value, so a
    # frame-relative read at a geometry-dependent slot sees
    # geometry-dependent content. Two fills: self-addressed
    # words, and distinct pointers into the scratch window
    # over a position-filled scratch image.
    SP = ft.STACK_ENTRY_SP
    grad_self = {SP + off: (SP + off).to_bytes(4, "little")
                 for off in range(-2048, 2048, 4)}
    grad_ptr = {SP + off: (ft.SCRATCH +
                           ((off + 2048) * 8) % 0x8000
                           ).to_bytes(4, "little")
                for off in range(-2048, 2048, 4)}
    cases.append({"name": "b-stackgrad-self", "overrides": {},
                  "pokes": grad_self})
    cases.append({"name": "b-stackgrad-ptr", "overrides": {},
                  "pokes": grad_ptr, "image_fill": "pos"})
    # Gradient x count/index-arg combinations: paths gated
    # on a small argument value only run when it is in
    # range; the base profile's spare-register values never
    # take them.
    for cv in (1, 4, 0x14):
        for k in range(4):
            cases.append({"name": f"b-gradptr-a{k}-{cv}",
                          "overrides": {}, "pokes": grad_ptr,
                          "image_fill": "pos", "reg": (k, cv)})
    return struct, cases[:max_b]


def run_pair(orig, cand, addr, regs, image, pokes, case_id):
    if cand is None:
        return ("absent", "no candidate")
    try:
        return ft.run_case(orig, cand, addr, regs, image, pokes,
                           case_id)
    except Exception as e:  # daemon-layer or setup failure
        return ("error", f"{type(e).__name__}: {e}"[:200])


def case_outcome(sc, sr):
    """-> (comparable, divergent, joint_fail). pass-ness is
    the comparison axis; skip/error on both sides is not
    comparable; fail/nonreturn on both sides is agreement
    against stock (a joint finding, not a Rust-vs-C
    divergence)."""
    pc = sc == "pass"
    pr = sr == "pass"
    if sc in ("skip", "error", "absent") and \
            sr in ("skip", "error", "absent"):
        return (False, False, False)
    if not pc and not pr and sc != "absent" and sr != "absent":
        return (True, False, True)
    return (True, pc != pr, False)


def exec_cases(addr, orig, c_bytes, r_bytes, struct, cases,
               img):
    """Run a list of formed cases (corpus b shape) on both
    candidates. Returns (rows, minimised_divergent)."""
    prof0 = dict(ft.PROFILES)["all-zero"]
    regs0 = ft.base_regs(struct)
    rows = []
    divergent = []
    cid = [CASE0]

    def build(case):
        if case.get("image_fill") == "pos":
            image = bytearray(0x10000)
            for i in range(0x10000):
                image[i] = (i >> 2) & 0xFF
            image = bytes(image)
            _im, pokes = ft.build_case(struct, "all-zero",
                                       prof0, img,
                                       **case["overrides"])
            # keep the formed pokes, replace the image
            # content with the positional fill (the formed
            # buffers' addresses are unchanged; their
            # contents become position-dependent).
        else:
            image, pokes = ft.build_case(struct, "all-zero",
                                         prof0, img,
                                         **case["overrides"])
        if case.get("pokes"):
            pokes = {**pokes, **case["pokes"]}
        regs = list(regs0)
        if case.get("reg"):
            regs[case["reg"][0]] = case["reg"][1]
        return regs, image, pokes

    def run_one(case):
        regs, image, pokes = build(case)
        cid[0] += 1
        # Both candidate legs must use the SAME case id:
        # the daemon seeds its RAM-window fills from the
        # case id, so different ids are different inputs,
        # not two runs of one case.
        sc, dc = run_pair(orig, c_bytes, addr, regs, image,
                          pokes, cid[0])
        sr, dr = run_pair(orig, r_bytes, addr, regs, image,
                          pokes, cid[0])
        return sc, dc, sr, dr

    for case in cases:
        sc, dc, sr, dr = run_one(case)
        comp, div, joint = case_outcome(sc, sr)
        row = {"case": case["name"], "comparable": comp,
               "c_status": sc, "r_status": sr,
               "c_detail": dc[:160], "r_detail": dr[:160],
               "joint_fail": joint}
        rows.append(row)
        if div:
            divergent.append((case, row))
    # Minimisation: for each divergent case, try dropping
    # the case's distinguishing inputs (overrides, the reg
    # value toward 0/1, poke ranges by halves) while the
    # divergence persists. Bounded, deterministic.
    minimised = []
    for case, row in divergent[:4]:
        cur = dict(case)
        changed = True
        tries = 0
        while changed and tries < 24:
            changed = False
            tries += 1
            variants = []
            if cur.get("overrides"):
                variants.append({**cur, "overrides": {}})
            if cur.get("reg") and cur["reg"][1] not in (0, 1):
                variants.append({**cur,
                                 "reg": (cur["reg"][0], 1)})
                variants.append({**cur,
                                 "reg": (cur["reg"][0], 0)})
            if cur.get("pokes") and len(cur["pokes"]) > 8:
                items = sorted(cur["pokes"].items())
                variants.append({**cur,
                                 "pokes": dict(items[:len(items) // 2])})
                variants.append({**cur,
                                 "pokes": dict(items[len(items) // 2:])})
            for v in variants:
                sc, dc, sr, dr = run_one(v)
                _c, div2, _j = case_outcome(sc, sr)
                if div2:
                    cur = v
                    changed = True
                    break
        minimised.append({
            "case": cur["name"],
            "reg": cur.get("reg"),
            "n_overrides": len(cur.get("overrides", {})),
            "n_pokes": len(cur.get("pokes", {})),
            "image_fill": cur.get("image_fill"),
            "c_status": row["c_status"],
            "r_status": row["r_status"],
            "c_detail": row["c_detail"],
            "r_detail": row["r_detail"]})
    return rows, minimised


# Corpus (c) is only meaningful for addresses the trace
# actually enters; windows are replayed only inside the
# RAM ranges the pair model can seed (SRAM / sysram /
# scratch). Anything outside is dropped and counted.
C_RANGES = [(0x14000000, 0x15000000), (0x20000000, 0x20100000),
            (0x30000000, 0x30100000)]


def trace_cases(addr, harvest):
    """-> (cases, status): cases in the formed-case shape
    plus explicit regs; status is None or the UNTESTABLE
    reason for corpus (c)."""
    if not harvest:
        return [], "no harvest file supplied"
    book = harvest.get("snapshots") or {}
    snaps = book.get(f"0x{addr:08x}", book.get(f"0x{addr:x}"))
    if snaps is None:
        return [], "record absent from the harvest"
    if not snaps:
        return [], "the trace never enters this record"
    cases = []
    for i, s in enumerate(snaps):
        pokes = {}
        dropped = 0
        for w in s.get("windows", []):
            base = int(w["base"], 16)
            data = bytes(b if b is not None else 0
                         for b in w["bytes"])
            for off in range(0, len(data), 256):
                a = base + off
                if any(lo <= a < hi for lo, hi in C_RANGES):
                    pokes[a] = data[off:off + 256]
                else:
                    dropped += 1
        cases.append({"name": f"c-trace-{i}-cycle{s['cycle']}",
                      "overrides": {}, "pokes": pokes,
                      "regs": [int(r, 16) for r in s["regs"]],
                      "dropped_chunks": dropped,
                      "count": s.get("count", 1)})
    return cases, None


def exec_trace_cases(addr, orig, c_bytes, r_bytes, cases):
    rows = []
    minimised = []
    cid = [CASE0 + 500000]
    empty = bytes(0x10000)
    for case in cases:
        regs = case["regs"]
        cid[0] += 1
        # Same case id on both legs (see exec_cases: the
        # daemon seeds RAM-window fills from the case id).
        sc, dc = run_pair(orig, c_bytes, addr, regs, empty,
                          case["pokes"], cid[0])
        sr, dr = run_pair(orig, r_bytes, addr, regs, empty,
                          case["pokes"], cid[0])
        comp, div, joint = case_outcome(sc, sr)
        rows.append({"case": case["name"], "comparable": comp,
                     "c_status": sc, "r_status": sr,
                     "c_detail": dc[:160], "r_detail": dr[:160],
                     "joint_fail": joint,
                     "entries": case.get("count", 1)})
        if div:
            minimised.append({
                "case": case["name"],
                "regs": [f"0x{v:08x}" for v in regs],
                "n_pokes": len(case["pokes"]),
                "c_status": sc, "r_status": sr,
                "c_detail": dc[:160], "r_detail": dr[:160]})
    return rows, minimised


def tally(rows):
    comp = [r for r in rows if r["comparable"]]
    return {"cases": len(rows), "comparable": len(comp),
            "divergent": sum(1 for r in comp
                             if (r["c_status"] == "pass")
                             != (r["r_status"] == "pass")),
            "joint_fail": sum(1 for r in comp if r["joint_fail"])}


def test_record(addr, reg, led, harvest, corpora, max_b):
    t0 = time.time()
    out = {"address": f"0x{addr:08x}", "corpora": {}}
    rec = resolve_record(addr, reg, led)
    if "untestable" in rec:
        out["verdict"] = "UNTESTABLE"
        out["reason"] = rec["untestable"]
        return out
    out["record"] = {k: rec.get(k) for k in
                     ("size", "build", "c_src", "rs_src",
                      "rs_symbol")}
    if not rec.get("c_src"):
        out["verdict"] = "UNTESTABLE"
        out["reason"] = ("no C counterpart in the tree or in "
                          "git history")
        return out
    if not rec.get("rs_src"):
        out["verdict"] = "UNTESTABLE"
        out["reason"] = "no Rust port for this record"
        return out
    img = ft.IMAGE.read_bytes()
    any_div = []
    any_comp = 0
    # (a) the gate corpus
    if "a" in corpora:
        try:
            legs = corpus_a(addr, rec)
            rows = []
            by_name = {}
            for c in legs.get("C", []):
                by_name.setdefault(c["case"], {})["c"] = c
            for c in legs.get("R", []):
                by_name.setdefault(c["case"], {})["r"] = c
            for name, pair in sorted(by_name.items()):
                sc = pair.get("c", {}).get("status", "absent")
                sr = pair.get("r", {}).get("status", "absent")
                comp, div, joint = case_outcome(sc, sr)
                rows.append({"case": name, "comparable": comp,
                             "c_status": sc, "r_status": sr,
                             "c_detail": pair.get(
                                 "c", {}).get("detail", "")[:160],
                             "r_detail": pair.get(
                                 "r", {}).get("detail", "")[:160],
                             "joint_fail": joint})
                if div:
                    any_div.append({
                        "corpus": "a", "case": name,
                        "c_status": sc, "r_status": sr,
                        "c_detail": rows[-1]["c_detail"],
                        "r_detail": rows[-1]["r_detail"]})
            out["corpora"]["a"] = tally(rows)
            any_comp += out["corpora"]["a"]["comparable"]
        except Exception as e:
            out["corpora"]["a"] = {
                "status": f"error: {type(e).__name__}: {e}"[:200]}
    # candidates for (b)/(c)
    orig = c_bytes = r_bytes = None
    struct = None
    if "b" in corpora or "c" in corpora:
        try:
            orig, c_bytes, r_bytes = compile_candidates(
                addr, rec, reg)
        except Exception as e:
            out["compile_error"] = f"{type(e).__name__}: {e}"[:200]
    if ("b" in corpora or "c" in corpora) and orig is not None:
        struct = ft.derive(addr, rec["size"], img)
    if "b" in corpora and orig is not None:
        _s, cases_b = boundary_cases(addr, rec, img, max_b)
        rows, mins = exec_cases(addr, orig, c_bytes, r_bytes,
                                struct, cases_b, img)
        out["corpora"]["b"] = tally(rows)
        any_comp += out["corpora"]["b"]["comparable"]
        for mn in mins:
            any_div.append({"corpus": "b", **mn})
    elif "b" in corpora:
        out["corpora"]["b"] = {
            "status": f"error: {out.get('compile_error', 'compile failed')}"}
    if "c" in corpora and orig is not None:
        cases_c, why = trace_cases(addr, harvest)
        if why:
            out["corpora"]["c"] = {"status": f"untestable: {why}"}
        else:
            rows, mins = exec_trace_cases(addr, orig, c_bytes,
                                          r_bytes, cases_c)
            t = tally(rows)
            if t["comparable"] == 0:
                t["status"] = ("untestable: no comparable "
                               "trace-seeded case (every case "
                               "skipped or errored on both "
                               "sides — the harvested state is "
                               "outside the pair model)")
            out["corpora"]["c"] = t
            any_comp += t["comparable"]
            for mn in mins:
                any_div.append({"corpus": "c", **mn})
    elif "c" in corpora:
        out["corpora"]["c"] = {
            "status": f"error: {out.get('compile_error', 'compile failed')}"}
    out["comparable_total"] = any_comp
    if any_div:
        out["verdict"] = "DIVERGENT"
        out["divergent_cases"] = any_div
    elif any_comp > 0:
        out["verdict"] = "IDENTICAL"
    else:
        out["verdict"] = "UNTESTABLE"
        out["reason"] = "no comparable case in any corpus"
    out["secs"] = round(time.time() - t0, 1)
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("addrs", nargs="*")
    ap.add_argument("--list", dest="listfile")
    ap.add_argument("--harvest")
    ap.add_argument("--corpora", default="a,b,c")
    ap.add_argument("--max-b", type=int, default=160)
    ap.add_argument("--out")
    args = ap.parse_args()
    addrs = [int(a, 16) for a in args.addrs]
    if args.listfile:
        text = Path(args.listfile).read_text()
        try:
            data = json.loads(text)
            if isinstance(data, dict):
                data = data.get("addresses", [])
            addrs += [int(a, 16) if isinstance(a, str) else a
                      for a in data]
        except json.JSONDecodeError:
            addrs += [int(x, 16) for x in text.split()
                      if x.strip()]
    harvest = None
    if args.harvest:
        harvest = json.loads(Path(args.harvest).read_text())
    corpora = set(args.corpora.split(","))
    reg = registry()
    led = ledger()
    results = []
    for addr in addrs:
        r = test_record(addr, reg, led, harvest, corpora,
                        args.max_b)
        results.append(r)
        corp = " ".join(
            f"{k}:{v.get('comparable', v.get('status', '?'))}"
            for k, v in r["corpora"].items())
        print(f"{r['address']} {r['verdict']} [{corp}]"
              + (f" — {r['reason']}" if r["verdict"] ==
                 "UNTESTABLE" and "reason" in r else "")
              + (f" — {len(r.get('divergent_cases', []))} "
                 "divergent case(s)"
                 if r["verdict"] == "DIVERGENT" else ""),
              flush=True)
    if args.out:
        Path(args.out).write_text(json.dumps(
            {"tool": "fn_diff_test", "results": results},
            indent=1))
    bad = sum(1 for r in results if r["verdict"] == "DIVERGENT")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
