#!/usr/bin/env python3
"""P1-J4 in-place diagnostics (no fixes): gate-failing FAILs re-run via oa_gate_driver at the stock entry; the DIVERGENT record re-run via oa_fn_diff at the stock entry. Reproduces-at-entry => standing defect, not a relocation effect."""
import importlib.util, json
from pathlib import Path
spec = importlib.util.spec_from_file_location("rg", Path(__file__).parent/"run_gates.py")
rg = importlib.util.module_from_spec(spec); spec.loader.exec_module(rg)
OUT = rg.OUT; PY = rg.PY
GATE_FAIL = ["0x081d6a90","0x081dc1c0","0x08202eb8","0x08204fc4","0x0822ba44","0x08255fd8",
             "0x0825d288","0x082603a0","0x0826c8e8","0x082867b0","0x082954dc","0x082d09dc"]
for addr in GATE_FAIL:
    tag = addr[2:]
    if (OUT/f"diag-{tag}-gate-at-entry.json").exists(): print(addr, "skip done", flush=True); continue
    acc = json.load(open(OUT/f"account-{tag}.json"))
    rc, secs, to = rg.run([PY, "cwork/tools/oa_gate_driver.py", addr, str(acc["census_span"]), acc["source"], acc["config"], acc["symbol"], addr],
                          acc["recipe_env"], OUT/f"diag-{tag}-gate-at-entry.log")
    gate = None
    try: gate = json.loads(Path(OUT/f"diag-{tag}-gate-at-entry.log").read_text().strip().splitlines()[-1])
    except Exception as ex: gate = {"error": str(ex)}
    json.dump({"addr": addr, "diag": "oa_gate_driver at stock entry", "rc": rc, "secs": secs, "timeout": to, "gate": gate},
              open(OUT/f"diag-{tag}-gate-at-entry.json", "w"), indent=1)
    print(addr, "at-entry gate:", gate.get("comparable"), "comp, fail", gate.get("failures"), "blocks", gate.get("blocks_covered"), "/", gate.get("blocks_total"), flush=True)
addr = "0x082075e8"; tag = addr[2:]
acc = json.load(open(OUT/f"account-{tag}.json"))
rc, secs, to = rg.run([PY, "cwork/tools/oa_fn_diff.py", addr, addr, "--corpora", "a,b,c",
                       "--out", str(OUT/f"diag-{tag}-fndiff-at-entry.json")], acc["recipe_env"], OUT/f"diag-{tag}-fndiff-at-entry.log")
rep = json.load(open(OUT/f"diag-{tag}-fndiff-at-entry.json"))["results"][0]
print(addr, "at-entry fndiff:", rep["verdict"], "divergent a", rep["corpora"]["a"]["divergent"], "b", rep["corpora"]["b"]["divergent"], flush=True)
