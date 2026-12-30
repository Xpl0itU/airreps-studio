#!/usr/bin/env python3
"""Task OA Tier-2 probe pack + boot leg.

Probe-local pack wrapper (Step 1 FORMAT finding): fota_pack
.pack() trusts its `bounds` argument for slicing/hashing but
never rewrites header TLV 0x0012 (the mover table at file
offset 0x12E: count u32, then per-segment {srcOffset,
length, dstAddress}). The extended image therefore needs:
  * extended bounds passed to pack/unpack - CM4 end and
    every later bound raised by EXT;
  * the raw image rebuilt by INSERTING the extended segment
    at the CM4 raw slot (later segments shift by EXT);
  * TLV 0x0012 rewritten in the header copy handed to
    pack(): CM4 length += EXT; NVDM and ROFS srcOffset
    += EXT; dstAddresses unchanged.
Round-trip: unpack(pkg, extended bounds) == raw is asserted
by fota_pack's own header/mover SHA checks plus equality.

Boot: the pilot's boot_leg.py pattern - Studio emulator CLI
(vite-node, generation tree) boots the stock package and
the probe package; summaries compared field by field,
identical-in-full required. Writes probe-fota.bin,
probe-raw.bin, boot-stock.json, boot-probe.json,
boot-compare.json next to this script.

Requires FOTA_KEY_HEX / FOTA_IV_HEX in the environment
(source work/fota-keys.env; values never printed).
"""
import json
import struct
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent.parent
sys.path.insert(0, str(DECOMP / "tools"))
import fota_pack as fp  # noqa: E402

EXT = 132
CORPUS = Path.home() / "workspace" / "airreps" / "firmware"
cfg = fp.MODELS["865"]
bounds = cfg["bounds"]
ext_bounds = (bounds[0], bounds[1], bounds[2] + EXT,
              bounds[3] + EXT, bounds[4] + EXT)
kv = fp.key_iv()
stock_pkg = (CORPUS / cfg["stock_pkg"]).read_bytes()
assert fp.digest(stock_pkg).hex() == cfg["stock_sha"]
stock_raw = fp.unpack(stock_pkg, kv, bounds)

seg = (HERE / "segment-probe.bin").read_bytes()
assert len(seg) == 0x19D000 + EXT, hex(len(seg))
raw = stock_raw[:bounds[1]] + seg + stock_raw[bounds[2]:]
assert len(raw) == len(stock_raw) + EXT

hdr = bytearray(stock_pkg[:0x1000])
tlv_type, tlv_len, count = struct.unpack_from("<HHI", hdr, 0x12E)
assert (tlv_type, tlv_len, count) == (0x0012, 0x34, 4), \
    (hex(tlv_type), hex(tlv_len), count)
entries = [list(struct.unpack_from("<III", hdr, 0x136 + 12 * i))
           for i in range(4)]
before = [list(e) for e in entries]
assert entries[1][1] == 0x19D000 and entries[1][2] == 0x1CA000
entries[1][1] += EXT
entries[2][0] += EXT
entries[3][0] += EXT
for i, e in enumerate(entries):
    struct.pack_into("<III", hdr, 0x136 + 12 * i, *e)

pkg = fp.pack(bytes(hdr), raw, kv, ext_bounds, cfg["stock_tag"])
assert fp.unpack(pkg, kv, ext_bounds) == raw
(HERE / "probe-fota.bin").write_bytes(pkg)
(HERE / "probe-raw.bin").write_bytes(raw)
(HERE / "pack-leg.json").write_text(json.dumps({
    "ext": EXT, "ext_bounds": [hex(b) for b in ext_bounds],
    "stock_bounds": [hex(b) for b in bounds],
    "raw_len_stock": len(stock_raw), "raw_len_probe": len(raw),
    "mover_table_before": before, "mover_table_after": entries,
    "roundtrip_unpack_equals_raw": True,
}, indent=1))
print("pack ok: raw", len(stock_raw), "->", len(raw),
      "pkg", len(pkg))

GEN = Path.home() / "workspace" / "airreps" / "fork-rewrite"
VITE_NODE = GEN / "node_modules" / ".bin" / "vite-node"


def boot(pkg_path, raw_path):
    import os
    env = dict(os.environ)
    env["CHOKIDAR_USEPOLLING"] = "1"
    proc = subprocess.run(
        [str(VITE_NODE), str(GEN / "emulator" / "cli.ts"),
         "--pkg", str(pkg_path), "--raw", str(raw_path),
         "--json"],
        capture_output=True, text=True, cwd=GEN, env=env)
    if proc.returncode != 0:
        raise SystemExit(f"emulator boot failed for {pkg_path}: "
                         f"{proc.stderr[-500:]}")
    return json.loads(proc.stdout)


def summary(t):
    return {"instructions": t["instructions"],
            "cycles": t["cycles"], "reason": t["reason"],
            "pc": t["pc"], "sp": t["sp"], "ipsr": t["ipsr"],
            "faultEvents": t["faultEvents"],
            "dspMailboxWrites": t["dspMailboxWrites"]}


t_stock = boot(CORPUS / cfg["stock_pkg"],
               CORPUS / "unpacked_V310.1.865.10_fota.bin.raw")
t_probe = boot(HERE / "probe-fota.bin", HERE / "probe-raw.bin")
(HERE / "boot-stock.json").write_text(json.dumps(t_stock, indent=1))
(HERE / "boot-probe.json").write_text(json.dumps(t_probe, indent=1))
s, p = summary(t_stock), summary(t_probe)
cmp_out = {
    "stock": s, "probe": p,
    "delta_instructions": p["instructions"] - s["instructions"],
    "delta_cycles": p["cycles"] - s["cycles"],
    "same_reason_pc_sp_ipsr": all(
        p[k] == s[k] for k in ("reason", "pc", "sp", "ipsr")),
    "fault_events_equal": p["faultEvents"] == s["faultEvents"],
    "identical_in_full": s == p,
}
(HERE / "boot-compare.json").write_text(json.dumps(cmp_out, indent=1))
print(json.dumps(cmp_out, indent=1))
