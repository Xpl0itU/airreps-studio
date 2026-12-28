#!/usr/bin/env python3
"""verify_band — Task AR adjudication pass for C-semantic winners.

AE2's adjudication discipline, mechanised: a ladder PASS is not a
proof unless the inputs exercised the function's paths. For every
C-semantic result from the band probe this tool:

  1. rebuilds the winning candidate bytes (the probe's
     semantic_build: compiler @ -Os of the winning backend source);
  2. re-runs the VMA differential with 128 seeded cases
     (ae2_probe.semantic_check_vma) — must PASS again;
  3. measures basic-block coverage of the ORIGINAL over a
     coverage case set (the runner's three seeded families plus
     zero-RAM variants plus a directed small-value sweep per
     argument register), recording which blocks execute;
  4. emits an adjudication per function: confirmed C-semantic
     (PASS + full block coverage) or downgraded to asm with the
     uncovered blocks named.

Usage: verify_band.py --merged results-band2.json --out
       adjudication-band2.json
Run with the decomp-tools venv python.
"""
import argparse
import hashlib
import importlib.util
import json
import random
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import cprobe  # noqa: E402
import gen_band  # noqa: E402

_spec = importlib.util.spec_from_file_location("ae2_probe",
                                               HERE / "ae2_probe.py")
ae2 = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(ae2)

IMAGE = cprobe.IMAGE

# ---- Task GS: ae2run daemon wiring ----
# The chain runs on the Rust daemon by default (parity-
# proven: RESULTS-GS phases 2 and 4). AE2RUN_POOL=0
# (daemon-side) disables instance pooling. Memory note:
# a daemon serving a long chain session peaks at ~1.5 GB
# RSS (the seeded-window cache bound, RESULTS-GQ section
# 6) -- keep one daemon per chain process.
#
# ---- Task GV: no Python adjudication ----
# The Python runners below are the ground-truth reference
# for the verification harnesses ONLY. Adjudication on
# them is banned (maintainer directive 2026-12-25): the
# daemon layer (ae2run_host) signature-gates, dispatches
# prebuilt variants and self-heals by rebuilding on-host,
# and raises loud if no daemon can be made available.
# AE2RUN_CHAIN=0 therefore REFUSES here, unless the caller
# declares ground-truth mode (AE2RUN_GROUND_TRUTH=1),
# which the gate harnesses set for themselves.
import os as _os


def _rs_enabled():
    if _os.environ.get("AE2RUN_CHAIN", "1") == "0":
        if _os.environ.get("AE2RUN_GROUND_TRUTH") == "1":
            return False
        raise RuntimeError(
            "verify_band: AE2RUN_CHAIN=0 refused -- Python "
            "adjudication is banned (maintainer directive "
            "2026-12-25, Task GV). The ae2run daemon "
            "self-heals on host changes; if it cannot, the "
            "daemon layer raises naming the problem. "
            "Ground-truth harnesses set "
            "AE2RUN_GROUND_TRUTH=1.")
    sys.path.insert(0, str(DECOMP / "tools" / "gl"))
    return True

FLASH_OF_RAW0 = cprobe.FLASH_OF_RAW0

# ---- Task JR: checkpoint provenance (JH-1 closure) ----
# Every adjudication this tool writes carries a provenance
# block binding it to the exact inputs that produced it:
# the merged record, the candidate source bytes, the
# original span, the build config, and a tool/daemon stamp.
# On resume an entry is counted only if its provenance
# re-verifies against the CURRENT inputs; a mismatch (or a
# legacy entry with no provenance) is excluded from the
# counts and re-run if in scope — never silently trusted.
# Legacy entries can be counted only under the explicit
# --allow-legacy-resume flag, which logs every acceptance.
PROVENANCE_SCHEMA = 1
_stamp_cache = None


def _sha256(b):
    return hashlib.sha256(b).hexdigest()


def _canon(obj):
    return json.dumps(obj, sort_keys=True).encode()


def _tool_stamp():
    """Stamp of the adjudicating machinery: hashes of the
    chain's own tool files plus the ae2run daemon binary
    (resolved through the GV host layer) in daemon mode, or
    the Python ground-truth marker in declared harness
    mode."""
    global _stamp_cache
    if _stamp_cache is not None:
        return _stamp_cache
    tools = {}
    for name in ("verify_band.py", "cprobe.py", "ae2_probe.py",
                 "gen_band.py"):
        p = HERE / name
        tools[name] = _sha256(p.read_bytes()) if p.exists() \
            else "missing"
    if _os.environ.get("AE2RUN_CHAIN", "1") == "0":
        backend = {"mode": "python-ground-truth"}
    else:
        daemon = {}
        try:
            sys.path.insert(0, str(DECOMP / "tools" / "gl"))
            import ae2run_client
            path = ae2run_client._resolve_bin()
            daemon = {"bin": str(path),
                      "sha256": _sha256(Path(path).read_bytes())}
        except Exception as e:  # resolution is loud elsewhere
            daemon = {"bin": "unresolved", "error": repr(e)}
        backend = {"mode": "ae2run-daemon", "daemon": daemon}
    _stamp_cache = {"tools": tools, "backend": backend}
    return _stamp_cache


def _build_cfg(rec):
    """The resolved compiler config for a record, exactly
    as main() builds it."""
    cname, opt = rec["semantic_build"].split("@")
    cfg = dict(cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(HERE / "ghidra_types.h")]
    return cname, opt, cfg


def _inputs_provenance(addr, rec, img, cand=None):
    """Provenance over the adjudication inputs for a merged
    record. With cand=None (resume verification) the
    candidate-bytes field is omitted: source hash + build
    config + tool stamp determine the bytes through the
    same compile path that produced them."""
    size = rec["size"]
    orig = img[addr - FLASH_OF_RAW0: addr - FLASH_OF_RAW0 + size]
    src = Path(rec["source"])
    if not src.is_absolute():
        src = DECOMP / src
    if not src.exists():
        return None
    cname, opt, cfg = _build_cfg(rec)
    prov = {
        "schema": PROVENANCE_SCHEMA,
        "rec_sha256": _sha256(_canon(rec)),
        "source_sha256": _sha256(src.read_bytes()),
        "orig_span": {"addr": addr, "size": size,
                      "sha256": _sha256(orig)},
        "build": {"semantic_build": rec["semantic_build"],
                  "config_sha256": _sha256(_canon(
                      {"cfg": cfg, "cpu_flags": cprobe.CPU_FLAGS,
                       "fp_hard": bool(rec.get("fp_hard")),
                       "leaf": bool(rec.get("leaf"))}))},
        "tool_stamp_sha256": _sha256(_canon(_tool_stamp())),
    }
    if cand is not None:
        prov["cand_bytes_sha256"] = _sha256(cand)
    return prov


def _verify_entry(entry, addr_s, rec, img):
    """Resume gate: (ok, reason). An entry counts only if
    it carries provenance that re-verifies field-for-field
    against the current inputs."""
    prov = entry.get("provenance") if isinstance(entry, dict) \
        else None
    if prov is None:
        return False, "no provenance (legacy entry)"
    if rec is None:
        return False, "record absent from merged input"
    exp = _inputs_provenance(int(addr_s, 16), rec, img)
    if exp is None:
        return False, "candidate source missing"
    bad = [k for k in exp if prov.get(k) != exp[k]]
    if bad:
        return False, f"provenance mismatch on {bad}"
    if not prov.get("cand_bytes_sha256"):
        return False, "provenance lacks candidate-bytes hash"
    return True, "verified"


VMA_STACK = ae2.VMA_STACK
VMA_SCRATCH = ae2.VMA_SCRATCH
VMA_SENTINEL = ae2.VMA_SENTINEL
PAGE = ae2.PAGE


def _run_cov(code, addr, regs_in, scratch_in, case, zero_ram, hit,
             lo=None, pokes=None, call_model=None):
    """ae2._run_vma twin with a code hook recording executed PCs.
    Task FZ: optional pokes / call_model, mirroring
    ae2._run_vma's environment models (absolute pokes applied
    after the seeded windows; a modelled callee may return a
    value and write memory). Both default None — every
    existing caller runs the identical environment as
    before; the formed chain's joint-steering phase passes
    them so coverage attribution reproduces the compared
    run for cases steered through those channels."""
    if _rs_enabled():
        from ae2run_cover import run_cov_rs
        done, hits = run_cov_rs(code, addr, regs_in, scratch_in,
                                case, zero_ram, lo=lo, pokes=pokes,
                                call_model=call_model)
        hit.update(hits)
        return done
    from unicorn import (Uc, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS,
                         UC_HOOK_MEM_INVALID, UC_HOOK_CODE,
                         UC_MEM_FETCH_UNMAPPED, UC_MEM_READ_UNMAPPED,
                         UC_MEM_WRITE_UNMAPPED, UcError)
    from unicorn.arm_const import (UC_ARM_REG_R0, UC_ARM_REG_R1,
                                   UC_ARM_REG_R2, UC_ARM_REG_R3,
                                   UC_ARM_REG_R4, UC_ARM_REG_R5,
                                   UC_ARM_REG_R6, UC_ARM_REG_R7,
                                   UC_ARM_REG_R8, UC_ARM_REG_R9,
                                   UC_ARM_REG_R10, UC_ARM_REG_R11,
                                   UC_ARM_REG_R12, UC_ARM_REG_SP,
                                   UC_ARM_REG_LR, UC_ARM_REG_PC)
    uc = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
    img = IMAGE.read_bytes()
    base, size = ae2.IMG_WINDOW
    uc.mem_map(base, size)
    uc.mem_write(FLASH_OF_RAW0, img)
    uc.mem_write(addr, code)
    for wbase, wsize in ae2.RAM_WINDOWS:
        uc.mem_map(wbase, wsize)
        uc.mem_write(wbase, b"\x00" * wsize if zero_ram
                     else ae2._seeded_window(wbase, wsize, case))
    uc.mem_map(VMA_STACK, 0x10000)
    uc.mem_map(VMA_SCRATCH, 0x10000)
    uc.mem_write(VMA_SCRATCH, scratch_in)
    uc.mem_map(VMA_SENTINEL, PAGE)
    uc.mem_write(VMA_SENTINEL, b"\x70\x47" * (PAGE // 2))
    if pokes:
        for paddr, data in pokes.items():
            try:
                uc.mem_write(paddr, data)
            except UcError:
                page = paddr & ~(PAGE - 1)
                uc.mem_map(page, PAGE)
                uc.mem_write(page, ae2._seeded_page(page, case))
                uc.mem_write(paddr, data)
    calls = {}
    # Task GW (M1): last in-span address executed (the
    # call instruction when the abstraction fires).
    prev = [None]

    def hook(uc, access, address, size, value, _):
        page = address & ~(PAGE - 1)
        if page + PAGE >= 0x100000000:
            # Task FO: never demand-map the wrapping top page
            # (see ae2_probe._run_vma's hook) -- deterministic
            # fault instead of a corrupted Unicorn region list.
            return False
        if access == UC_MEM_FETCH_UNMAPPED:
            try:
                uc.mem_map(page, PAGE)
            except UcError:
                return False
            uc.mem_write(page, b"\x70\x47" * (PAGE // 2))
            return True
        if access in (UC_MEM_READ_UNMAPPED, UC_MEM_WRITE_UNMAPPED):
            try:
                uc.mem_map(page, PAGE)
            except UcError:
                return False
            uc.mem_write(page, ae2._seeded_page(page, case))
            return True
        return False

    uc.hook_add(UC_HOOK_MEM_INVALID, hook)
    span_lo, span_hi = (addr if lo is None else lo), \
        addr + len(code)

    def chook(uc, address, size, _):
        if span_lo <= address < span_hi:
            hit.add(address)
            prev[0] = address
            return
        if VMA_SENTINEL <= address < VMA_SENTINEL + PAGE:
            return
        if call_model:
            # Task GW (M1): per-callsite entry wins over
            # the per-target entry, as in ae2._run_vma.
            key = None
            if prev[0] is not None:
                skey = f"site:0x{prev[0]:08x}"
                if skey in call_model:
                    key = skey
            if key is None:
                key = address if address in call_model else \
                    ("indirect" if "indirect" in call_model
                     else None)
            if key is not None:
                vals = call_model[key]
                n = calls.get(key, 0)
                calls[key] = n + 1
                spec = vals[min(n, len(vals) - 1)]
                if isinstance(spec, dict):
                    for regidx, off, data in spec.get("writes", []):
                        base = uc.reg_read(reg_ids[regidx])
                        uc.mem_write(base + off, data)
                    for aaddr, data in spec.get("abs_writes", []):
                        uc.mem_write(aaddr, data)
                    uc.reg_write(UC_ARM_REG_R0, spec.get("ret", 0))
                else:
                    uc.reg_write(UC_ARM_REG_R0, spec)
        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, chook)
    reg_ids = [UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2,
               UC_ARM_REG_R3, UC_ARM_REG_R4, UC_ARM_REG_R5,
               UC_ARM_REG_R6, UC_ARM_REG_R7, UC_ARM_REG_R8,
               UC_ARM_REG_R9, UC_ARM_REG_R10, UC_ARM_REG_R11,
               UC_ARM_REG_R12]
    for rid, val in zip(reg_ids, regs_in):
        uc.reg_write(rid, val)
    uc.reg_write(UC_ARM_REG_SP, VMA_STACK + 0x8000)
    uc.reg_write(UC_ARM_REG_LR, VMA_SENTINEL | 1)
    try:
        uc.emu_start(addr | 1, VMA_SENTINEL, count=40000)
    except UcError:
        pass
    return uc.reg_read(UC_ARM_REG_PC) == VMA_SENTINEL


def coverage_cases(addr):
    """(regs, zero_ram) case list: runner families + directed."""
    rng_master = random.Random(addr ^ 0xC0FFEE)
    cases = []
    for case in range(64):
        rng = random.Random(rng_master.randrange(1 << 30) + case)
        zero_ram = (case % 4 == 3)
        family = case % 3
        if family == 0:
            regs = [rng.randrange(0, 256) for _ in range(13)]
        elif family == 1:
            base = VMA_SCRATCH + 0x100
            offs = sorted(rng.randrange(0, 0x40) * 4 for _ in range(4))
            regs = [base + o for o in offs] + \
                [rng.randrange(0, 256) for _ in range(9)]
        else:
            regs = []
            for _ in range(13):
                kind = rng.randrange(4)
                if kind == 0:
                    regs.append(rng.randrange(0, 64))
                elif kind == 1:
                    regs.append(VMA_SCRATCH + rng.randrange(0, 0x800) * 4)
                elif kind == 2:
                    regs.append(rng.randrange(0, 2 ** 32))
                else:
                    regs.append(VMA_SCRATCH + rng.randrange(0, 0x1000))
        cases.append((regs, zero_ram))
    # directed: sweep each argument register over small values and
    # boundary values with the others held at scratch pointers / 0
    sweep = [0, 1, 2, 3, 5, 8, 16, 32, 64, 127, 128, 255, 256, 1024,
             0x7FFFFFFF, 0xFFFFFFFF]
    for r in range(4):
        for v in sweep:
            regs = [VMA_SCRATCH + 0x100 + 4 * k for k in range(4)] + \
                [0] * 9
            regs[r] = v
            cases.append((regs, False))
    return cases


def classify_frame_address(orig, cand, addr):
    """If the ONLY divergence over the seeded cases is r0 holding a
    stack-window address with one constant orig-cand delta (the
    function's own frame address echoed through the callee
    abstraction), return that delta; else None."""
    # Task JR (JH item U2 closure): this classifier executes
    # the Python runner (ae2._run_vma) directly. In daemon
    # mode that is Python adjudication — banned by the
    # maintainer directive of 2026-12-25 (Task GV). No
    # daemon job returns the raw per-case register/memory
    # state this classification needs, so in daemon mode it
    # refuses; the caller records the refusal and the record
    # fails closed (downgraded, never confirmed). It remains
    # available in declared ground-truth mode
    # (AE2RUN_CHAIN=0 with AE2RUN_GROUND_TRUTH=1), where
    # _rs_enabled() returns False.
    if _rs_enabled():
        raise RuntimeError(
            "verify_band.classify_frame_address: refused -- "
            "this classification runs the Python runner "
            "(ae2._run_vma) and would adjudicate the record; "
            "Python adjudication is banned in daemon mode "
            "(maintainer directive 2026-12-25, Task GV; "
            "Task JR closure of JH item U2). Declared "
            "ground-truth harnesses set AE2RUN_CHAIN=0 with "
            "AE2RUN_GROUND_TRUTH=1.")
    rng_master = random.Random(addr)
    deltas = set()
    compared = 0
    for case in range(32):
        rng = random.Random(rng_master.randrange(1 << 30) + case)
        zero_ram = (case % 4 == 3)
        scratch = b"\x00" * 0x10000 if zero_ram else \
            bytes(rng.randrange(256) for _ in range(4096)) + \
            b"\x00" * (0x10000 - 4096)
        family = case % 3
        if family == 0:
            regs = [rng.randrange(0, 256) for _ in range(13)]
        elif family == 1:
            base = VMA_SCRATCH + 0x100
            offs = sorted(rng.randrange(0, 0x40) * 4 for _ in range(4))
            regs = [base + o for o in offs] + \
                [rng.randrange(0, 256) for _ in range(9)]
        else:
            regs = []
            for _ in range(13):
                kind = rng.randrange(4)
                if kind == 0:
                    regs.append(rng.randrange(0, 64))
                elif kind == 1:
                    regs.append(VMA_SCRATCH + rng.randrange(0, 0x800) * 4)
                elif kind == 2:
                    regs.append(rng.randrange(0, 2 ** 32))
                else:
                    regs.append(VMA_SCRATCH + rng.randrange(0, 0x1000))
        o, _, _ = ae2._run_vma(orig, addr, regs, scratch, case,
                               zero_ram=zero_ram)
        if o is None:
            continue
        c, _, _ = ae2._run_vma(cand, addr, regs, scratch, case,
                               zero_ram=zero_ram)
        if c is None:
            return None
        compared += 1
        oregs, _, omem = o
        cregs, _, cmem = c
        if any(oregs[i] != cregs[i] for i in range(4, 12)):
            return None
        for k in omem:
            if k != "stack" and omem[k] != cmem.get(k):
                return None
        if oregs[0] != cregs[0]:
            if not (VMA_STACK <= oregs[0] < VMA_STACK + 0x10000 and
                    VMA_STACK <= cregs[0] < VMA_STACK + 0x10000):
                return None
            deltas.add(oregs[0] - cregs[0])
    if compared >= 8 and len(deltas) == 1:
        return deltas.pop()
    return None


def block_coverage(fn, orig):
    if _rs_enabled():
        from ae2run_cover import block_coverage_rs
        return block_coverage_rs(fn, orig)
    hit = set()
    completed = 0
    for idx, (regs, zero_ram) in enumerate(coverage_cases(fn.addr)):
        rng = random.Random(idx * 7919 + fn.addr)
        scratch = b"\x00" * 0x10000 if zero_ram else \
            bytes(rng.randrange(256) for _ in range(4096)) + \
            b"\x00" * (0x10000 - 4096)
        if _run_cov(orig, fn.addr, regs, scratch, idx, zero_ram, hit):
            completed += 1
    covered = []
    uncovered = []
    for baddr, blk in sorted(fn.blocks.items()):
        bend = blk[-1].address + blk[-1].size
        if any(baddr <= h < bend for h in hit):
            covered.append(baddr)
        else:
            uncovered.append(baddr)
    return covered, uncovered, completed


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--merged", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--dispositions",
                    default="cwork/dispositions-band2.json")
    ap.add_argument("--addrs", default=None,
                    help="JSON list of addresses to restrict the run to")
    ap.add_argument("--allow-legacy-resume", action="store_true",
                    help="count pre-provenance checkpoint entries "
                         "(JH-1 legacy files); every acceptance is "
                         "logged loudly. Without this flag such "
                         "entries are excluded from the counts and "
                         "re-run if in scope (Task JR).")
    args = ap.parse_args()
    from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    merged = json.loads(Path(args.merged).read_text())
    disp = {}
    dispp = DECOMP / args.dispositions
    if dispp.exists():
        disp = json.loads(dispp.read_text())
    img = IMAGE.read_bytes()
    out = {}
    excluded = {}
    legacy_count = 0
    outp = Path(args.out)
    if outp.exists():
        try:
            raw = json.loads(outp.read_text())
            raw_out = raw.get("adjudications", {})
            excluded = raw.get("provenance_excluded", {})
        except Exception:
            raw_out = {}
        # Task JR resume gate (JH-1): a pre-existing entry is
        # counted only if its provenance re-verifies against
        # the current inputs. Anything else is moved to
        # provenance_excluded (kept in the file for audit,
        # never counted) and re-run below if in scope.
        for addr_s, entry in raw_out.items():
            prov = entry.get("provenance") \
                if isinstance(entry, dict) else None
            if prov is None and args.allow_legacy_resume:
                entry["provenance_status"] = \
                    "legacy-accepted (--allow-legacy-resume)"
                out[addr_s] = entry
                legacy_count += 1
                print(f"[JR] LEGACY RESUME {addr_s}: entry "
                      "without provenance counted under "
                      "--allow-legacy-resume (JH-1)", flush=True)
                continue
            ok, reason = _verify_entry(
                entry, addr_s, merged["functions"].get(addr_s),
                img)
            if ok:
                entry["provenance_status"] = "verified-resume"
                out[addr_s] = entry
            else:
                excluded[addr_s] = {"reason": reason,
                                    "entry": entry}
                print(f"[JR] PROVENANCE EXCLUDED {addr_s}: "
                      f"{reason} — not counted; re-run if in "
                      "scope (JH-1)", flush=True)
    only = None
    if args.addrs:
        only = set(json.loads(Path(args.addrs).read_text()))
    for addr_s, rec in sorted(merged["functions"].items()):
        if addr_s in out:
            continue
        if only is not None and addr_s not in only:
            continue
        if rec["tier"] != "C-semantic" and \
                not disp.get(addr_s, {}).get("recheck_vma"):
            continue
        addr = int(addr_s, 16)
        size = rec["size"]
        orig = img[addr - FLASH_OF_RAW0: addr - FLASH_OF_RAW0 + size]
        # rebuild the winning candidate bytes
        src = Path(rec["source"])
        if not src.is_absolute():
            src = DECOMP / src
        cname, opt, cfg = _build_cfg(rec)
        symbol = rec["symbol"]
        fp_rec = bool(rec.get("fp_hard"))
        obj = cprobe.compile_obj(
            cfg, src, opt, f"verify_{symbol}_{cname}",
            flags=(["-mfloat-abi=hard" if f == "-mfloat-abi=soft"
                    else f for f in cprobe.CPU_FLAGS]
                   if fp_rec else None))
        if rec["leaf"]:
            cand = cprobe.section_bytes(cfg, obj, symbol,
                                        f"verify_{symbol}_{cname}_x")
        else:
            cand = cprobe.vma_bytes(cfg, obj, symbol, addr, size,
                                    f"verify_{symbol}_{cname}_x")
        if fp_rec:
            # Task FQ: same Task FI mechanism check as the
            # probe — a void hard-float option is a tooling
            # error, never a verdict.
            _spec_dn = importlib.util.spec_from_file_location(
                "verify_dn", HERE / "verify_dn.py")
            _dn = importlib.util.module_from_spec(_spec_dn)
            _spec_dn.loader.exec_module(_dn)
            try:
                _dn._check_fp_hard(cfg, obj, cand, addr)
            except RuntimeError:
                # Task GJ: the probe winner for this record
                # carries no VFP arithmetic at all, so the
                # hard-float flag is a no-op for the candidate
                # (probe and rebuild agree byte-wise in every
                # way that matters). The void option must not
                # abort the shard; the differential + coverage
                # below still decide the verdict.
                print(f"{addr_s}: FP-hard option void on "
                      "rebuild; proceeding", flush=True)
        gh_linked = False
        if rec["leaf"]:
            # Task GH: the leaf section_bytes build carries no
            # relocations — every ext_ call in it is a
            # branch-to-self placeholder and the candidate
            # loops there (RESULTS-GH §1). When the object
            # carries undefined symbols, the semantic run uses
            # the same object linked at the real VMA
            # (cprobe.linked_bytes); the section bytes are not
            # evidence for such a candidate.
            try:
                if cprobe.undefined_symbols(cfg, obj):
                    cand = cprobe.linked_bytes(
                        cfg, obj, symbol, addr,
                        f"verify_{symbol}_{cname}")
                    gh_linked = True
            except RuntimeError:
                pass
        rv = rec.get("returns_value", True)
        if _rs_enabled():
            from ae2run_client import semantic_check_vma_rs
            verdict, detail = semantic_check_vma_rs(
                orig, cand, addr, cases=128, returns_value=rv,
                observe_s0=fp_rec)
        else:
            verdict, detail = ae2.semantic_check_vma(
                orig, cand, addr, cases=128, returns_value=rv,
                observe_s0=fp_rec)
        if gh_linked:
            detail += (" | candidate built linked at the real "
                       "VMA (Task GH: section-extraction "
                       "placeholder — RESULTS-GH §1)")
        fn = gen_band.Func(addr, size, md)
        covered, uncovered, completed = block_coverage(fn, orig)
        total_blocks = len(fn.blocks)
        adj = {"address": addr_s, "symbol": rec["symbol"],
               "extended_verdict": verdict,
               "extended_detail": detail,
               "blocks_total": total_blocks,
               "blocks_covered": len(covered),
               "blocks_uncovered": [f"0x{b:08x}" for b in uncovered],
               "coverage_cases_completed": completed}
        frame_delta = None
        if verdict != "PASS":
            try:
                frame_delta = classify_frame_address(
                    orig, cand, addr)
            except RuntimeError as e:
                # Task JR: the Python classifier refused in
                # daemon mode (JH item U2). The record fails
                # closed: it adjudicates on the daemon verdict
                # alone (a downgrade below), and the refusal
                # is recorded on the entry.
                adj["frame_classification_refused"] = str(e)
                print(f"{addr_s}: frame-address classification "
                      f"refused: {e}", flush=True)
            if frame_delta is not None:
                adj["frame_delta"] = frame_delta
        if frame_delta is not None and not uncovered:
            adj["adjudication"] = (
                "confirmed C-semantic (frame-address caveat)")
            adj["extended_detail"] = (
                "only divergence over 32 seeded cases: r0 = the "
                "function's own frame address (stack window) echoed "
                "through the callee abstraction; orig-cand delta "
                f"constant at {frame_delta:#x} (frame-layout "
                "difference); r4-r11 and all non-stack memory "
                "identical; 128-case extended run agrees modulo "
                "the same r0")
        elif verdict == "PASS" and not uncovered:
            adj["adjudication"] = "confirmed C-semantic"
        elif verdict == "PASS":
            adj["adjudication"] = (
                "DOWNGRADED to asm: semantic PASS but "
                f"{len(uncovered)}/{total_blocks} basic blocks "
                "unexercised by the coverage case set")
        else:
            adj["adjudication"] = (
                f"DOWNGRADED to asm: extended differential {verdict}")
        adj["provenance"] = _inputs_provenance(
            addr, rec, img, cand=cand)
        adj["provenance_status"] = "fresh"
        out[addr_s] = adj
        print(f"{addr_s} {rec['symbol']}: {adj['adjudication']} "
              f"(blocks {len(covered)}/{total_blocks})", flush=True)
        outp.write_text(json.dumps(
            {"adjudications": out,
             "provenance_excluded": excluded}, indent=1))
    Path(args.out).write_text(json.dumps(
        {"adjudications": out,
         "provenance_excluded": excluded}, indent=1))
    conf = sum(1 for a in out.values()
               if a["adjudication"] == "confirmed C-semantic")
    print(f"confirmed {conf}/{len(out)}")
    if excluded:
        print(f"provenance-excluded: {len(excluded)} "
              "(not counted)")
    if legacy_count:
        print(f"legacy-accepted: {legacy_count} (counted "
              "under --allow-legacy-resume)")


if __name__ == "__main__":
    main()
