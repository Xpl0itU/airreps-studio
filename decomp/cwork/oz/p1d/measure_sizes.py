#!/usr/bin/env python3
"""OZ P1-D compile-only size measurement for Block-5 records.

Per record, compiles the Rust candidate through the exact OA
path that produces cand_blob_bytes in oa_gate_driver.py
(oa_reloc.make_relocated_compile wrapping fw_opt_driver_rs,
ft_formed._link_extract) but WITHOUT adjudication: no daemon,
no gate, no placement. Cave := stock entry (blob length is
link-address independent; the mod4-2 prefix is stripped in
both geometries, cf. oa_reloc).

Two builds per record:
  standing: no NY env (chain recipe from the ledger proof).
  recipe:   snapshot-6 NY recipe where rs_after present —
            rs_recipe o3   -> NY_RS_OPT=3
            rs_recipe json -> RUSTC_BOOTSTRAP=1 +
                              NY_RS_TARGET_DIR=ny-json-scratch
            (c_recipe affects only the C leg, not the Rust
            blob, so it is recorded but not applied.)
Failures are recorded verbatim (exception class + message);
the size stays empty for that build.

Usage: measure_sizes.py [addr ...]   (default: all Block 5)
Writes p1d/size-<tag>.json per record (skips existing).
"""
import csv, json, os, re, sys, time
from pathlib import Path

DECOMP = Path(__file__).resolve().parents[3]
OZ = DECOMP / "cwork/oz"
OUT = OZ / "p1d"
sys.path.insert(0, str(DECOMP / "cwork/tools"))
sys.path.insert(0, str(DECOMP / "tools"))

import importlib.util
spec = importlib.util.spec_from_file_location(
    "fw_opt_driver_rs", DECOMP / "tools/fw-opt/fw_opt_driver_rs.py")
RS = importlib.util.module_from_spec(spec)
spec.loader.exec_module(RS)
ft = RS.ft
import oa_reloc  # noqa: E402

NYT = str(Path.home() / "workspace/airreps/ny-json-scratch")
NY_KEYS = ("NY_RS_OPT", "NY_RS_TARGET_DIR", "NY_RS_EXTRA",
           "NY_C_OPT", "NY_C_EXTRA", "RUSTC_BOOTSTRAP")

led = json.loads((DECOMP / "ledger.json").read_text())
snap = {r["address"]: r for r in csv.DictReader(
    open(DECOMP / "cwork/nb-benchmarks-snapshot6.csv"))}
rows = [r for r in csv.DictReader(open(OZ / "oz-worklist-ranked.csv"))
        if r["block"] == "5"]


def ledger_cfg(addr):
    proof = led[addr]["c_conversion"]["proof"]
    m = re.search(r"chain recipe ([A-Za-z0-9]+@[A-Za-z0-9-]+)", proof)
    return m.group(1) if m else "gcc13@-Os"


def measure(addr):
    tag = addr[2:]
    src_rel = led[addr]["c_conversion"]["source"]
    src = DECOMP / src_rel
    symbol = Path(src_rel).stem
    span = int(led[addr]["size"])
    build = ledger_cfg(addr)
    cname, opt = build.split("@")
    cfg = dict(ft.cprobe.COMPILERS[cname])
    cfg["extra"] = list(cfg.get("extra", [])) + \
        ["-include", str(DECOMP / "cwork/tools/ghidra_types.h")] + \
        list(ft.BUILD_EXTRA_FLAGS)
    RS.RS_ENTRY_SYMBOL = symbol
    compile_fn = oa_reloc.make_relocated_compile(RS, int(addr, 16))
    s = snap[addr]
    acc = {"addr": addr, "source": src_rel, "symbol": symbol,
           "census_span": span, "chain_build": build,
           "rs_recipe": s["rs_recipe"], "c_recipe": s["c_recipe"],
           "rs_after_insns": s["rs_after_insns"]}
    builds = [("standing", {})]
    if s["rs_after_insns"]:
        env = {}
        if s["rs_recipe"] == "o3":
            env["NY_RS_OPT"] = "3"
        elif s["rs_recipe"] == "json":
            env = {"RUSTC_BOOTSTRAP": "1", "NY_RS_TARGET_DIR": NYT}
        builds.append(("recipe", env))
    for kind, env in builds:
        for k in NY_KEYS:
            os.environ.pop(k, None)
        os.environ.update(env)
        t0 = time.time()
        try:
            blob = compile_fn(cfg, src, opt, symbol, int(addr, 16),
                              span, f"ozmeas_{tag}_{kind}")
            acc[kind] = {"bytes": len(blob),
                         "secs": round(time.time() - t0, 2)}
        except Exception as ex:  # failure class verbatim
            acc[kind] = {"bytes": None,
                         "error": f"{type(ex).__name__}: {ex}",
                         "secs": round(time.time() - t0, 2)}
    for k in NY_KEYS:
        os.environ.pop(k, None)
    return acc


def main():
    OUT.mkdir(exist_ok=True)
    want = sys.argv[1:]
    for r in rows:
        addr = r["address"]
        if want and addr not in want:
            continue
        f = OUT / f"size-{addr[2:]}.json"
        if f.exists():
            print("skip done", addr, flush=True)
            continue
        acc = measure(addr)
        f.write_text(json.dumps(acc, indent=1))
        print(addr, acc["standing"], acc.get("recipe"), flush=True)


if __name__ == "__main__":
    main()
