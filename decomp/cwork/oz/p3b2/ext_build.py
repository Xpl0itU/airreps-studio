#!/usr/bin/env python3
"""OZ P3-B2: extended-segment build wrapper for the v8 candidate.

Generalisation of JV4's extended/ext_build.py (OA tier2-probe
pattern): runs the standing build_segment.py main() in-process
with exactly two named changes, applied to the module source in
memory (the committed build_segment.py is not edited):

1. MODELS["865"]["seg_len"] += EXT — the Tier-2/extended route:
   ports compiled at natural size at their extended caves,
   4-byte B.W thunk at each stock entry (build_segment's own
   --oa-rescue machinery), segment extended in-process.
2. The stock slice past the standing segment end is defined as
   erased flash (0xFF), for both the residue source and the
   confinement baseline: with seg_len raised, the naive slice
   would read the NEXT raw segment's bytes as residue for the
   extension's uncovered gaps (the OA/JV4 condition was that
   the single Tier-2 layout covered the whole extension, so the
   slice was unreachable there; the v8 extension has alignment
   gaps, so the fill must be explicit). 0xFF is the fill JV4's
   artefact-B acceptance re-derived the extension against.

Usage: ext_build.py <ext-bytes> [build_segment args...]
"""
import importlib.util
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent.parent

args = sys.argv[1:]
ext = int(args.pop(0), 0)
src = (DECOMP / "tools" / "build_segment.py").read_text()
old_base = "baseline = image[app_raw:app_raw + seg_len]"
new_base = ("baseline = (image[app_raw:app_raw + seg_len]"
            "[:0x19D000] + b\"\\xff\" * seg_len)[:seg_len]")
assert src.count(old_base) == 1
src = src.replace(old_base, new_base)
old_res = "residue_seg = stock_image[app_raw:app_raw + seg_len]"
new_res = ("residue_seg = (stock_image[app_raw:app_raw + seg_len]"
           "[:0x19D000] + b\"\\xff\" * seg_len)[:seg_len]")
assert src.count(old_res) == 1
src = src.replace(old_res, new_res)
spec = importlib.util.spec_from_file_location(
    "build_segment", DECOMP / "tools" / "build_segment.py")
bs = importlib.util.module_from_spec(spec)
exec(compile(src, str(DECOMP / "tools" / "build_segment.py"), "exec"),
     bs.__dict__)
bs.MODELS["865"]["seg_len"] += ext
sys.argv = [str(DECOMP / "tools" / "build_segment.py")] + args
raise SystemExit(bs.main())
