#!/usr/bin/env python3
"""hw_ab — Task HW A/B control for 0x081ca76c: run the
hm_run adjudication with the UNIT_LO_RECORDS entry for
0x081ca76c REMOVED (the flag-off arm), reproducing Task
HT's chain-extent FAIL under the HW chain code. The
flag-on arm is a plain hm_run run (the registry entry
is in ft_formed). Usage: hw_ab.py <pop> <raw-out>"""
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))

import ft_formed  # noqa: E402

REMOVED = ft_formed.UNIT_LO_RECORDS.pop(0x081CA76C, None)
print(f"hw_ab: UNIT_LO_RECORDS[0x081ca76c] removed "
      f"(was {REMOVED:#x})" if REMOVED is not None else
      "hw_ab: no registry entry present", flush=True)

sys.argv = ["hm_run.py", sys.argv[1], sys.argv[2],
            "--shifts", str(HERE.parent / "hm-frame-shift.json"),
            "--addrs", "0x081ca76c"]
import hm_run  # noqa: E402

hm_run.main()
