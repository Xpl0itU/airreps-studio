#!/usr/bin/env python3
"""P1I instrumented relocated gate for 0x081ec024: oa_gate_driver
verbatim except it also dumps adjudicate_sized's full case list
(name/status/detail), the derived struct (args/fields), and the
formed case count. Usage: dump_gate.py <standing|recipe> <out.json>"""
import importlib.util, json, sys, time
from pathlib import Path
DECOMP = Path.home()/"workspace/airreps/oz-wt/decomp"
sys.path.insert(0, str(DECOMP/"cwork/tools")); sys.path.insert(0, str(DECOMP/"tools"))
import oa_reloc
spec = importlib.util.spec_from_file_location("fw_opt_driver_rs", DECOMP/"tools/fw-opt/fw_opt_driver_rs.py")
RS = importlib.util.module_from_spec(spec); spec.loader.exec_module(RS)
ft, gi_formed, ha_produce, fwr = RS.ft, RS.gi_formed, RS.ha_produce, RS.fwr
ADDR, SIZE, SRC, BUILD, SYM, CAVE = "0x081ec024", 42, "src/rust/list_find_node_by_probe__081ec024.rs", "gcc13@-Os", "list_find_node_by_probe__081ec024", 0x08341f16
RS.RS_ENTRY_SYMBOL = SYM
crc = oa_reloc.make_relocated_compile(RS, CAVE)
ft.compile_candidate = crc; gi_formed.compile_candidate = crc; ft.CAND_ADDR = CAVE
img = ft.IMAGE.read_bytes(); addr = int(ADDR, 16)
orig = img[addr-ft.FLASH: addr-ft.FLASH+SIZE]
try: table, _p, _e = ha_produce.analyse(addr, SIZE, img)
except Exception: table = {}
ft.HA_ENTRY = table; ft.HA_EXT = True
struct = gi_formed.derive(addr, SIZE, img)
res = gi_formed.adjudicate_sized(ADDR, {"probe_source": SRC, "probe_semantic_build": BUILD}, img, fwr.MD, SIZE)
out = {"build_mode": sys.argv[1],
  "struct_args": struct.get("args"), "struct_fields": {f"{k[0]}+{k[1]}": v for k, v in ft._fields(struct).items()},
  "struct_globals": list(struct.get("globals", {}).keys()),
  "comparable": res["comparable"], "blocks_total": res["blocks_total"], "blocks_covered": res["blocks_covered"],
  "fail_detail": res["fail_detail"], "n_cases": len(res["cases"]), "cases": res["cases"]}
json.dump(out, open(sys.argv[2], "w"), indent=1)
from collections import Counter
print(sys.argv[1], "comparable", res["comparable"], "cases", len(res["cases"]), Counter(c["status"] for c in res["cases"]))
