import json, os, subprocess, sys
from pathlib import Path
DECOMP = Path.home()/"workspace/airreps/oz-wt/decomp"
OUT = DECOMP/"cwork/oz/p1ab"
PY = str(Path.home()/"workspace/airreps/decomp-tools/venv/bin/python")
NYT = "/home/hatch/workspace/airreps/ny-json-scratch"
CASES = {
 "0x081f7560": ("src/rust/pack_frame_record__081f7560.rs","pack_frame_record__081f7560",50,{"NY_RS_OPT":"3","NY_C_OPT":"-O2"}),
 "0x081ec024": ("src/rust/list_find_node_by_probe__081ec024.rs","list_find_node_by_probe__081ec024",42,{"RUSTC_BOOTSTRAP":"1","NY_RS_TARGET_DIR":NYT,"NY_C_OPT":"-O2"}),
 "0x081d7460": ("src/rust/fn_081d7460.rs","fn_081d7460",54,{"RUSTC_BOOTSTRAP":"1","NY_RS_TARGET_DIR":NYT,"NY_C_OPT":"-O2"}),
}
for addr,(src,sym,span,renv) in CASES.items():
    for mode,env in (("standing",{}),("recipe",renv)):
        e=dict(os.environ); e.pop("AE2RUN_BIN",None); e.update(env)
        log=OUT/f"diag-{addr[2:]}-{mode}.log"
        with open(log,"w") as lf:
            r=subprocess.run([PY,"tools/fw-opt/fw_opt_driver_rs.py",addr,str(span),src,"gcc13@-Os",sym],cwd=DECOMP,env=e,stdout=lf,stderr=subprocess.STDOUT,timeout=1800)
        try: res=json.loads(Path(log).read_text().strip().splitlines()[-1])
        except Exception as ex: res={"parse_error":str(ex),"rc":r.returncode}
        print(addr, mode, json.dumps(res)[:300], flush=True)
