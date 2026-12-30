#!/usr/bin/env python3
"""Task OA Tier-2 probe: probe-local extended-segment build.

Runs the standing build_segment.py main() with exactly one
change, applied in-process before main() reads it:
MODELS["865"]["seg_len"] is raised by EXT bytes (the probe
block size). The block sits at 0x08367000 == APP_BASE +
0x19D000, i.e. immediately past the standing segment end,
and the single --oa-rescue record's layout (132 B, text
120 + rodata 12, contiguous in the pilot build of the same
record) covers the whole extension, so no residue chunk
ever reads the stock image past the standing segment end
(the residue source slice beyond 0x19D000 would be the
next raw segment's bytes; the layout covering the whole
extension is what makes that slice unreachable - the
probe's segment leg verifies the built extension byte
by byte against the placed layout).

Usage: tier2_build.py <ext-bytes> [build_segment args...]
"""
import importlib.util
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent.parent

ext = int(sys.argv[1], 0)
spec = importlib.util.spec_from_file_location(
    "build_segment", DECOMP / "tools" / "build_segment.py")
bs = importlib.util.module_from_spec(spec)
spec.loader.exec_module(bs)
bs.MODELS["865"]["seg_len"] += ext
sys.argv = [str(DECOMP / "tools" / "build_segment.py")] + sys.argv[2:]
raise SystemExit(bs.main())
