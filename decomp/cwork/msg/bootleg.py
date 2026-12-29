#!/usr/bin/env python3
"""MS-G closing boot: package the msg-wt ON build's segment via the JV
packaging path (audits skipped, internal evidence only) and boot the
emulator CLI at the stock budget. Adapted from msd_step.py (Task MS-D)."""
import json, os, subprocess, sys
from hashlib import sha256
from pathlib import Path

WT = Path.home() / "workspace/airreps/msg-wt"
JV = Path.home() / "workspace/airreps/jv-build"
OUT = WT / "decomp/cwork/msg/bootleg"; OUT.mkdir(parents=True, exist_ok=True)

for line in (Path.home() / "workspace/airreps/work/fota-keys.env").read_text().splitlines():
    line = line.strip()
    if line.startswith("export "):
        line = line[7:]
    if "=" in line and not line.startswith("#"):
        k, v = line.split("=", 1)
        os.environ[k.strip()] = v.strip()

seg_dir = WT / "decomp/build/segment/865-custom"
report = json.loads((seg_dir / "report.json").read_text())
segment = (seg_dir / "segment.bin").read_bytes()
assert sha256(segment).hexdigest() == report["built_sha256"]

sys.path.insert(0, str(JV / "decomp/tools")); sys.path.insert(0, str(JV / "scripts"))
os.chdir(JV)
import build_custom_firmware as bcf
fp, nv, rb = bcf.fp, bcf.nv, bcf.rb
cfg = fp.MODELS["865"]; meta = bcf.MODELS["865"]; bounds = cfg["bounds"]
stock_tag = cfg["stock_tag"]; version_tag = stock_tag + meta["tag_suffix"].encode()
kv = fp.key_iv()
stock_pkg = (bcf.CORPUS / cfg["stock_pkg"]).read_bytes()
assert fp.digest(stock_pkg).hex() == cfg["stock_sha"]
stock_raw = fp.unpack(stock_pkg, kv, bounds)
raw = bytearray(stock_raw); raw[bounds[1]:bounds[2]] = segment
nv.assemble_nvdm(raw, bounds, version_tag, stock_tag,
                 expected_records=meta["nvdm_records"], defaults=nv.load_defaults(model="865"))
rofs_segment, _inv = rb.build_rofs(stock_raw, bounds)
raw[bounds[3]:bounds[4]] = rofs_segment
raw = bytes(raw)
package = fp.pack(stock_pkg[:0x1000], raw, kv, bounds, version_tag)
assert fp.unpack(package, kv, bounds) == raw
(OUT / "pkg.bin").write_bytes(package); (OUT / "raw.bin").write_bytes(raw)

proc = subprocess.run([str(JV / "node_modules/.bin/vite-node"), str(JV / "emulator/cli.ts"),
                       "--pkg", str(OUT / "pkg.bin"), "--raw", str(OUT / "raw.bin"), "--json"],
                      capture_output=True, text=True, cwd=JV)
if proc.returncode != 0:
    print("BOOT CLI FAILED", proc.stdout[-2000:], proc.stderr[-2000:]); sys.exit(1)
boot = json.loads(proc.stdout)
(OUT / "boot.json").write_text(json.dumps(boot, indent=1))
print(json.dumps({"segment_sha256": report["built_sha256"],
                  "package_sha256": sha256(package).hexdigest(),
                  "reason": boot["reason"], "cycles": boot["cycles"],
                  "instructions": boot["instructions"], "pc": boot["pc"],
                  "faultEvents": boot.get("faultEvents")}))
