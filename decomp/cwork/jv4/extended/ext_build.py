#!/usr/bin/env python3
"""Task JV4 Phase 5: extended-segment build wrapper (artefact B).

Generalisation of OA's tier2-probe wrapper
(decomp/cwork/oa/tier2-probe/tier2_build.py on origin/oa):
runs the standing build_segment.py main() with exactly one
in-process change, applied before main() reads it:
MODELS["865"]["seg_len"] += EXT (default 132). The Tier-2
record 0x082a13e4's layout (132 B, cave 0x08367000 ==
APP_BASE + 0x19D000, the first byte past the standing
segment end) covers the whole extension contiguously, so
no residue chunk reads the stock image past the standing
segment end. build_segment.py's committed behaviour is
not edited.

Usage: ext_build.py [ext-bytes] [build_segment args...]
"""
import importlib.util
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent.parent

args = sys.argv[1:]
ext = 132
if args and args[0].lstrip("-").isdigit():
    ext = int(args.pop(0), 0)
spec = importlib.util.spec_from_file_location(
    "build_segment", DECOMP / "tools" / "build_segment.py")
bs = importlib.util.module_from_spec(spec)
spec.loader.exec_module(bs)
bs.MODELS["865"]["seg_len"] += ext
sys.argv = [str(DECOMP / "tools" / "build_segment.py")] + args
raise SystemExit(bs.main())
