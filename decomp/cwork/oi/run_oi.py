#!/usr/bin/env python3
"""OI re-gate: relocated gate + fn_diff for the 8 NX-OA-convicted
records after the tail-call fixes, exact-hold vs the tier1-manifest
baseline. Adapted from nxoa/g1/run_g1.py (same drivers, same
corpora). Env: AE2RUN_BIN pinned by caller to the composed daemon
(md5 44506103fee29d3fa5b60304ab0f8e9c)."""
import json, os, subprocess, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
DECOMP = HERE.parent.parent
PY = sys.executable
WANT = "0x082aeb40 0x0821283c 0x08298d18 0x082d49f8 0x08294340 0x082b3e56 0x081e6128 0x0825644c".split()

def run(cmd):
    return subprocess.run(cmd, capture_output=True, text=True, env=dict(os.environ))

def attempt(fn, ok):
    r = fn()
    if ok(r): return r, 1
    r2 = fn(); return r2, 2

def main():
    manifest = {r["entry"]: r for r in json.loads((DECOMP/"cwork/oa/tier1/tier1-manifest.json").read_text())}
    rows = []
    for addr in WANT:
        rec = manifest[addr]; tag = addr[2:]; b = rec["baseline"]
        row = {"entry": addr, "cave": rec["cave"], "baseline": b}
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
        row["exact_hold"] = bool(gj) and gj.get("comparable",-1) >= b["comparable"] and gj.get("failures",1)==0 and gj.get("blocks_covered")==gj.get("blocks_total") and gj.get("blocks_total",-1) >= b["blocks_total"] and gj.get("verdict")==b["tier"]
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
        corp = fres.get("corpora") or {}
        jf = sum((corp.get(k) or {}).get("joint_fail", 0) for k in ("a", "b"))
        row["fndiff"] = {"corpora": corp, "comparable_total": fres.get("comparable_total"), "divergent_cases": fres.get("divergent_cases"), "joint_fail_total": jf, "reason": fres.get("reason")}
        if not gj or not fres:
            row["disposition"] = "INCONCLUSIVE"; row["reason"] = (g.stderr.strip()[-300:] or f.stderr.strip()[-300:])
        elif row["exact_hold"] and row["fndiff_verdict"]=="IDENTICAL" and jf==0:
            row["disposition"] = "FIXED-and-provable"; row["reason"] = "exact-hold + fn_diff IDENTICAL, joint_fail 0"
        else:
            row["disposition"] = "NOT-PROVEN"; row["reason"] = f"exact_hold={row['exact_hold']} gate(comp={gj.get('comparable')} fail={gj.get('failures')} blocks={gj.get('blocks_covered')}/{gj.get('blocks_total')} verdict={gj.get('verdict')}) fndiff={row['fndiff_verdict']} divergent={fres.get('divergent_cases')} joint_fail_total={jf}"
        rows.append(row)
        (HERE/"oi-account.json").write_text(json.dumps(rows, indent=1))
        print(addr, row["disposition"], row["reason"], flush=True)
    print("OI gate run done", len(rows), flush=True)
if __name__ == "__main__":
    main()
