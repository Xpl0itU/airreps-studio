import sys, os, json, importlib.util, re
from pathlib import Path
DECOMP=Path(__file__).resolve().parents[3]
sys.path.insert(0,str(DECOMP/"cwork/tools")); sys.path.insert(0,str(DECOMP/"tools"))
spec=importlib.util.spec_from_file_location("fw_opt_driver_rs", DECOMP/"tools/fw-opt/fw_opt_driver_rs.py")
RS=importlib.util.module_from_spec(spec); spec.loader.exec_module(RS)
ft=RS.ft
import oa_reloc
addr_s, cave_s, recipe = sys.argv[1], sys.argv[2], sys.argv[3]
addr=int(addr_s,16); cave=int(cave_s,16)
for k in ("NY_RS_OPT","NY_RS_TARGET_DIR","RUSTC_BOOTSTRAP","NY_C_OPT"): os.environ.pop(k,None)
if recipe=="o3": os.environ["NY_RS_OPT"]="3"
elif recipe=="json": os.environ.update({"RUSTC_BOOTSTRAP":"1","NY_RS_TARGET_DIR":"/home/hatch/workspace/airreps/ny-json-scratch"})
led=json.loads((DECOMP/"ledger.json").read_text())
src_rel=led[addr_s]["c_conversion"]["source"]; src=DECOMP/src_rel
symbol=Path(src_rel).stem; span=int(led[addr_s]["size"])
m=re.search(r"chain recipe ([A-Za-z0-9]+@[A-Za-z0-9-]+)", led[addr_s]["c_conversion"]["proof"])
build=m.group(1) if m else "gcc13@-Os"
cname,opt=build.split("@")
cfg=dict(ft.cprobe.COMPILERS[cname]); cfg["extra"]=list(cfg.get("extra",[]))+["-include",str(DECOMP/"cwork/tools/ghidra_types.h")]+list(ft.BUILD_EXTRA_FLAGS)
RS.RS_ENTRY_SYMBOL=symbol
compile_fn=oa_reloc.make_relocated_compile(RS, cave)
blob=compile_fn(cfg, src, opt, symbol, addr, span, f"b2r_{addr_s[2:]}_{recipe}")
seg=(Path(__file__).parent/".."/"p3b2/segment-v8-ext.bin").resolve().read_bytes()
off=cave-0x81ca000
print(json.dumps({"addr":addr_s,"cave":cave_s,"recipe":recipe,"gate_len":len(blob),"seg_hex":seg[off:off+len(blob)].hex(),"gate_hex":blob.hex(),"identical":seg[off:off+len(blob)]==blob}))
