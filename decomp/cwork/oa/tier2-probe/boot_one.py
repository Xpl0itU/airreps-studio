#!/usr/bin/env python3
"""Split boot runner: boots ONE package per invocation and
persists its summary immediately (restart-resilient variant
of boot_leg.py's boot half; same CLI, same summary fields).
Usage: boot_one.py stock|probe|compare"""
import json
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
GEN = Path.home() / "workspace" / "airreps" / "fork-rewrite"
CORPUS = Path.home() / "workspace" / "airreps" / "firmware"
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


which = sys.argv[1]
if which == "stock":
    t = boot(CORPUS / "V310.1.865.10_fota.bin",
             CORPUS / "unpacked_V310.1.865.10_fota.bin.raw")
    (HERE / "boot-stock.json").write_text(json.dumps(t, indent=1))
    print("stock boot saved", summary(t))
elif which == "probe":
    t = boot(HERE / "probe-fota.bin", HERE / "probe-raw.bin")
    (HERE / "boot-probe.json").write_text(json.dumps(t, indent=1))
    print("probe boot saved", summary(t))
elif which == "compare":
    s = summary(json.loads((HERE / "boot-stock.json").read_text()))
    p = summary(json.loads((HERE / "boot-probe.json").read_text()))
    cmp_out = {
        "stock": s, "probe": p,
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
