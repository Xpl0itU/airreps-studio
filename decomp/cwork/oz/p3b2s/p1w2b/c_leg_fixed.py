#!/usr/bin/env python3
"""P1-W2B control (iii): c_leg.py under the FIXED instrument.
Importing oa_fn_diff first applies its startup pop of
NY_C_OPT/NY_C_EXTRA, so the caller's deliberate NY_C_OPT=-O2
cannot move fn_diff's C reference leg. Then c_leg.py runs
unchanged (argv forwarded)."""
import runpy
import sys

sys.path.insert(0, "cwork/tools")
import oa_fn_diff  # noqa: F401  (startup pop is the fix)

sys.argv = ["c_leg.py"] + sys.argv[1:]
runpy.run_path("cwork/oz/p3b2s/p1w2/c_leg.py", run_name="__main__")
