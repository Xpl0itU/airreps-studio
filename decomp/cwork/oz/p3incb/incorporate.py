import json, hashlib, subprocess, shutil
from pathlib import Path
OZ = Path.home()/"workspace/airreps/oz-wt"
WTS = {"oc-p1a": Path.home()/"workspace/airreps/oc-p1a-wt","oc-p1b": Path.home()/"workspace/airreps/oc-p1b-wt",
       "oc-p1c": Path.home()/"workspace/airreps/oc-p1c-wt","oc-p1d": Path.home()/"workspace/airreps/oc-p1d-wt"}
d = json.load(open(OZ/"decomp/cwork/oz/p3incb/source-diff.json"))
def md5b(b): return hashlib.md5(b).hexdigest() if b is not None else None
def oz_hist(rel, ref):
    log = subprocess.run(["git","-C",str(OZ),"log",ref,"--format=%H","-1","--",f"decomp/{rel}"],capture_output=True,text=True).stdout.strip()
    if not log: return None
    s = subprocess.run(["git","-C",str(OZ),"show",f"{log}:decomp/{rel}"],capture_output=True)
    if s.returncode != 0: s = subprocess.run(["git","-C",str(OZ),"show",f"{log}^:decomp/{rel}"],capture_output=True)
    return md5b(s.stdout) if s.returncode==0 and s.stdout else None
report = {}
for a, rec in d.items():
    fix = [b for b in WTS if rec["rs"][b] != rec["rs"]["oz"]][0]
    w = WTS[fix]
    entry = {"fix_branch": fix, "files": []}
    # RS copy
    src = w/"decomp"/rec["rs_rel"]; dst = OZ/"decomp"/rec["rs_rel"]
    shutil.copyfile(src, dst)
    m = md5b(dst.read_bytes()); assert m == rec["rs"][fix], a
    entry["files"].append({"path": rec["rs_rel"], "kind": "rust", "md5": m, "from": fix})
    # C: fixed text = in-tree on fix branch else its lz cache
    csrc = w/"decomp"/rec["c_rel"]; cfrom = "in-tree"
    if not csrc.exists(): csrc = w/"decomp"/rec["lz_rel"]; cfrom = "lz-cache"
    cfix = md5b(csrc.read_bytes())
    oz_in = rec["c"]["oz"]; oz_pre = oz_in or oz_hist(rec["c_rel"], "oz-expansion")
    entry["c_fixed_md5"] = cfix; entry["c_source_on_fix_branch"] = cfrom
    entry["c_oz_prefix_md5"] = oz_pre; entry["c_changed_vs_oz_prefix"] = (cfix != oz_pre)
    if a == "0x0822f010":
        entry["c_action"] = "none — RS-side only fix (OC batch B); C twin unchanged, not copied"
    else:
        dstc = OZ/"decomp"/rec["c_rel"]; dstc.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(csrc, dstc)
        m2 = md5b(dstc.read_bytes()); assert m2 == cfix, a
        entry["c_action"] = f"restored at in-tree path fn_diff prefers, byte-identical to fix-branch {cfrom} text"
        entry["files"].append({"path": rec["c_rel"], "kind": "c", "md5": m2, "from": fix+":"+cfrom})
    report[a] = entry
    print(a, fix, "rs", entry["files"][0]["md5"][:8], "| C changed vs oz-prefix:", entry["c_changed_vs_oz_prefix"], "| cfrom", cfrom)
json.dump(report, open(OZ/"decomp/cwork/oz/p3incb/incorporation.json","w"), indent=1)
