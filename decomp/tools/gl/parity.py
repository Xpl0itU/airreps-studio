#!/usr/bin/env python3
"""GL A/B parity: Python ae2_probe.semantic_check_vma (the real
function, with _run_vma wrapped by a recorder) vs the Rust
ae2run daemon, over adjudicated records. Verdict, detail string
and per-case outcomes (outcome class, exit regs, SP, differing
memory keys) must match exactly.

Writes parity-results.json incrementally. Run with the
decomp-tools venv python.
"""
import json
import subprocess
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CWORK = DECOMP / "cwork"
sys.path.insert(0, str(CWORK / "tools"))
sys.path.insert(0, str(DECOMP / "tools"))

import cprobe  # noqa: E402
import gen_band  # noqa: E402
import itstate_fix  # noqa: E402
import ae2_probe as ae2  # noqa: E402
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS  # noqa: E402

BIN = DECOMP / "tools" / "ae2run" / "target" / "release" / "ae2run"
IMG = cprobe.IMAGE.read_bytes()

# ---------------- recorder around the real _run_vma ----------------
# Runs are classified pairwise as they complete (orig then cand)
# so at most one 12 MB snapshot is ever held.
_pending = {}
_case_outcomes = []
_cmp_regs = []
_observe_s0 = False
_sp_shift = 0
_orig_run_vma = ae2._run_vma


def _classify_pair(o_run, c_run):
    o = o_run["res"]
    c = (c_run["res"][0], c_run["res"][1] - _sp_shift, c_run["res"][2])
    o_mem = {k: v for k, v in o[2].items() if k != "stack"}
    c_mem = {k: v for k, v in c[2].items() if k != "stack"}
    keys = [k for k in o_mem if o_mem.get(k) != c_mem.get(k)]
    keys += [k for k in c_mem if k not in o_mem]
    diffs = [r for r in _cmp_regs if o[0][r] != c[0][r]]
    outcome = "pass"
    if diffs or o[1] != c[1] or o_mem != c_mem:
        outcome = "fail"
    elif _observe_s0 and o_run["s0"] != c_run["s0"]:
        outcome = "fail"
        keys = []
    return {"case": o_run["case"], "outcome": outcome,
            "o_regs": list(o[0]), "c_regs": list(c[0]),
            "o_sp": o[1], "c_sp": c[1], "mem_diff_keys": keys}


def recording_run_vma(code, addr, regs_in, scratch_in, case, **kw):
    res, err, extra = _orig_run_vma(code, addr, regs_in, scratch_in,
                                    case, **kw)
    fp_box = kw.get("fp_box")
    run = {"case": case, "res": res,
           "s0": fp_box[-1] if fp_box else None}
    if "orig" not in _pending:
        if res is None:
            _case_outcomes.append(
                {"case": case, "outcome": "skip", "o_regs": None,
                 "c_regs": None, "o_sp": None, "c_sp": None,
                 "mem_diff_keys": []})
        else:
            _pending["orig"] = run
    else:
        o_run = _pending.pop("orig")
        if res is None:
            _case_outcomes.append(
                {"case": case, "outcome": "cand_inconclusive",
                 "o_regs": list(o_run["res"][0]), "c_regs": None,
                 "o_sp": o_run["res"][1], "c_sp": None,
                 "mem_diff_keys": []})
        else:
            _case_outcomes.append(_classify_pair(o_run, run))
    return res, err, extra


ae2._run_vma = recording_run_vma


def reconstruct(orig, cand, rv, observe_s0):
    return list(_case_outcomes)



# ---------------- sample ----------------
def build_sample(per_class):
    led = json.loads((DECOMP / "ledger.json").read_text())
    classes = {"byte": [], "sem": [], "partial": [], "nocomp": []}
    for pay_name in ("adjudication-gi.json", "adjudication-ge.json",
                     "adjudication-fz.json", "adjudication-fx.json",
                     "adjudication-gc.json", "adjudication-fq.json",
                     "adjudication-fr.json"):
        p = CWORK / pay_name
        if not p.exists():
            continue
        pay = json.loads(p.read_text())
        for addr, e in pay.items():
            src = e.get("probe_source") or e.get("source")
            if not src or addr not in led or not (DECOMP / src).exists():
                continue
            tier = e.get("probe_tier", "")
            formed = e.get("formed") or {}
            cls = None
            if tier == "C-byte":
                cls = "byte"
            elif tier == "C-semantic":
                cls = "sem"
            elif formed.get("comparable", 0) > 0 and \
                    formed.get("blocks_covered", 0) < formed.get("blocks_total", 0):
                cls = "partial"
            elif tier == "asm":
                cls = "nocomp"
            if cls and addr not in [r["address"] for r in classes[cls]]:
                classes[cls].append({
                    "address": addr, "source": src, "cls": cls,
                    "size": led[addr]["size"],
                    "build": e.get("probe_semantic_build") or "gcc13@-Os"})
    out, seen = [], set()
    for cls, rows in classes.items():
        for row in rows:
            if row["address"] in seen:
                continue
            seen.add(row["address"])
            out.append(row)
            if len([r for r in out if r["cls"] == cls]) >= per_class:
                break
    return out


def build_cand(rec, md):
    addr = int(rec["address"], 16)
    size = rec["size"]
    fn = gen_band.Func(addr, size, md)
    leaf = not fn.ext_calls and not any(
        (gen_band.base_mnemonic(i) == "bx" and
         gen_band.reg_idx(i, i.operands[0]) not in (14,)) or
        (gen_band.is_branch(i) and
         not (addr <= i.operands[-1].imm < addr + size))
        for blk in fn.blocks.values() for i in blk)
    rv = not gen_band.r0_dead_at_exits(fn)
    symbol = Path(rec["source"]).stem.split("__")[0]
    cname, opt = rec["build"].split("@")
    cfg = dict(cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(CWORK / "tools" / "ghidra_types.h")]
    src = DECOMP / rec["source"]
    fp_rec = addr in gen_band.FP_HARD
    flags = (["-mfloat-abi=hard" if f == "-mfloat-abi=soft" else f
              for f in cprobe.CPU_FLAGS] if fp_rec else None)
    obj = cprobe.compile_obj(cfg, src, opt, f"glpar_{symbol}_{cname}",
                             flags=flags)
    if leaf:
        if cprobe.undefined_symbols(cfg, obj):
            cand = cprobe.linked_bytes(cfg, obj, symbol, addr,
                                        f"glpar_{symbol}_{cname}_x")
        else:
            cand = cprobe.section_bytes(cfg, obj, symbol,
                                        f"glpar_{symbol}_{cname}_x")
    else:
        cand = cprobe.vma_bytes(cfg, obj, symbol, addr, size,
                                f"glpar_{symbol}_{cname}_x")
    orig = IMG[addr - cprobe.FLASH_OF_RAW0: addr - cprobe.FLASH_OF_RAW0 + size]
    return orig, cand, rv, fp_rec


class Daemon:
    def __init__(self):
        self.p = subprocess.Popen([str(BIN)], stdin=subprocess.PIPE,
                                  stdout=subprocess.PIPE, text=True)
        self.p.stdin.write(json.dumps(
            {"init_image_path": str(cprobe.IMAGE)}) + "\n")
        self.p.stdin.flush()
        self.p.stdout.readline()

    def job(self, j):
        self.p.stdin.write(json.dumps(j) + "\n")
        self.p.stdin.flush()
        return json.loads(self.p.stdout.readline())


def main():
    per_class = int(sys.argv[1]) if len(sys.argv) > 1 else 14
    cases = int(sys.argv[2]) if len(sys.argv) > 2 else 128
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    sample = build_sample(per_class)
    print(f"parity sample: {len(sample)} records, {cases} cases", flush=True)
    daemon = Daemon()
    results = []
    outp = HERE / "parity-results.json"
    if outp.exists():
        results = json.loads(outp.read_text())
    done = {r["address"] for r in results}
    for rec in sample:
        if rec["address"] in done:
            continue
        addr = int(rec["address"], 16)
        entry = {"address": rec["address"], "cls": rec["cls"]}
        try:
            orig, cand, rv, fp_rec = build_cand(rec, md)
            _pending.clear()
            _case_outcomes.clear()
            _cmp_regs.clear()
            _cmp_regs.extend(([0] if rv else []) + list(range(4, 12)))
            globals()["_observe_s0"] = fp_rec
            t0 = time.perf_counter()
            verdict, detail = ae2.semantic_check_vma(
                orig, cand, addr, cases=cases, returns_value=rv,
                observe_s0=fp_rec)
            py_s = time.perf_counter() - t0
            py_cases = reconstruct(orig, cand, rv, fp_rec)
            job = {"id": rec["address"], "orig": orig.hex(),
                   "cand": cand.hex(), "addr": addr, "cases": cases,
                   "returns_value": rv, "observe_s0": fp_rec,
                   "trace": True,
                   "it_arms_orig": sorted(itstate_fix.it_arm_addresses(orig, addr)),
                   "it_arms_cand": sorted(itstate_fix.it_arm_addresses(cand, addr))}
            if addr in gen_band.ENTRY_REGS:
                job["entry_regs_addr"] = gen_band.ENTRY_REGS_ADDR
            r = daemon.job(job)
            entry.update({
                "py_verdict": verdict, "rs_verdict": r["verdict"],
                "py_detail": detail, "rs_detail": r["detail"],
                "detail_equal": detail == r["detail"],
                "py_s": py_s, "rs_ms": r["elapsed_ms"],
                "py_cases": py_cases, "rs_cases": r.get("cases", []),
            })
            mism = []
            if verdict != r["verdict"]:
                mism.append("verdict")
            if detail != r["detail"]:
                mism.append("detail")
            if len(py_cases) != len(r.get("cases", [])):
                mism.append(f"case-count {len(py_cases)} vs {len(r.get('cases', []))}")
            else:
                for a, b in zip(py_cases, r["cases"]):
                    for k in ("case", "outcome", "o_regs", "c_regs",
                              "o_sp", "c_sp", "mem_diff_keys"):
                        if a[k] != b[k]:
                            mism.append(f"case {a['case']} field {k}")
                            break
            entry["mismatches"] = mism
        except Exception as e:
            entry["error"] = f"{type(e).__name__}: {e}"
        results.append(entry)
        print(f"{rec['address']} {rec['cls']}: "
              f"{entry.get('py_verdict')} vs {entry.get('rs_verdict')} "
              f"mism={entry.get('mismatches')} err={entry.get('error')}",
              flush=True)
        outp.write_text(json.dumps(results, indent=1))
    print("parity done")


if __name__ == "__main__":
    main()
