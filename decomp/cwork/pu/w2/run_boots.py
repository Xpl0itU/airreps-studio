import importlib.util, json, sys
from pathlib import Path
spec = importlib.util.spec_from_file_location("bcf", "scripts/build_custom_firmware.py")
bcf = importlib.util.module_from_spec(spec); spec.loader.exec_module(bcf)
W2 = Path("decomp/cwork/pu/w2")
jobs = [
    ("stock", "/home/hatch/workspace/airreps/firmware/V310.1.865.10_fota.bin", "/home/hatch/workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw"),
    ("v7a", "/home/hatch/workspace/airreps/jv4-wt/public/firmware/custom/V310.1.865.10_custom_fota.bin", str(W2/"v7a.raw")),
    ("v7b", "/home/hatch/workspace/airreps/jv4-wt/decomp/cwork/jv4/extended/V310.1.865.10_custom_fota_v7-extended.bin", str(W2/"v7b.raw")),
    ("v8", "/home/hatch/workspace/airreps/oz-wt/public/firmware/custom/V310.1.865.10_custom_fota.bin", str(W2/"v8.raw")),
]
for name, pkg, raw in jobs:
    try:
        t = bcf.boot_trace(Path(pkg), Path(raw))
        (W2/f"boot-{name}.json").write_text(json.dumps(t, indent=1))
        print(name, "OK", t["instructions"], t["cycles"], t["reason"], t["pc"], t.get("bootRegion"), t["faultEvents"])
    except SystemExit as e:
        print(name, "FAILED", e)
