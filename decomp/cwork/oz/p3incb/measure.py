import csv, importlib.util, json, os, re, subprocess, sys
from pathlib import Path
DECOMP = Path.home()/"workspace/airreps/oz-wt/decomp"
sys.path.insert(0, str(DECOMP/"cwork/tools")); sys.path.insert(0, str(DECOMP/"tools"))
spec = importlib.util.spec_from_file_location("fw_opt_driver_rs", DECOMP/"tools/fw-opt/fw_opt_driver_rs.py")
RS = importlib.util.module_from_spec(spec); spec.loader.exec_module(RS)
OBJDUMP = str(RS.GCC13_BIN/"arm-none-eabi-objdump"); NM = str(RS.GCC13_BIN/"arm-none-eabi-nm")
led = json.load(open(DECOMP/"ledger.json"))
snap = {r["address"]: r for r in csv.DictReader(open(DECOMP/"cwork/nb-benchmarks-snapshot6.csv"))}
wl = {r["address"]: r for r in csv.DictReader(open(DECOMP/"cwork/oz/oz-worklist-measured.csv"))}
ADDRS = list(json.load(open(DECOMP/"cwork/oz/p3incb/incorporation.json")).keys())
NYT = "/home/hatch/workspace/airreps/ny-json-scratch"
def text_size(obj):
    subprocess.run([str(RS.GCC13_BIN/"arm-none-eabi-objcopy"), "--remove-section=.ARM.exidx", "--remove-section=.ARM.extab", str(obj)], capture_output=True)
    defined = []
    for line in subprocess.run([NM, str(obj)], capture_output=True, text=True).stdout.splitlines():
        p = line.split()
        if len(p) == 3 and p[1] in "Tt": defined.append(p[2])
    assert len(defined) == 1, defined
    for line in subprocess.run([OBJDUMP, "-h", str(obj)], capture_output=True, text=True).stdout.splitlines():
        p = line.split()
        if len(p) >= 3 and p[1] == f".text.{defined[0]}": return int(p[2], 16), defined[0]
    raise RuntimeError("no text section")
out = {}
for a in ADDRS:
    cc = led[a]["c_conversion"]; src = DECOMP/cc["source"]
    m = re.search(r"chain recipe ([A-Za-z0-9]+@[A-Za-z0-9-]+)", cc["proof"]); cfg_s = m.group(1) if m else "gcc13@-Os"
    cname, opt = cfg_s.split("@"); cfg = dict(RS.ft.cprobe.COMPILERS[cname])
    for k in ("NY_RS_OPT","NY_RS_TARGET_DIR","RUSTC_BOOTSTRAP"): os.environ.pop(k, None)
    obj = RS.rust_compile(cfg, src, opt, f"incb_stand_{a[2:]}")
    stand, sym = text_size(obj)
    rec_size = None; s = snap[a]
    env = {}
    if s["rs_recipe"] == "o3": env = {"NY_RS_OPT": "3"}
    elif s["rs_recipe"] == "json": env = {"RUSTC_BOOTSTRAP": "1", "NY_RS_TARGET_DIR": NYT}
    if env:
        os.environ.update(env)
        obj2 = RS.rust_compile(cfg, src, opt, f"incb_rec_{a[2:]}")
        rec_size, _ = text_size(obj2)
        for k in env: os.environ.pop(k, None)
    fit = min([x for x in (stand, rec_size) if x is not None])
    out[a] = {"standing_B": stand, "recipe_B": rec_size, "fit_B": fit, "worklist_fit_B": int(wl[a]["fit_size_used_B"]),
              "rs_recipe": s["rs_recipe"], "c_recipe": s["c_recipe"], "build_cfg": cfg_s, "symbol": sym}
    print(a, "stand", stand, "recipe", rec_size, "fit", fit, "worklist", wl[a]["fit_size_used_B"], flush=True)
json.dump(out, open(DECOMP/"cwork/oz/p3incb/measured-sizes.json","w"), indent=1)
