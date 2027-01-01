"""Compile one record's candidate blob at a link address under a
named form env. Forms: gate-ny (NY json scratch), gate-jv4 (JV4
sysroot mapped into an ny-* target dir, p3b2s/jv4-target), o3,
standing. Prints JSON {form, len, hex} — used by bytecheck.py
in-process and standalone for spot checks."""
import sys, os, json, importlib.util, re
from pathlib import Path
DECOMP = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(DECOMP / "cwork/tools"))
sys.path.insert(0, str(DECOMP / "tools"))
NYT = "/home/hatch/workspace/airreps/ny-json-scratch"
JV4T = str(Path(__file__).resolve().parent / "jv4-target")

def load_rs():
    spec = importlib.util.spec_from_file_location(
        "fw_opt_driver_rs", DECOMP / "tools/fw-opt/fw_opt_driver_rs.py")
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m

def form_env(form):
    if form == "json-ny":
        return {"RUSTC_BOOTSTRAP": "1", "NY_RS_TARGET_DIR": NYT}
    if form == "json-jv4":
        return {"RUSTC_BOOTSTRAP": "1", "NY_RS_TARGET_DIR": JV4T}
    if form == "o3":
        return {"NY_RS_OPT": "3"}
    if form == "standing":
        return {}
    raise ValueError(form)

def compile_blob(RS, led, addr_s, link, form, tag):
    for k in ("NY_RS_OPT", "NY_RS_TARGET_DIR", "RUSTC_BOOTSTRAP",
              "NY_RS_EXTRA"):
        os.environ.pop(k, None)
    os.environ.update(form_env(form))
    import oa_reloc
    ft = RS.ft
    e = led[addr_s]
    src_rel = e["c_conversion"]["source"]
    src = DECOMP / src_rel
    symbol = Path(src_rel).stem
    span = int(e["size"])
    m = re.search(r"chain recipe ([A-Za-z0-9]+@[A-Za-z0-9-]+)",
                  e["c_conversion"]["proof"])
    build = m.group(1) if m else "gcc13@-Os"
    cname, opt = build.split("@")
    cfg = dict(ft.cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(DECOMP / "cwork/tools/ghidra_types.h")] + \
        list(ft.BUILD_EXTRA_FLAGS)
    RS.RS_ENTRY_SYMBOL = symbol
    fn = oa_reloc.make_relocated_compile(RS, link)
    return fn(cfg, src, opt, symbol, int(addr_s, 16), span, tag)

if __name__ == "__main__":
    addr_s, link_s, form = sys.argv[1], sys.argv[2], sys.argv[3]
    RS = load_rs()
    led = json.loads((DECOMP / "ledger.json").read_text())
    blob = compile_blob(RS, led, addr_s, int(link_s, 16), form,
                        f"b2s_{addr_s[2:]}_{form}")
    print(json.dumps({"addr": addr_s, "link": link_s, "form": form,
                      "len": len(blob), "hex": blob.hex()}))
