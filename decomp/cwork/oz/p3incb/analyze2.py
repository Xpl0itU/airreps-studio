import json, hashlib, subprocess
from pathlib import Path
OZ = Path.home()/"workspace/airreps/oz-wt"
WTS = {"oc-p1a": Path.home()/"workspace/airreps/oc-p1a-wt","oc-p1b": Path.home()/"workspace/airreps/oc-p1b-wt",
       "oc-p1c": Path.home()/"workspace/airreps/oc-p1c-wt","oc-p1d": Path.home()/"workspace/airreps/oc-p1d-wt"}
d = json.load(open(OZ/"decomp/cwork/oz/p3incb/source-diff.json"))
def md5b(b): return hashlib.md5(b).hexdigest() if b is not None else None
for a, rec in d.items():
    ai = int(a,16); fix = [b for b in WTS if rec["rs"][b] != rec["rs"]["oz"]][0]
    w = WTS[fix]
    cpath = w/"decomp"/rec["c_rel"]; lzpath = w/"decomp"/rec["lz_rel"]
    c_fix = md5b(cpath.read_bytes()) if cpath.exists() else None
    lz_fix = md5b(lzpath.read_bytes()) if lzpath.exists() else None
    # oz history recovery
    log = subprocess.run(["git","-C",str(OZ),"log","--all","--format=%H","-1","--",f"decomp/{rec['c_rel']}"],capture_output=True,text=True).stdout.strip()
    hist = None
    if log:
        s = subprocess.run(["git","-C",str(OZ),"show",f"{log}:decomp/{rec['c_rel']}"],capture_output=True)
        if s.returncode != 0: s = subprocess.run(["git","-C",str(OZ),"show",f"{log}^:decomp/{rec['c_rel']}"],capture_output=True)
        if s.returncode == 0 and s.stdout: hist = md5b(s.stdout)
    ozc = rec["c"]["oz"]
    print(f"{a} fix={fix} c_fix_intree={c_fix} lz_fix={lz_fix} oz_c_intree={ozc} oz_hist={hist} C_changed={ (c_fix or lz_fix) != (ozc or hist) }")
