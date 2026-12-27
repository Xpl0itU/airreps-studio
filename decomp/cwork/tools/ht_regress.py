#!/usr/bin/env python3
"""ht_regress — Task HT regression checks.

1. Generator A/B: the gen_band fold machinery must be
   a no-op for every record that does not declare a
   fold. Render the HQ regression sample (HM-era
   records) with the current gen_band and with the
   pre-HT gen_band (git HEAD~1) and require identical
   (body, helpers) output.
2. Chain identity is checked separately (hm_run
   re-adjudication of 0x0824cec0, an unregistered
   record, must reproduce its HM verdict exactly).
"""
import importlib.util
import json
import re
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CW = DECOMP / "cwork"
REPO = DECOMP.parent
sys.path.insert(0, str(HERE))

from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, \
    CS_MODE_MCLASS  # noqa: E402

MD = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
MD.detail = True

SAMPLE = ["0x08223954", "0x082174a8", "0x081e412c",
          "0x082b9adc", "0x081ca76c", "0x0824cec0",
          "0x0824f230", "0x081cad98"]


def load_mod(name, path):
    spec = importlib.util.spec_from_file_location(name, path)
    m = importlib.util.module_from_spec(spec)
    sys.modules[name] = m
    spec.loader.exec_module(m)
    return m


def gen_size_of(src_path):
    m = re.search(r"flash 0x[0-9a-fA-F]+, (\d+) bytes",
                  src_path.read_text(errors="replace"))
    return int(m.group(1))


def main():
    old_src = subprocess.run(
        ["git", "-C", str(REPO), "show",
         "HEAD~1:decomp/cwork/tools/gen_band.py"],
        capture_output=True, text=True, check=True).stdout
    old_path = Path("/tmp/gen_band_pre_ht.py")
    old_path.write_text(old_src)
    gb_new = load_mod("gen_band_new", HERE / "gen_band.py")
    gb_old = load_mod("gen_band_old", old_path)

    srcs = {}
    for pay in sorted(CW.glob("adjudication-*.json")):
        d = json.loads(pay.read_text())
        if not isinstance(d, dict):
            continue
        for a, e in d.items():
            if a in SAMPLE and isinstance(e, dict) \
                    and e.get("probe_source"):
                srcs[a] = e["probe_source"]
    out = {}
    for a in SAMPLE:
        ps = srcs.get(a)
        if not ps:
            out[a] = "no source of record found"
            continue
        size = gen_size_of(DECOMP / ps)
        addr = int(a, 16)
        name = f"fn_{addr:08x}"
        r = {}
        for tag, gb in (("new", gb_new), ("old", gb_old)):
            fn = gb.Func(addr, size, MD)
            r[tag] = gb.Sim(fn).render(name)
        out[a] = ("identical" if r["new"] == r["old"]
                  else "DIFFERS")
    (CW / "ht-regress.json").write_text(
        json.dumps(out, indent=1))
    print(json.dumps(out, indent=1))


if __name__ == "__main__":
    main()
