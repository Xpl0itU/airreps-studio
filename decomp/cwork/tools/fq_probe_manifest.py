#!/usr/bin/env python3
"""fq_probe_manifest — probe every entry of a small manifest
({functions: {addr: entry}}) with ae2_probe.probe_fn and write
a merged-format results file. Task FQ hand-candidate route."""
import argparse, importlib.util, json, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
sys.path.insert(0, str(HERE)); sys.path.insert(0, str(DECOMP / "tools"))
_spec = importlib.util.spec_from_file_location("ae2_probe", HERE / "ae2_probe.py")
ae2 = importlib.util.module_from_spec(_spec); _spec.loader.exec_module(ae2)

ap = argparse.ArgumentParser()
ap.add_argument("--manifest", required=True)
ap.add_argument("--out", required=True)
ap.add_argument("--cases", type=int, default=32)
args = ap.parse_args()
man = json.loads((DECOMP / args.manifest).read_text())
outp = DECOMP / args.out
out = {"functions": {}}
if outp.exists():
    out = json.loads(outp.read_text())
for addr_s, fn in sorted(man["functions"].items()):
    if addr_s in out["functions"]:
        continue
    res, _, _ = ae2.probe_fn(fn, args.cases)
    out["functions"][addr_s] = res
    outp.write_text(json.dumps(out, indent=1))
    print(f"{addr_s} {fn['symbol']}: {res['tier']} — {(res.get('tier_detail') or '')[:140]}", flush=True)
