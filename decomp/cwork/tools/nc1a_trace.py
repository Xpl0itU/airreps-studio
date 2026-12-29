import json, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE)); sys.path.insert(0, str(DECOMP / "tools"))
import fw_readjudicate as fwr
import gi_formed
ft = gi_formed.ft
ft.BUILD_EXTRA_FLAGS = ["-fno-isolate-erroneous-paths-dereference", "-fno-delete-null-pointer-checks"]
ft.PREFIX_MOD4_2 = True; ft.VMA_LINK = True; ft.FRAME_RELATIVIZE = True
ft.ENTRY_APSR = 0; ft.JOINT_STEERING = True; ft.JOINT_MAX_DEPTH = 12; ft.JOINT_BUDGET = 48
ft.GI_EXT = True
pop = {r["address"]: r for r in json.loads((HERE.parent / "population-nc1a.json").read_text())["functions"]}
addr = sys.argv[1]
rec = pop[addr]
trace = []
res = gi_formed.adjudicate_sized(addr, rec["prior"], ft.IMAGE.read_bytes(), fwr.MD, rec["size"], trace=trace)
print("verdict figures:", res["comparable"], res["blocks_covered"], "/", res["blocks_total"], "uncovered:", res["blocks_uncovered"])
print("joint_diag:", json.dumps(res["joint_diag"], indent=1))
for t in trace: print("TRACE:", json.dumps(t)[:600])
