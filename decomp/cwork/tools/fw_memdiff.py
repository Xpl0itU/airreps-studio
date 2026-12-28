#!/usr/bin/env python3
"""fw_memdiff — Task FW: identify the exact memory difference
for the records whose failing-case diag shows mem_diff.
Runs the failing formed case on both sides under the FIXED
candidate build and diffs the ae2 snapshot memory dicts
(non-stack keys): keys present on one side only, and the
first differing offsets/words for shared keys.
Usage: fw_memdiff.py <addr> [case]
Run with the decomp-tools venv python."""
import importlib.util
import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(DECOMP / "tools"))

import cprobe  # noqa: E402


def _load(name, fn):
    spec = importlib.util.spec_from_file_location(name, HERE / fn)
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m


ae2 = _load("ae2_probe", "ae2_probe.py")
ft = _load("ft_formed", "ft_formed.py")

FLAGS = ["-fno-isolate-erroneous-paths-dereference",
         "-fno-delete-null-pointer-checks"]


def main():
    addr_s = sys.argv[1]
    addr = int(addr_s, 16)
    img = cprobe.IMAGE.read_bytes()
    FLASH = cprobe.FLASH_OF_RAW0
    led = json.loads((DECOMP / "ledger.json").read_text())
    priors = {}
    for f in ("adjudication-fq.json", "adjudication-fr.json",
              "adjudication-fs.json"):
        priors.update(json.loads((HERE.parent / f).read_text()))
    prior = priors[addr_s]
    size = led[addr_s]["size"]
    sc = prior.get("size_correction")
    if sc:
        size = sc.get("adjudicated_span") or size
    orig = img[addr - FLASH: addr - FLASH + size]
    src = DECOMP / prior["probe_source"]
    cname, opt = prior["probe_semantic_build"].split("@")
    cfg = dict(cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(HERE / "ghidra_types.h")] + FLAGS
    symbol = f"fn_{addr:08x}"
    ft.PREFIX_MOD4_2 = True
    ft.VMA_LINK = True
    cand = ft.compile_candidate(cfg, src, opt, symbol, addr,
                                size, f"fwm_{symbol}_{cname}")
    raw = json.loads((HERE.parent / "adjudication-fw-raw.json")
                     .read_text())
    fd = raw[addr_s]["fail_detail"]
    import re
    m = re.search(r"case ([a-z0-9\-]+)", fd)
    case_name = sys.argv[2] if len(sys.argv) > 2 else \
        (m.group(1) if m else "all-zero")
    struct = ft.derive(addr, size, img)
    regs0 = ft.base_regs(struct)
    prof = dict(ft.PROFILES)[case_name]
    image, pokes = ft.build_case(struct, case_name, prof, img)
    idx = 1000 + [n for n, _ in ft.PROFILES].index(case_name)
    o, oerr, _ = ae2._run_vma(orig, addr, regs0, image, idx,
                              cap=300000, pokes=pokes or None)
    c, cerr, _ = ae2._run_vma(cand, addr, regs0, image, idx,
                              cap=300000, pokes=pokes or None)
    print(f"{addr_s} case {case_name}: orig={oerr or 'ok'} "
          f"cand={cerr or 'ok'}")
    if o is None or c is None:
        return
    print(f"  exit r0: orig {o[0][0]:#x} cand {c[0][0]:#x}; "
          f"sp: {o[1]:#x} vs {c[1]:#x}")
    om = {k: v for k, v in o[2].items() if k != "stack"}
    cm = {k: v for k, v in c[2].items() if k != "stack"}
    for k in sorted(set(om) | set(cm)):
        if k not in om:
            print(f"  key {k}: only in CAND")
            continue
        if k not in cm:
            print(f"  key {k}: only in ORIG")
            continue
        a, b = om[k], cm[k]
        if a == b:
            continue
        diffs = [i for i in range(min(len(a), len(b)))
                 if a[i] != b[i]]
        print(f"  key {k}: {len(diffs)} bytes differ, "
              f"first at +{diffs[0]:#x}, last +{diffs[-1]:#x}")
        for i in diffs[:4]:
            w = i & ~3
            print(f"    +{w:#x}: orig "
                  f"{a[w:w + 4].hex()} cand {b[w:w + 4].hex()}")


if __name__ == "__main__":
    main()
