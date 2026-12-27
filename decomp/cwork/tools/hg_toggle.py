#!/usr/bin/env python3
"""Task HG item 2, decisive control: for every record
whose sweep verdict differs from its standing form's
class, re-run with the callees declaration suppressed
(hg_one.py nocallees). Declared-vs-suppressed under the
SAME config isolates the declaration as the only changed
variable:

  suppressed == standing class, declared != standing
      -> the change IS a callees-declaration effect.
  suppressed != standing class too
      -> the change is a config/era artefact of the sweep
         harness, not a callees finding.

Includes 0x081cad98 as a positive control (GX standing:
coverage-partial; sweep declared: FAIL).
Output: hg-toggle-results.json. Usage: hg_toggle.py
"""
import json
import os
import signal
import subprocess
import sys
import time
from multiprocessing import Pool
from pathlib import Path

HERE = Path(__file__).resolve().parent
CWORK = HERE.parent
sys.path.insert(0, str(HERE))

OUT = CWORK / "hg-toggle-results.json"
BUDGET_S = 300

pop = {r["address"]: r for r in
       json.loads((CWORK / "population-hg.json")
                  .read_text())["functions"]}
res = json.loads((CWORK / "hg-sweep-results.json").read_text())

TARGETS = {"0x081cad98"}
for a, v in res.items():
    form = pop[a]["form"]
    verdict = v.get("verdict")
    if form.startswith("C") and verdict != "C-semantic":
        TARGETS.add(a)
    elif form == "asm" and verdict == "C-semantic":
        TARGETS.add(a)


def one(addr):
    r = pop[addr]
    p = subprocess.Popen(
        [sys.executable, str(HERE / "hg_one.py"), addr,
         json.dumps(r["prior"]), r["config"], str(r["size"]),
         "nocallees"],
        stdout=subprocess.PIPE, stderr=subprocess.PIPE,
        text=True, start_new_session=True)
    try:
        out, err = p.communicate(timeout=BUDGET_S)
    except subprocess.TimeoutExpired:
        os.killpg(p.pid, signal.SIGKILL)
        p.wait()
        return addr, {"verdict": "timeout", "budget_s": BUDGET_S}
    if p.returncode != 0:
        tail = (err or "").strip().splitlines()
        return addr, {"error": tail[-1] if tail
                      else f"exit {p.returncode}"}
    return addr, json.loads(out.strip().splitlines()[-1])


def main():
    done = {}
    if OUT.exists():
        done = json.loads(OUT.read_text())
    tasks = [a for a in sorted(TARGETS) if a not in done]
    print(f"toggle: {len(tasks)} to run, {len(done)} done",
          flush=True)
    t0 = time.time()
    with Pool(3) as pool:
        for addr, r in pool.imap_unordered(one, tasks,
                                           chunksize=2):
            done[addr] = r
            OUT.write_text(json.dumps(done, indent=1))
            print(f"{addr} suppressed -> "
                  f"{r.get('verdict', 'ERR')} "
                  f"({time.time()-t0:.0f}s)", flush=True)
    print("toggle done", flush=True)


if __name__ == "__main__":
    main()
