#!/usr/bin/env python3
"""NXOA-G1 independent re-gate: relocated gate + fn_diff per record,
exact-hold vs ledger baseline in tier1-manifest.json.
Usage: run_g1.py <shard_idx> <num_shards>  (writes account-shard-<i>.json)
Env: AE2RUN_BIN must be pinned by caller."""
import json, os, subprocess, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent.parent
PY = sys.executable
WANT = "0x082aeb40 0x082abfb8 0x082b8484 0x082cc010 0x0821a27a 0x082b7c4c 0x082e8c66 0x0834a2cc 0x082124a4 0x0821283c 0x0821e0c0 0x0829b89c 0x082b4a98 0x081ecfe8 0x08202fd0 0x0834b6d0 0x0820ecd4 0x08298d18 0x08240064 0x082d49f8 0x081ddc9c 0x0820ebcc 0x08294340 0x08281f64".split()

def run(cmd):
    return subprocess.run(cmd, capture_output=True, text=True, env=dict(os.environ))

def attempt(fn, ok):
    r = fn(); 
    if ok(r): return r, 1
    r2 = fn(); return r2, 2

def main():
    shard, nsh = int(sys.argv[1]), int(sys.argv[2])
    manifest = {r["entry"]: r for r in json.loads((DECOMP/"cwork/oa/tier1/tier1-manifest.json").read_text())}
    rows = []
    for idx, addr in enumerate(WANT):
        if idx % nsh != shard: continue
        rec = manifest[addr]; tag = addr[2:]; b = rec["baseline"]
        row = {"entry": addr, "cave": rec["cave"], "baseline": b}
        # (a) gate, retry once on error (unparseable / empty)
        def gate():
            return run([PY, str(DECOMP/"cwork/tools/oa_gate_driver.py"), addr, str(rec["census_span"]), rec["source"], rec["config"], rec["entry_symbol"], rec["cave"]])
        def gate_ok(r):
            try: json.loads(r.stdout.strip().splitlines()[-1]); return True
            except Exception: return False
        g, gtry = attempt(gate, gate_ok)
        (HERE/f"gate-{tag}.log").write_text(g.stdout+"\nSTDERR:\n"+g.stderr)
        try: gj = json.loads(g.stdout.strip().splitlines()[-1])
        except Exception: gj = {}
        (HERE/f"gate-{tag}.json").write_text(json.dumps(gj, indent=1))
        row["gate"] = gj; row["gate_attempts"] = gtry
        row["gate_error"] = None if gj else (g.stderr.strip()[-500:] or g.stdout.strip()[-500:])
        row["exact_hold"] = bool(gj) and gj.get("comparable",-1) >= b["comparable"] and gj.get("failures",1)==0 and gj.get("blocks_covered")==gj.get("blocks_total") and gj.get("blocks_total",-1) >= b["blocks_total"] and gj.get("verdict")==b["tier"]
        # (b) fn_diff, retry once on error (missing/unparseable out file or no results)
        outp = HERE/f"fndiff-{tag}.json"
        def fd():
            if outp.exists(): outp.unlink()
            return run([PY, str(DECOMP/"cwork/tools/oa_fn_diff.py"), addr, rec["cave"], "--corpora", "a,b,c", "--out", str(outp)])
        def fd_ok(r):
            try: return bool(json.loads(outp.read_text())["results"][0])
            except Exception: return False
        f, ftry = attempt(fd, fd_ok)
        (HERE/f"fndiff-{tag}.log").write_text(f.stdout+"\nSTDERR:\n"+f.stderr)
        row["fndiff_attempts"] = ftry
        try: fres = json.loads(outp.read_text())["results"][0]
        except Exception: fres = {}
        row["fndiff_verdict"] = fres.get("verdict")
        row["fndiff"] = {"corpora": fres.get("corpora"), "comparable_total": fres.get("comparable_total"), "divergent_cases": fres.get("divergent_cases"), "reason": fres.get("reason")}
        row["fndiff_error"] = None if fres else (f.stderr.strip()[-500:] or f.stdout.strip()[-500:])
        # disposition
        if not gj or not fres:
            row["disposition"] = "INCONCLUSIVE"; row["reason"] = row["gate_error"] or row["fndiff_error"] or "empty result"
        elif row["exact_hold"] and row["fndiff_verdict"]=="IDENTICAL":
            row["disposition"] = "CONFIRMS-OA"; row["reason"] = "exact-hold + fn_diff IDENTICAL"
        else:
            row["disposition"] = "CONVICTS-OA"; row["reason"] = f"exact_hold={row['exact_hold']} gate(comp={gj.get('comparable')} fail={gj.get('failures')} blocks={gj.get('blocks_covered')}/{gj.get('blocks_total')} verdict={gj.get('verdict')}) fndiff={row['fndiff_verdict']} divergent={fres.get('divergent_cases')}"
        rows.append(row)
        (HERE/f"account-shard-{shard}.json").write_text(json.dumps(rows, indent=1))
        print(addr, row["disposition"], row["reason"], flush=True)
    print("shard done", shard, len(rows), flush=True)
if __name__ == "__main__": main()
