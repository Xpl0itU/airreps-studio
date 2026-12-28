#!/usr/bin/env python3
"""Task JC2 package-audit rehearsal (scratch only).

Runs scripts/build_custom_firmware.py's own build_model for S865
with run_segment_build monkeypatched to return the --rust-ports
prototype segment (report + segment.bin from this worktree's
build dir). Every audit assertion in build_model runs verbatim:
header/TLV SHA-256, pack/unpack round-trip, CM4 == built segment,
DSP0 == stock, independent confinement re-check against the ON
report's change set, NVDM record diff, ROFS inventory and
per-content accounting, and the MagicPairing harness battery.
do_boot=False: the emulator boot-trace leg is the one audit step
not rehearsed (it runs on the packaged file in a real build).
The produced package/raw files are deleted by the caller; only
the returned audit dict is kept.
"""
import importlib.util
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent
spec = importlib.util.spec_from_file_location(
    "bcf", ROOT / "scripts" / "build_custom_firmware.py")
bcf = importlib.util.module_from_spec(spec)
spec.loader.exec_module(bcf)

SEG_DIR = ROOT / "decomp" / "build" / "segment" / "865-custom"


def on_segment_build(model):
    report = json.loads((SEG_DIR / "report.json").read_text())
    conf = report.get("stock_confinement") or {}
    bcf.require(conf.get("confinement_pass"),
                "ON prototype confinement did not pass")
    bcf.require(report.get("rust_ports") is not None,
                "segment report has no rust_ports section — "
                "the ON build did not run?")
    segment = (SEG_DIR / "segment.bin").read_bytes()
    bcf.require(bcf.sha256(segment) == report["built_sha256"],
                "segment.bin does not match its build report hash")
    return report, segment, SEG_DIR


bcf.run_segment_build = on_segment_build
(ROOT / "jc2-rehearsal-work").mkdir(exist_ok=True)
result = bcf.build_model("865", ROOT / "jc2-rehearsal-out",
                         ROOT / "jc2-rehearsal-work", False)
print(json.dumps(result, indent=1))
