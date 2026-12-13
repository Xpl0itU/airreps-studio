import json, subprocess, sys
from pathlib import Path
D = Path("/home/hatch/workspace/airreps/work/decomp")
lst = json.loads((D / sys.argv[1]).read_text())
res_path = D / "cwork/recovery-results.json"
res = json.loads(res_path.read_text()) if res_path.exists() else {}
for a in lst:
    if a in res:
        continue
    r = subprocess.run(
        ["/home/hatch/workspace/airreps/decomp-tools/venv/bin/python",
         str(D / "cwork/tools/coverage_recovery.py"), a],
        capture_output=True, text=True, timeout=1500, cwd=str(D))
    if r.returncode == 0:
        res[a] = json.loads(r.stdout.strip().splitlines()[-1])
    else:
        res[a] = {"address": a, "error": f"exit {r.returncode}"}
    res_path.write_text(json.dumps(res, indent=1))
    print(a, res[a], flush=True)
print("recovery driver done")
