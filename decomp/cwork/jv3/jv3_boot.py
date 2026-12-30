#!/usr/bin/env python3
"""JV3 boot leg (MS pattern): package a segment (optionally with
named placed spans reverted to stock bytes) via the JV packaging
path and run the emulator boot.
Usage: jv3_boot.py OUTDIR [addr ...]"""
import json, os, sys
from hashlib import sha256
from pathlib import Path
WT = Path.home() / "workspace/airreps/jv3-wt"
OUT = Path(sys.argv[1]); OUT.mkdir(parents=True, exist_ok=True)
revert = sys.argv[2:]
seg_dir = WT / "decomp/build/segment/865-custom"
report = json.loads((seg_dir / "report.json").read_text())
segment = bytearray((seg_dir / "segment.bin").read_bytes())
assert sha256(bytes(segment)).hexdigest() == report["built_sha256"]
base = int(report["segment_base"], 16)
if revert:
    stock_seg_src = WT / "decomp/cwork/jv3/stock-segment.bin"
    stock_seg = stock_seg_src.read_bytes()
    chg = {('0x%08x' % int(c['addr'], 16)): c['span'] for c in report['change_set']
           if c.get('class') == 'source-rust'}
    for a in revert:
        if a not in chg:
            print("no change-set span (contained alternate, no bytes):", a)
            continue
        off = int(a, 16) - base
        segment[off:off + chg[a]] = stock_seg[off:off + chg[a]]
    print("reverted spans:", revert)
env_file = Path.home() / "workspace/airreps/work/fota-keys.env"
for line in env_file.read_text().splitlines():
    line = line.strip()
    if line.startswith("export "): line = line[7:]
    if "=" in line and not line.startswith("#"):
        k, v = line.split("=", 1); os.environ[k.strip()] = v.strip()
sys.path.insert(0, str(WT / "decomp/tools")); sys.path.insert(0, str(WT / "scripts"))
os.chdir(WT)
import build_custom_firmware as bcf
fp, nv, rb = bcf.fp, bcf.nv, bcf.rb
cfg = fp.MODELS["865"]; meta = bcf.MODELS["865"]; bounds = cfg["bounds"]
stock_tag = cfg["stock_tag"]; version_tag = stock_tag + meta["tag_suffix"].encode()
kv = fp.key_iv()
stock_pkg = (bcf.CORPUS / cfg["stock_pkg"]).read_bytes()
stock_raw = fp.unpack(stock_pkg, kv, bounds)
raw = bytearray(stock_raw); raw[bounds[1]:bounds[2]] = bytes(segment)
nv.assemble_nvdm(raw, bounds, version_tag, stock_tag,
                 expected_records=meta["nvdm_records"],
                 defaults=nv.load_defaults(model="865"))
rofs_segment, _inv = rb.build_rofs(stock_raw, bounds)
raw[bounds[3]:bounds[4]] = rofs_segment
raw = bytes(raw)
package = fp.pack(stock_pkg[:0x1000], raw, kv, bounds, version_tag)
assert fp.unpack(package, kv, bounds) == raw
(OUT / "pkg.bin").write_bytes(package); (OUT / "raw.bin").write_bytes(raw)
print("package sha", sha256(package).hexdigest())
import subprocess
proc = subprocess.run([str(WT / "node_modules/.bin/vite-node"),
                       str(WT / "emulator/cli.ts"),
                       "--pkg", str(OUT / "pkg.bin"),
                       "--raw", str(OUT / "raw.bin"), "--json"],
                      capture_output=True, text=True, cwd=WT)
if proc.returncode != 0:
    print("BOOT CLI FAILED"); print(proc.stdout[-1500:]); print(proc.stderr[-1500:])
    sys.exit(1)
boot = json.loads(proc.stdout)
(OUT / "boot.json").write_text(json.dumps(boot, indent=1))
print("reason", boot["reason"], "instructions", boot["instructions"],
      "cycles", boot["cycles"], "pc", boot["pc"])
print("faultEvents", json.dumps(boot.get("faultEvents")))
