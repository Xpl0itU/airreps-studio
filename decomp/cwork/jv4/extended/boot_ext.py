#!/usr/bin/env python3
"""JV4 Phase 5 boot leg: boot artefact B's packaged image in the
Studio emulator (cli.ts via vite-node, this worktree) and compare
its summary field by field against artefact A's independent boot
trace (decomp/cwork/jv4/package/boot-independent.json)."""
import json
import os
import subprocess
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent.parent.parent.parent
env = dict(os.environ)
env["CHOKIDAR_USEPOLLING"] = "1"
proc = subprocess.run(
    [str(ROOT / "node_modules/.bin/vite-node"),
     str(ROOT / "emulator/cli.ts"),
     "--pkg", str(HERE / "V310.1.865.10_custom_fota_v7-extended.bin"),
     "--raw", str(HERE / "raw-ext.bin"), "--json"],
    capture_output=True, text=True, cwd=ROOT, env=env)
(HERE / "boot-ext.err").write_text(proc.stderr)
if proc.returncode != 0:
    raise SystemExit(f"boot failed rc={proc.returncode}: "
                     f"{proc.stderr[-500:]}")
t = json.loads(proc.stdout)
(HERE / "boot-ext.json").write_text(json.dumps(t, indent=1))


def summary(x):
    return {"instructions": x["instructions"], "cycles": x["cycles"],
            "reason": x["reason"], "pc": x["pc"], "sp": x["sp"],
            "ipsr": x["ipsr"], "faultEvents": x["faultEvents"],
            "dspMailboxWrites": x["dspMailboxWrites"]}


a = summary(json.loads(
    (ROOT / "decomp/cwork/jv4/package/boot-independent.json").read_text()))
b = summary(t)
cmp_out = {"a": a, "b": b,
           "delta_instructions": b["instructions"] - a["instructions"],
           "delta_cycles": b["cycles"] - a["cycles"],
           "identical_in_full": a == b}
(HERE / "boot-compare.json").write_text(json.dumps(cmp_out, indent=1))
print(json.dumps(cmp_out, indent=1))
