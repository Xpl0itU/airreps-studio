#!/usr/bin/env python3
"""NX-M1 setup: build the MagicPairing C and Rust modules for
all three models via decomp/tools/build_segment.py's own
build_mp_module (the NT gate's build route), into this
artefact dir. Prints sha256 of each module.bin so the run
can be checked against RESULTS-NT §3's recorded hashes."""
import hashlib
import json
import os
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent.parent
sys.path.insert(0, str(DECOMP / "tools"))

import build_segment as bs  # noqa: E402

targets = json.loads(
    (bs.SRC / "magicpairing" / "targets.json").read_text())
out = {}
for model in ("865", "705", "605"):
    tcfg = targets["models"][model]
    module_len = tcfg.get("module_len", targets["module_len"])
    for kind in ("c", "rust"):
        work = HERE / "builds" / f"{kind}-{model}"
        work.mkdir(parents=True, exist_ok=True)
        if kind == "rust":
            os.environ["MP_RUST"] = "1"
        else:
            os.environ.pop("MP_RUST", None)
        module_bin, module_elf = bs.build_mp_module(
            model, tcfg, targets["link_order"], module_len, work)
        (work / "module.bin").write_bytes(module_bin)
        out[f"{kind}-{model}"] = {
            "sha256": hashlib.sha256(module_bin).hexdigest(),
            "elf": str(module_elf),
            "bin": str(work / "module.bin"),
        }
        print(f"{kind}-{model}: {out[f'{kind}-{model}']['sha256']}",
              flush=True)
(HERE / "builds" / "modules.json").write_text(json.dumps(out, indent=1))
print("wrote builds/modules.json")
