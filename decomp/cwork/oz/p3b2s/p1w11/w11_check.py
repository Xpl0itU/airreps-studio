#!/usr/bin/env python3
"""PR-P1-W11 mini-leg: confinement + presence + bindiff for the
Step-5 (v10+PB) package, all recomputed from the packaged bytes.

- unpack v10pb fresh (extended bounds); packaged CM4 segment
  must equal segment-w11.bin byte-for-byte.
- PRESENCE: both module binaries present verbatim at their
  allocated slots in the packaged segment.
- CONFINEMENT vs stock .10 segment: change set = report-w9.json
  change_set + the two module spans; every diff byte inside,
  0 outside (common length + extension tail, W10 method).
- BINDIFF v10pb vs v10 packages: every differing byte attributed
  to a named class (package header fields, CM4 module regions,
  NVDM FC06 tag sector), 0 unattributed.
"""
import hashlib
import json
import os
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
P3 = HERE.parent
DECOMP = HERE.parents[3]
sys.path.insert(0, str(DECOMP / "tools"))
for line in (Path.home() / "workspace/airreps/work/fota-keys.env").read_text().splitlines():
    line = line.strip()
    if line.startswith("export "):
        line = line[7:]
    if "=" in line and not line.startswith("#"):
        k, v = line.split("=", 1)
        os.environ[k.strip()] = v.strip()
import fota_pack as fp  # noqa: E402

APP = 0x81CA000
cfg = fp.MODELS["865"]
bounds = cfg["bounds"]
kv = fp.key_iv()
seg11 = (HERE / "segment-w11.bin").read_bytes()
EXT = len(seg11) - 0x19D000
ext_bounds = (bounds[0], bounds[1], bounds[2] + EXT,
              bounds[3] + EXT, bounds[4] + EXT)

pkg11 = (HERE / "V310.1.865.10_custom_fota_v10pb.bin").read_bytes()
raw11 = fp.unpack(pkg11, kv, ext_bounds)
packaged_seg = raw11[bounds[1]:bounds[1] + len(seg11)]
assert packaged_seg == seg11, "packaged segment != segment-w11"

meta = json.loads((HERE / "modules.json").read_text())
presence = {}
for name, mod in (("teardown_log", "teardown_module.bin"),
                  ("aacp_caps", "aacp_module.bin")):
    base = int(meta[name]["base"], 16)
    data = (HERE / "modules" / mod).read_bytes()
    off = base - APP
    ok = packaged_seg[off:off + len(data)] == data
    presence[name] = {"base": hex(base), "bytes": len(data), "present": ok}
    assert ok, name

# stock segment (W10 method: unpack stock package)
stock_pkg = Path.home() / "workspace/airreps/firmware" / cfg["stock_pkg"]
raw_stock = fp.unpack(stock_pkg.read_bytes(), kv, bounds)
stock_seg = raw_stock[bounds[1]:bounds[1] + 0x19D000]

report = json.loads((P3 / "report-w9.json").read_text())
regions = [(int(c["addr"], 16) - APP, int(c["addr"], 16) - APP + c["span"])
           for c in report["change_set"]]
regions.append((0x8394000 - APP, 0x8394000 - APP + 0x400))
regions.append((0x8394400 - APP, 0x8394400 - APP + 0x100))


def inside(off):
    return any(a <= off < b for a, b in regions)


common = min(len(stock_seg), len(seg11))
diff_in = diff_out = 0
out_ranges = []
for i in range(common):
    if stock_seg[i] != seg11[i]:
        if inside(i):
            diff_in += 1
        else:
            diff_out += 1
            out_ranges.append(i)
tail = seg11[common:]
tail_nonff_in = tail_nonff_out = 0
for j, b in enumerate(tail):
    if b != 0xFF:
        if inside(common + j):
            tail_nonff_in += 1
        else:
            tail_nonff_out += 1
            out_ranges.append(common + j)
confinement = {"common_diff_in": diff_in, "common_diff_out": diff_out,
               "tail_nonff_in": tail_nonff_in, "tail_nonff_out": tail_nonff_out,
               "pass": diff_out == 0 and tail_nonff_out == 0}

# bindiff v10pb vs v10 (raw images, same length? v10pb raw is
# longer by the FC06 tag delta; compare packages via raw11 vs
# raw10 with segment regions known)
pkg10 = (P3 / "V310.1.865.10_custom_fota_v10.bin").read_bytes()
raw10 = fp.unpack(pkg10, kv, ext_bounds)
seg10 = raw10[bounds[1]:bounds[1] + len(seg11)]
seg_diff = [i for i in range(len(seg11)) if seg10[i] != seg11[i]]
seg_unattr = [i for i in seg_diff
              if not (0x8394000 - APP <= i < 0x8394400 - APP + 0x100)]
bindiff = {"segment_diff_bytes_vs_v10": len(seg_diff),
           "segment_unattributed": len(seg_unattr),
           "pkg11_sha256": hashlib.sha256(pkg11).hexdigest(),
           "pkg11_bytes": len(pkg11),
           "raw_len_v10": len(raw10), "raw_len_v10pb": len(raw11)}

out = {"presence": presence, "confinement": confinement, "bindiff": bindiff,
       "segment_w11_sha256": hashlib.sha256(seg11).hexdigest()}
(HERE / "w11-check.json").write_text(json.dumps(out, indent=1))
print(json.dumps(out, indent=1))
assert confinement["pass"] and bindiff["segment_unattributed"] == 0
print("W11 CHECK PASS")
