#!/usr/bin/env python3
"""Regenerate v7a.raw (the unpacked v7 Artefact A image) for probe.ts.

The raw is a build artefact, not committed. Requires the FOTA key/IV
in the environment (source the gitignored fota-keys.env first; values
are never printed). Run from the pu-wt root:

  set -a; . ~/workspace/airreps/work/fota-keys.env; set +a
  python3 decomp/cwork/pu/p2-q1/gen_raw.py
"""
import sys
from pathlib import Path

sys.path.insert(0, "decomp/tools")
sys.path.insert(0, "scripts")
import fota_pack as fp  # noqa: E402

kv = fp.key_iv()
assert kv, "FOTA_KEY_HEX / FOTA_IV_HEX not set"
pkg = Path.home() / "workspace/airreps/jv4-wt/public/firmware/custom/V310.1.865.10_custom_fota.bin"
raw = fp.unpack(pkg.read_bytes(), kv, fp.MODELS["865"]["bounds"])
out = Path("decomp/cwork/pu/p2-q1/v7a.raw")
out.write_bytes(raw)
print("wrote", out, len(raw))
