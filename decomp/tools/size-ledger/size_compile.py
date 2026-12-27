#!/usr/bin/env python3
"""size_compile — batch candidate compiles for size-ledger
(Task IC).

For each manifest record, compiles the shipped candidate
source exactly as fw_opt_driver.py's standalone size compile
does (the chain's own cprobe section build: cprobe.compile_obj
+ cprobe.section_bytes, cfg extra = the ghidra_types.h include
plus the standing BUILD_EXTRA_FLAGS, flags =
ft_formed._fp_hard_flags(src) — the chain's FP_HARD
auto-detection) and reports the .text.<symbol> byte count.
The entry symbol follows gi_formed's derivation: a
fn_<addr>/func_<addr> definition in the source wins, else
fn_<addr>. A record whose compile or extraction fails is
reported with its error, never a substitute number.

No adjudication happens here: sizes only, no daemon, no
verdicts. Usage:
  size_compile.py <manifest.json> <results.json> [workers]
Manifest: {"records": [{"address": "0x........",
  "source": "<path rel to decomp/>", "build": "gcc13@-Os"}]}
Results: {"results": [{"address": ..., "symbol": ...,
  "build_bytes": N} | {"address": ..., "error": "..."}]}
"""
import json
import re
import sys
from multiprocessing import Pool
from pathlib import Path

HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
CWTOOLS = DECOMP / "cwork" / "tools"
sys.path.insert(0, str(CWTOOLS))
sys.path.insert(0, str(DECOMP / "tools"))

import ft_formed as ft  # noqa: E402

# fw_opt_driver.py's standing configuration for its size
# compile (RESULTS-IB: the candidate bytes of record).
ft.BUILD_EXTRA_FLAGS = [
    "-fno-isolate-erroneous-paths-dereference",
    "-fno-delete-null-pointer-checks"]

SYMRE = re.compile(r"^uint32_t ((?:fn|func)_[0-9a-f]{8})"
                   r"\(uint32_t a0", re.M)


def measure(rec):
    addr_s = rec["address"]
    try:
        src = DECOMP / rec["source"]
        text = src.read_text(errors="ignore")
        m = SYMRE.search(text)
        symbol = m.group(1) if m else \
            f"fn_{int(addr_s, 16):08x}"
        cname, opt = rec["build"].split("@")
        cfg = dict(ft.cprobe.COMPILERS[cname])
        cfg["extra"] = list(cfg.get("extra", [])) + \
            ["-include", str(CWTOOLS / "ghidra_types.h")] + \
            list(ft.BUILD_EXTRA_FLAGS)
        tag = f"sl_{symbol}_{cname}"
        obj = ft.cprobe.compile_obj(
            cfg, src, opt, tag,
            flags=ft._fp_hard_flags(src))
        cand = ft.cprobe.section_bytes(cfg, obj, symbol,
                                       f"{tag}_x")
        # Tidy the shared cprobe build dir: this run's
        # artefacts are measured, nothing downstream reads
        # them (the chain uses its own tags).
        for p in (obj, ft.cprobe.BUILD / f"{tag}_x.bin"):
            try:
                p.unlink()
            except OSError:
                pass
        return {"address": addr_s, "symbol": symbol,
                "build_bytes": len(cand)}
    except Exception as e:  # per-record: name it, never invent
        msg = str(e).strip().splitlines()
        return {"address": addr_s,
                "error": (msg[-1] if msg else repr(e))[:300]}


def main():
    man = json.loads(Path(sys.argv[1]).read_text())
    records = man["records"]
    workers = int(sys.argv[3]) if len(sys.argv) > 3 else 3
    out = []
    with Pool(workers) as pool:
        for i, r in enumerate(
                pool.imap_unordered(measure, records,
                                    chunksize=16)):
            out.append(r)
            if (i + 1) % 500 == 0:
                print(f"size_compile: {i + 1}/{len(records)}",
                      file=sys.stderr, flush=True)
    Path(sys.argv[2]).write_text(
        json.dumps({"results": out}, indent=1) + "\n")
    print(f"size_compile: {len(out)} results "
          f"({sum(1 for r in out if 'error' in r)} errors)",
          file=sys.stderr)


if __name__ == "__main__":
    main()
