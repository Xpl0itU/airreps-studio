#!/usr/bin/env python3
"""PR-P1-W8 leg 4: mapped-boot comparison via PU's re-pinned
route (pu-wt scripts/build_custom_firmware.py boot_trace(),
both traces must declare 'mapped'). Stock re-run this run;
candidate = shipped v9 package. Raws prepared here with
fota_pack under the extended bounds for v9."""
import hashlib, importlib.util, json, os, sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
P3 = HERE.parent
DECOMP = P3.parent.parent.parent
sys.path.insert(0, str(DECOMP / "tools"))
for line in (Path.home() / "workspace/airreps/work/fota-keys.env").read_text().splitlines():
    line = line.strip()
    if line.startswith("export "):
        line = line[7:]
    if "=" in line and not line.startswith("#"):
        k, v = line.split("=", 1)
        os.environ[k.strip()] = v.strip()
import fota_pack as fp  # noqa: E402

cfg = fp.MODELS["865"]
bounds = cfg["bounds"]
kv = fp.key_iv()
seg = (HERE / "segment-w11.bin").read_bytes()
EXT = len(seg) - 0x19D000
ext_bounds = (bounds[0], bounds[1], bounds[2] + EXT, bounds[3] + EXT, bounds[4] + EXT)
stock_pkg = Path.home() / "workspace/airreps/firmware" / cfg["stock_pkg"]
v9_pkg = HERE / "V310.1.865.10_custom_fota_v10pb.bin"
(HERE / "stock.raw").write_bytes(fp.unpack(stock_pkg.read_bytes(), kv, bounds))
(HERE / "v10pb.raw").write_bytes(fp.unpack(v9_pkg.read_bytes(), kv, ext_bounds))

spec = importlib.util.spec_from_file_location(
    "bcf", "/home/hatch/workspace/airreps/pu-wt/scripts/build_custom_firmware.py")
bcf = importlib.util.module_from_spec(spec)
spec.loader.exec_module(bcf)

out = {}
for name, pkg, raw in (("stock", stock_pkg, HERE / "stock.raw"),
                       ("v10pb", v9_pkg, HERE / "v10pb.raw")):
    t = bcf.boot_trace(pkg, raw)
    keep = {k: t.get(k) for k in ("bootRegion", "reason", "cycles",
                                  "instructions", "pc", "sp", "ipsr",
                                  "faultInfo", "faultEvents",
                                  "syntheticFactoryState")}
    out[name] = keep
    print(name, json.dumps(keep), flush=True)
(HERE / "w11-boot.json").write_text(json.dumps(out, indent=1))
print("DONE", flush=True)
