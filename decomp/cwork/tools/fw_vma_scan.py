#!/usr/bin/env python3
"""fw_vma_scan — Task FW: for all 84 divergence records,
compile the FT-era candidate and compare cprobe.section_bytes
vs cprobe.vma_bytes (linked at the real VMA, ext_ symbols
bound). Records whose bytes differ are the extraction-shape
affected set; records with non-ext_ undefined symbols are
named (vma_bytes cannot bind them). Output: fw-vma-scan.json.
Run with the decomp-tools venv python."""
import importlib.util
import json
import subprocess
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


ft = _load("ft_formed", "ft_formed.py")


def main():
    led = json.loads((DECOMP / "ledger.json").read_text())
    pay = json.loads((HERE.parent / "adjudication-ft.json")
                     .read_text())
    addrs = [a for a, e in sorted(pay.items())
             if "divergence" in (e.get("verdict") or "")]
    priors = {}
    for f in ("adjudication-fq.json", "adjudication-fr.json",
              "adjudication-fs.json"):
        priors.update(json.loads((HERE.parent / f).read_text()))
    out = {}
    for addr_s in addrs:
        addr = int(addr_s, 16)
        prior = priors[addr_s]
        size = led[addr_s]["size"]
        sc = prior.get("size_correction")
        if sc:
            size = sc.get("adjudicated_span") or size
        src = DECOMP / prior["probe_source"]
        cname, opt = prior["probe_semantic_build"].split("@")
        cfg = dict(cprobe.COMPILERS[cname])
        cfg["extra"] = list(cfg.get("extra", [])) + \
            ["-include", str(HERE / "ghidra_types.h")]
        symbol = f"fn_{addr:08x}"
        rec = {}
        try:
            obj = cprobe.compile_obj(cfg, src, opt,
                                     f"fwv_{symbol}_{cname}")
            r = subprocess.run([cfg["nm"], "-u", str(obj)],
                               capture_output=True, text=True)
            undef = [l.split()[-1] for l in
                     r.stdout.splitlines() if l.strip()]
            rec["undefined"] = undef
            rec["non_ext_undefined"] = [
                u for u in undef
                if not (u.startswith("ext_") and len(u) == 12)]
            sec = cprobe.section_bytes(cfg, obj, symbol,
                                       f"fwv_{symbol}_x")
            rec["sec_len"] = len(sec)
            try:
                vma = cprobe.vma_bytes(cfg, obj, symbol, addr,
                                       size, f"fwv_{symbol}")
                rec["vma_len"] = len(vma)
                rec["identical"] = vma == sec
            except Exception as e:
                rec["vma_error"] = f"{type(e).__name__}: {e}"
        except Exception as e:
            rec["error"] = f"{type(e).__name__}: {e}"
        out[addr_s] = rec
        print(addr_s, "undef", len(rec.get("undefined", [])),
              "non-ext", rec.get("non_ext_undefined"),
              "identical", rec.get("identical"),
              rec.get("vma_error", "")[:60], flush=True)
    (HERE.parent / "fw-vma-scan.json").write_text(
        json.dumps(out, indent=1))
    diff = [a for a, r in out.items()
            if r.get("identical") is False]
    print(f"{len(diff)} records differ under vma linking: {diff}")


if __name__ == "__main__":
    main()
