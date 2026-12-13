import json, subprocess, sys, os
from pathlib import Path
D = Path("/home/hatch/workspace/airreps/work/decomp")
lst = json.loads((D / sys.argv[1]).read_text())
out = sys.argv[2]
env = dict(os.environ)
env["PATH"] = "/usr/lib/llvm-23/bin:" + env["PATH"]
for a in lst:
    cur = json.loads((D / out).read_text())["adjudications"] \
        if (D / out).exists() else {}
    if a in cur:
        continue
    (D / "cwork/verify-one.json").write_text(json.dumps([a]))
    r = subprocess.run(
        ["/home/hatch/workspace/airreps/decomp-tools/venv/bin/python",
         str(D / "cwork/tools/verify_band.py"),
         "--merged", str(D / "cwork/results-band2.json"),
         "--out", str(D / out),
         "--addrs", str(D / "cwork/verify-one.json")],
        capture_output=True, text=True, timeout=1200, env=env, cwd=str(D))
    with open(D / "cwork/verify-driver.log", "a") as f:
        f.write(f"{a}: exit {r.returncode}\n")
    print(a, "exit", r.returncode, flush=True)
print("driver done")
