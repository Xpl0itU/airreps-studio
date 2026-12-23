import json, sys, time
from pathlib import Path
HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CWORK = DECOMP / "cwork"
sys.path.insert(0, str(CWORK / "tools")); sys.path.insert(0, str(DECOMP / "tools"))
import cprobe, ft_formed as ft, gi_formed
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
calls = {"n": 0, "t": 0.0}
orig_rc = ft.run_case
def timed_rc(*a, **kw):
    t0 = time.perf_counter()
    try: return orig_rc(*a, **kw)
    finally:
        calls["n"] += 1; calls["t"] += time.perf_counter() - t0
ft.run_case = timed_rc
# gi_formed imported ft_formed as ft? ensure its reference is patched too
gi_formed.ft.run_case = timed_rc
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS); md.detail = True
img = cprobe.IMAGE.read_bytes()
pay = json.loads((CWORK / "adjudication-gi.json").read_text())
led = json.loads((DECOMP / "ledger.json").read_text())
for addr_s in ("0x081cb512", "0x081cba16"):
    e = pay[addr_s]
    t0 = time.perf_counter()
    res = gi_formed.adjudicate_sized(addr_s, e, img, md, led[addr_s]["size"])
    dt = time.perf_counter() - t0
    print(addr_s, "formed adjudicate:", round(dt, 1), "s | run_case calls:", calls["n"], "run_case time:", round(calls["t"], 1), "s | verdict:", str(res.get("verdict", res))[:80], flush=True)
    calls["n"] = 0; calls["t"] = 0.0
