#!/usr/bin/env python3
"""Task OA pilot boot leg: the JV2 boot comparison, on the
pilot segment. The pilot segment is spliced into the stock
raw image at the CM4 offset and packed with fota_pack
(stock header, stock version tag, recomputed mover/header
SHA-256s); the emulator CLI (vite-node, as in
build_custom_firmware.boot_trace) boots the stock package
and the pilot package; the summaries are compared field by
field. Writes boot-stock-oa.json, boot-pilot.json,
boot-compare.json next to this script."""
import json
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent.parent
ROOT = DECOMP.parent
sys.path.insert(0, str(DECOMP / "tools"))
import fota_pack as fp  # noqa: E402

CORPUS = Path.home() / "workspace" / "airreps" / "firmware"
cfg = fp.MODELS["865"]
bounds = cfg["bounds"]
kv = fp.key_iv()
stock_pkg = (CORPUS / cfg["stock_pkg"]).read_bytes()
assert fp.digest(stock_pkg).hex() == cfg["stock_sha"]
stock_raw = fp.unpack(stock_pkg, kv, bounds)

seg = (HERE / "segment-pilot.bin").read_bytes()
raw = bytearray(stock_raw)
raw[0xA8000:0xA8000 + len(seg)] = seg
raw = bytes(raw)
pkg = fp.pack(stock_pkg[:0x1000], raw, kv, bounds,
              cfg["stock_tag"])
assert fp.unpack(pkg, kv, bounds) == raw
(HERE / "pilot-fota.bin").write_bytes(pkg)
(HERE / "pilot-raw.bin").write_bytes(raw)

GEN = Path.home() / "workspace" / "airreps" / "fork-rewrite"
VITE_NODE = GEN / "node_modules" / ".bin" / "vite-node"


def boot(pkg_path, raw_path):
    # The emulator CLI runs from the generation tree (the
    # JV2/NS precedent: "emulator CLI, generation tree");
    # its core sources are byte-identical to this worktree's
    # emulator/ (diff-verified this run; only a test file
    # and OA-side harvest scripts differ).
    import os
    env = dict(os.environ)
    env["CHOKIDAR_USEPOLLING"] = "1"  # vite fs-watch ENOSPC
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
t_pilot = boot(HERE / "pilot-fota.bin", HERE / "pilot-raw.bin")
(HERE / "boot-stock-oa.json").write_text(
    json.dumps(t_stock, indent=1))
(HERE / "boot-pilot.json").write_text(json.dumps(t_pilot, indent=1))
s, p = summary(t_stock), summary(t_pilot)
cmp_out = {
    "stock": s, "pilot": p,
    "delta_instructions": p["instructions"] - s["instructions"],
    "delta_cycles": p["cycles"] - s["cycles"],
    "same_reason_pc_sp_ipsr": all(
        p[k] == s[k] for k in ("reason", "pc", "sp", "ipsr")),
    "fault_events_equal": p["faultEvents"] == s["faultEvents"],
    "identical_in_full": s == p,
}
(HERE / "boot-compare.json").write_text(
    json.dumps(cmp_out, indent=1))
print(json.dumps(cmp_out, indent=1))
