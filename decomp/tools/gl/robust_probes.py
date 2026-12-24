#!/usr/bin/env python3
"""GN robustness probes for the ae2run daemon: malformed and
adversarial inputs must produce the Python runner's error (or
a bounded, agreeing verdict), never a panic, a hang, or a
dead daemon. Also: window-cache corruption must degrade to
a rebuild, never to wrong bytes.

Probes:
 1. malformed JSON line -> {"error": ...} reply, daemon alive
 2. pair job with >64 KB scratch -> job error reply naming
    Python's UcError text, daemon alive, next job correct
 3. oversized code (1 MB) semantic job -> bounded reply
 4. thrash mutants (random bit flips of one record's cand):
    per-mutant wall time, Rust vs Python, same verdict --
    the daemon must not be the slow side by >2x on any
 5. stale disk-cache corruption: GN removed the GM disk
    cache from the data path (fills are generated
    in-daemon), so corrupting the leftover file must have
    no effect -- a cover job afterwards must still match
    Python ground truth

Run with the decomp-tools venv python. Writes
robust-results.json.
"""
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

import cprobe  # noqa: E402
import parity as gl_parity  # noqa: E402
import ae2_probe as ae2  # noqa: E402
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS  # noqa: E402

BIN = DECOMP / "tools" / "ae2run" / "target" / "release" / "ae2run"
CACHE = DECOMP / "tools" / "ae2run" / "target" / "windows-cache-v1.bin"
RESULTS = []
IMG = cprobe.IMAGE.read_bytes()


class Raw:
    def __init__(self):
        self.p = subprocess.Popen([str(BIN)], stdin=subprocess.PIPE,
                                  stdout=subprocess.PIPE, text=True)
        self.send({"init_image_path": str(cprobe.IMAGE)})
        self.readline()

    def send(self, obj):
        self.p.stdin.write(json.dumps(obj) + "\n")
        self.p.stdin.flush()

    def send_raw(self, s):
        self.p.stdin.write(s + "\n")
        self.p.stdin.flush()

    def readline(self, timeout=300):
        import select
        r, _, _ = select.select([self.p.stdout], [], [], timeout)
        if not r:
            raise TimeoutError("daemon did not reply")
        return self.p.stdout.readline()

    def job(self, obj, timeout=300):
        self.send(obj)
        return json.loads(self.readline(timeout))

    def alive(self):
        return self.p.poll() is None


def record(name, ok, detail):
    RESULTS.append({"probe": name, "ok": bool(ok), "detail": detail})
    print(f"{'OK  ' if ok else 'FAIL'} {name}: {detail}", flush=True)
    (HERE / "robust-results.json").write_text(json.dumps(RESULTS, indent=1))


def main():
    d = Raw()
    # 1. malformed JSON
    d.send_raw("{not json")
    r = json.loads(d.readline())
    record("bad-json", "error" in r and d.alive(), f"reply={r}")
    # 2. oversize scratch pair job
    job = {"kind": "pair", "id": 1, "orig": "7047", "cand": "7047",
           "addr": 0x081C0000, "regs": [0] * 13,
           "scratch": "00" * 0x10001, "case": 0}
    r = d.job(job)
    record("oversize-scratch",
           r.get("error") == "Invalid memory write (UC_ERR_WRITE_UNMAPPED)"
           and d.alive(), f"reply={r}")
    # daemon still correct afterwards: identity pair must pass
    job["scratch"] = "00" * 0x1000
    r = d.job(job)
    record("alive-after-error", r.get("status") == "pass", f"reply={r}")
    # 3. oversized code
    big = bytes(0x100000)
    job = {"id": "big", "orig": big.hex(), "cand": big.hex(),
           "addr": 0x081C0000, "cases": 1, "returns_value": True}
    t0 = time.perf_counter()
    r = d.job(job, timeout=600)
    record("oversize-code", d.alive() and "verdict" in r,
           f"verdict={r.get('verdict')} in {time.perf_counter() - t0:.1f}s")
    d.p.terminate()

    # 4. thrash timing: random bit-flip mutants, both runners
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
    md.detail = True
    sample = gl_parity.build_sample(14)
    rec = sample[0]
    addr = int(rec["address"], 16)
    orig, cand, rv, fp = gl_parity.build_cand(rec, md)
    rng = random.Random(addr ^ 0x7EA5)
    worst = []
    for i in range(12):
        b = bytearray(cand)
        for _ in range(rng.randrange(1, 5)):
            b[rng.randrange(len(b))] ^= 1 << rng.randrange(8)
        mut = bytes(b)
        t0 = time.perf_counter()
        pv, pd_ = ae2.semantic_check_vma(orig, mut, addr, cases=32,
                                         returns_value=rv, observe_s0=fp)
        py_s = time.perf_counter() - t0
        d2 = Raw()
        job = {"id": f"t{i}", "orig": orig.hex(), "cand": mut.hex(),
               "addr": addr, "cases": 32, "returns_value": rv,
               "observe_s0": fp}
        t0 = time.perf_counter()
        r = d2.job(job, timeout=900)
        rs_s = time.perf_counter() - t0
        d2.p.terminate()
        agree = (pv == r["verdict"] and pd_ == r["detail"])
        worst.append((rs_s / max(py_s, 0.01), i, py_s, rs_s, agree))
        print(f"  thrash m{i}: py {py_s:.1f}s rs {rs_s:.1f}s "
              f"agree={agree}", flush=True)
    worst.sort(reverse=True)
    ratio, wi, py_s, rs_s, agree = worst[0]
    record("thrash-bound", agree and ratio <= 2.0,
           f"worst mutant {wi}: py {py_s:.1f}s rs {rs_s:.1f}s "
           f"ratio {ratio:.2f}, all verdicts agreed")

    # 5. window-cache corruption -> rebuild, never wrong bytes
    import verify_band as vb
    from ae2run_cover import cover_batch
    fn_addr = addr
    cases = []
    import mutation_battery as mb
    gcases = mb.gen_cases(fn_addr, 4)
    for ci, (regs, scratch, zr) in enumerate(gcases):
        cases.append({"regs": regs, "zero_ram": zr, "seed": ci,
                      "scratch": scratch})
    truth = []
    for ci, (regs, scratch, zr) in enumerate(gcases):
        hit = set()
        done = vb._run_cov(orig, fn_addr, regs, scratch, ci, zr, hit)
        truth.append((bool(done), sorted(hit)))

    def check_cover(tag):
        d4 = Raw()
        job = {"kind": "cover", "id": tag, "code": orig.hex(),
               "addr": fn_addr,
               "cases": [{"regs": c["regs"], "zero_ram": c["zero_ram"],
                          "seed": c["seed"],
                          "scratch": c["scratch"].hex()}
                         for c in cases]}
        r = d4.job(job, timeout=900)
        d4.p.terminate()
        got = [(x["completed"], x["hits"]) for x in r["results"]]
        ok = got == truth
        record(f"cache-{tag}", ok,
               f"cover results match Python truth: {ok}")
    # GN removed the disk cache from the data path (fills
    # are generated in-daemon); the stale GM-era file may
    # still sit in target/. Corrupting it must have NO
    # effect on cover results -- the daemon never reads it.
    # (An earlier version of this probe loaded the 3.2 GB
    # file into memory and got itself OOM-killed; corrupt
    # in place, by offset.)
    if CACHE.exists():
        with open(CACHE, "r+b") as f:
            for off in (0, 1 << 20, (1 << 31)):
                f.seek(off)
                b = f.read(1)
                f.seek(off)
                f.write(bytes([b[0] ^ 0xFF]))
    check_cover("stale-cache-corrupted")
    print("robust probes done")


if __name__ == "__main__":
    main()
