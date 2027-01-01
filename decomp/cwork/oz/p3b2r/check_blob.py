import sys, os, json, importlib.util
from pathlib import Path
DECOMP=Path(__file__).resolve().parents[3]
sys.path.insert(0,str(DECOMP/"cwork/tools")); sys.path.insert(0,str(DECOMP/"tools"))
spec=importlib.util.spec_from_file_location("fw_opt_driver_rs", DECOMP/"tools/fw-opt/fw_opt_driver_rs.py")
RS=importlib.util.module_from_spec(spec); spec.loader.exec_module(RS)
ft=RS.ft
import oa_reloc
addr_s, cave_s = sys.argv[1], sys.argv[2]
addr=int(addr_s,16); cave=int(cave_s,16)
led=json.loads((DECOMP/"ledger.json").read_text())
src_rel=led[addr_s]["c_conversion"]["source"]; src=DECOMP/src_rel
symbol=Path(src_rel).stem; span=int(led[addr_s]["size"])
import re
m=re.search(r"chain recipe ([A-Za-z0-9]+@[A-Za-z0-9-]+)", led[addr_s]["c_conversion"]["proof"])
build=m.group(1) if m else "gcc13@-Os"
cname,opt=build.split("@")
cfg=dict(ft.cprobe.COMPILERS[cname]); cfg["extra"]=list(cfg.get("extra",[]))+["-include",str(DECOMP/"cwork/tools/ghidra_types.h")]+list(ft.BUILD_EXTRA_FLAGS)
RS.RS_ENTRY_SYMBOL=symbol
# json recipe env
os.environ["RUSTC_BOOTSTRAP"]="1"; os.environ["NY_RS_TARGET_DIR"]="/home/hatch/workspace/airreps/ny-json-scratch"
compile_fn=oa_reloc.make_relocated_compile(RS, cave)
blob=compile_fn(cfg, src, opt, symbol, addr, span, f"b2r_{addr_s[2:]}")
seg=(Path(__file__).parent/".."/"p3b2/segment-v8-ext.bin").resolve().read_bytes()
BASE=0x81ca000
off=cave-BASE
print("gate_blob_len",len(blob),"gate_blob",blob.hex())
print("seg_at_cave  ",seg[off:off+len(blob)+8].hex())
print("equal_first_len", seg[off:off+len(blob)]==blob)
