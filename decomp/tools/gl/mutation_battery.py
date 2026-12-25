#!/usr/bin/env python3
"""GN mutation battery: systematic negative testing of the
ae2run Rust ports against the Python runners.

Python is the ground truth. For already-adjudicated records
(GL's parity sample), the candidate is mutated in ways that
change executed code (bit flips in executed instructions,
condition-code flips, NOP-outs, halfword swaps, immediate
bumps). Both runners must agree EXACTLY -- verdict + detail
string (the semantic detail names the first failing case),
and, for the semantic job, the full per-case outcome trace.
A mutant the Python runner convicts (verdict != PASS) is a
must-fail; a mutant it still passes is a control. Either
way, disagreement is a defect in the port.

Modes: semantic | pair | cover | robust. Each mode writes a
checkpointed results JSON and is resumable. Run with the
decomp-tools venv python.
"""
import hashlib
import json
import random
import subprocess
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CWORK = DECOMP / "cwork"
sys.path.insert(0, str(CWORK / "tools"))
sys.path.insert(0, str(DECOMP / "tools"))
sys.path.insert(0, str(HERE))

import parity as gl_parity  # noqa: E402  (recorder + sample + Daemon)
import ae2_probe as ae2  # noqa: E402
import gen_band  # noqa: E402
import itstate_fix  # noqa: E402
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS  # noqa: E402

import os as _os
# Gate harness (Task GV): the Python runners are the
# ground-truth reference for this harness's comparisons,
# so it self-declares ground-truth mode -- the only mode
# in which the chain modules will run Python (adjudication
# on them is banned; see verify_band._rs_enabled).
_os.environ.setdefault("AE2RUN_CHAIN", "0")
_os.environ.setdefault("AE2RUN_GROUND_TRUTH", "1")


CASES = 32  # semantic_check_vma's own default check size


def gen_cases(addr, n):
    """semantic_check_vma's case generation, verbatim."""
    master = random.Random(addr)
    out = []
    for case in range(n):
        rng = random.Random(master.randrange(1 << 30) + case)
        zero_ram = (case % 4 == 3)
        scratch = b"\x00" * 0x10000 if zero_ram else \
            bytes(rng.randrange(256) for _ in range(4096)) + \
            b"\x00" * (0x10000 - 4096)
        family = case % 3
        if family == 0:
            regs = [rng.randrange(0, 256) for _ in range(13)]
        elif family == 1:
            base = ae2.VMA_SCRATCH + 0x100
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
                    regs.append(ae2.VMA_SCRATCH + rng.randrange(0, 0x800) * 4)
                elif kind == 2:
                    regs.append(rng.randrange(0, 2 ** 32))
                else:
                    regs.append(ae2.VMA_SCRATCH + rng.randrange(0, 0x1000))
        out.append((regs, scratch, zero_ram))
    return out


def decode_map(code, addr, md):
    """offset -> (size, first halfword) for each instruction."""
    out = {}
    for ins in md.disasm(code, addr):
        out[ins.address - addr] = (ins.size,
                                   int.from_bytes(ins.bytes[:2], "little"))
    return out


def executed_offsets(code, addr, cases):
    """PC offsets the candidate executes, via the Rust cover
    job over the semantic case set (hit union)."""
    import ae2run_cover
    hits = set()
    for regs, scratch, zr in cases:
        done, h = ae2run_cover.run_cov_rs(code, addr, regs, scratch,
                                          0, zr)
        hits |= {x - addr for x in h}
    return hits


def make_mutants(cand, addr, dmap, hits, rng, want=12):
    """Deterministic mutant set over executed instructions."""
    exec_offs = sorted(o for o in dmap if o in hits)
    if not exec_offs:
        exec_offs = sorted(dmap)
    muts = []
    seen = {hashlib.sha256(cand).digest()}

    def add(op, off, fn):
        b = bytearray(cand)
        fn(b, off)
        b = bytes(b)
        h = hashlib.sha256(b).digest()
        if h not in seen:
            seen.add(h)
            muts.append({"op": op, "off": off, "bytes": b})

    order = exec_offs[:]
    rng.shuffle(order)
    for off in order:
        if len(muts) >= want:
            break
        size, hw = dmap[off]
        add("bitflip_first", off,
            lambda b, o: b.__setitem__(o, b[o] ^ (1 << rng.randrange(8))))
        if len(muts) >= want:
            break
        add("bitflip_last", off,
            lambda b, o, s=size: b.__setitem__(o + s - 1,
                                              b[o + s - 1] ^ (1 << rng.randrange(8))))
        if len(muts) >= want:
            break
        if hw & 0xF000 == 0xD000 and (hw >> 8) & 0xF < 0xE:
            add("cond_flip", off,
                lambda b, o: b.__setitem__(o + 1, b[o + 1] ^ 0x01))
        elif size == 2:
            add("nop_out", off,
                lambda b, o: b.__setitem__(slice(o, o + 2), b"\x00\xbf"))
        elif size == 4:
            def swap(b, o):
                b[o:o + 4] = b[o + 2:o + 4] + b[o:o + 2]
            add("swap_hw", off, swap)
        if len(muts) >= want:
            break
        add("imm_bump", off,
            lambda b, o: b.__setitem__(o, (b[o] + 1) & 0xFF))
    return muts


def load_results(name):
    p = HERE / name
    if p.exists():
        return json.loads(p.read_text())
    return []


def save_results(name, rows):
    (HERE / name).write_text(json.dumps(rows, indent=1))


# ---------------- semantic mode ----------------

def run_semantic():
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    sample = gl_parity.build_sample(14)[:24]
    rows = load_results("mutation-results.json")
    done = {(r["address"], r["mutant"]) for r in rows}
    daemon = gl_parity.Daemon()
    cases_list = None
    for rec in sample:
        addr = int(rec["address"], 16)
        try:
            orig, cand, rv, fp = gl_parity.build_cand(rec, md)
        except Exception as e:
            print(f"{rec['address']}: build failed {e}", flush=True)
            continue
        cases_list = gen_cases(addr, CASES)
        hits = executed_offsets(cand, addr, cases_list)
        dmap = decode_map(cand, addr, md)
        rng = random.Random(addr ^ 0x6D75)
        muts = make_mutants(cand, addr, dmap, hits, rng, want=10)
        print(f"{rec['address']} {rec['cls']}: {len(muts)} mutants "
              f"({len(hits)} executed offs)", flush=True)
        for mi, m in enumerate(muts):
            key = (rec["address"], mi)
            if key in done:
                continue
            mut = m["bytes"]
            gl_parity._pending.clear()
            gl_parity._case_outcomes.clear()
            gl_parity._cmp_regs.clear()
            gl_parity._cmp_regs.extend(([0] if rv else [])
                                       + list(range(4, 12)))
            gl_parity._observe_s0 = fp
            row = {"address": rec["address"], "cls": rec["cls"],
                   "mutant": mi, "op": m["op"], "off": m["off"]}
            try:
                t0 = time.perf_counter()
                pv, pd = ae2.semantic_check_vma(
                    orig, mut, addr, cases=CASES, returns_value=rv,
                    observe_s0=fp)
                row["py_s"] = round(time.perf_counter() - t0, 2)
                py_cases = gl_parity.reconstruct(orig, mut, rv, fp)
                job = {"id": f"{rec['address']}-{mi}",
                       "orig": orig.hex(), "cand": mut.hex(),
                       "addr": addr, "cases": CASES,
                       "returns_value": rv, "observe_s0": fp,
                       "trace": True,
                       "it_arms_orig": sorted(
                           itstate_fix.it_arm_addresses(orig, addr)),
                       "it_arms_cand": sorted(
                           itstate_fix.it_arm_addresses(mut, addr))}
                if addr in gen_band.ENTRY_REGS:
                    job["entry_regs_addr"] = gen_band.ENTRY_REGS_ADDR
                r = daemon.job(job)
                row.update({"py_verdict": pv, "rs_verdict": r["verdict"],
                            "py_detail": pd, "rs_detail": r["detail"],
                            "rs_ms": r["elapsed_ms"]})
                mism = []
                if pv != r["verdict"]:
                    mism.append("verdict")
                if pd != r["detail"]:
                    mism.append("detail")
                rc = r.get("cases", [])
                if len(py_cases) != len(rc):
                    mism.append(f"case-count {len(py_cases)} vs {len(rc)}")
                else:
                    for a, b in zip(py_cases, rc):
                        for k in ("case", "outcome", "o_regs", "c_regs",
                                  "o_sp", "c_sp", "mem_diff_keys"):
                            if a[k] != b[k]:
                                mism.append(f"case {a['case']} field {k}")
                                break
                row["mismatches"] = mism
            except Exception as e:
                row["error"] = f"{type(e).__name__}: {e}"
            rows.append(row)
            save_results("mutation-results.json", rows)
            print(f"  m{mi} {m['op']}@{m['off']}: "
                  f"{row.get('py_verdict')} vs {row.get('rs_verdict')} "
                  f"mism={row.get('mismatches')} err={row.get('error')}",
                  flush=True)
    bad = [r for r in rows if r.get("mismatches") or r.get("error")]
    conv = [r for r in rows if r.get("py_verdict") not in (None, "PASS")]
    print(f"semantic battery: {len(rows)} mutants, {len(conv)} "
          f"python-convicted, {len(bad)} disagreements")


# ---------------- pair mode ----------------

def run_pair():
    import ft_formed
    from ae2run_formed import run_case_rs
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    sample = gl_parity.build_sample(14)[:8]
    rows = load_results("mutation-pair-results.json")
    done = {(r["address"], r["mutant"], r["case"]) for r in rows}
    for rec in sample:
        addr = int(rec["address"], 16)
        try:
            orig, cand, rv, fp = gl_parity.build_cand(rec, md)
        except Exception as e:
            print(f"{rec['address']}: build failed {e}", flush=True)
            continue
        cases = gen_cases(addr, 8)
        hits = executed_offsets(cand, addr, cases)
        dmap = decode_map(cand, addr, md)
        rng = random.Random(addr ^ 0x9A17)
        muts = make_mutants(cand, addr, dmap, hits, rng, want=5)
        print(f"{rec['address']}: {len(muts)} pair mutants", flush=True)
        for mi, m in enumerate(muts):
            for ci, (regs, scratch, zr) in enumerate(cases):
                if (rec["address"], mi, ci) in done:
                    continue
                row = {"address": rec["address"], "mutant": mi,
                       "op": m["op"], "off": m["off"], "case": ci}
                try:
                    ps, pd = ft_formed.run_case(
                        orig, m["bytes"], addr, regs, scratch, None, ci)
                    rs, rd = run_case_rs(
                        orig, m["bytes"], addr, regs, scratch, None, ci,
                        frame_relativize=ft_formed.FRAME_RELATIVIZE,
                        entry_apsr=ft_formed.ENTRY_APSR)
                    row.update({"py": [ps, pd], "rs": [rs, rd],
                                "mismatches": [] if (ps, pd) == (rs, rd)
                                else ["status/detail"]})
                except Exception as e:
                    row["error"] = f"{type(e).__name__}: {e}"
                rows.append(row)
                save_results("mutation-pair-results.json", rows)
        n = len([r for r in rows if r["address"] == rec["address"]])
        bad = [r for r in rows if r.get("mismatches") or r.get("error")]
        print(f"  {rec['address']}: {n} case-rows, "
              f"cumulative disagreements {len(bad)}", flush=True)
    bad = [r for r in rows if r.get("mismatches") or r.get("error")]
    print(f"pair battery: {len(rows)} case-rows, "
          f"{len(bad)} disagreements")


# ---------------- cover mode ----------------

def run_cover():
    import verify_band as vb
    from ae2run_cover import run_cov_rs
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    sample = gl_parity.build_sample(14)[:8]
    rows = load_results("mutation-cover-results.json")
    done = {(r["address"], r["mutant"], r["case"]) for r in rows}
    for rec in sample:
        addr = int(rec["address"], 16)
        try:
            orig, cand, rv, fp = gl_parity.build_cand(rec, md)
        except Exception as e:
            print(f"{rec['address']}: build failed {e}", flush=True)
            continue
        cases = gen_cases(addr, 16)
        hits = executed_offsets(cand, addr, cases)
        dmap = decode_map(cand, addr, md)
        rng = random.Random(addr ^ 0xC0FE)
        muts = make_mutants(cand, addr, dmap, hits, rng, want=5)
        print(f"{rec['address']}: {len(muts)} cover mutants", flush=True)
        for mi, m in enumerate(muts):
            for ci, (regs, scratch, zr) in enumerate(cases):
                if (rec["address"], mi, ci) in done:
                    continue
                row = {"address": rec["address"], "mutant": mi,
                       "op": m["op"], "off": m["off"], "case": ci}
                try:
                    hit = set()
                    pc = vb._run_cov(m["bytes"], addr, regs, scratch,
                                     ci, zr, hit)
                    py = (bool(pc), sorted(hit))
                    rc, rh = run_cov_rs(m["bytes"], addr, regs, scratch,
                                        ci, zr)
                    rs = (bool(rc), sorted(rh))
                    row.update({"py_completed": py[0],
                                "rs_completed": rs[0],
                                "py_hits": len(py[1]),
                                "rs_hits": len(rs[1]),
                                "mismatches": [] if py == rs
                                else ["completed/hits"]})
                except Exception as e:
                    row["error"] = f"{type(e).__name__}: {e}"
                rows.append(row)
                save_results("mutation-cover-results.json", rows)
        bad = [r for r in rows if r.get("mismatches") or r.get("error")]
        print(f"  {rec['address']}: cumulative disagreements "
              f"{len(bad)}", flush=True)
    bad = [r for r in rows if r.get("mismatches") or r.get("error")]
    print(f"cover battery: {len(rows)} case-rows, "
          f"{len(bad)} disagreements")


if __name__ == "__main__":
    mode = sys.argv[1] if len(sys.argv) > 1 else "semantic"
    {"semantic": run_semantic, "pair": run_pair,
     "cover": run_cover}[mode]()
