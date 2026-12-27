import json, os, sys
sys.path.insert(0,'tools')
os.environ["AE2RUN_CHAIN"]="0"; os.environ["AE2RUN_GROUND_TRUTH"]="1"
import ft_formed as ft
import gi_formed
import ha_produce
import fw_readjudicate as fwr
IMAGE = ft.IMAGE.read_bytes()
pops = json.load(open("population-hb.json"))["functions"]
hb = {int(r["address"],16): r for r in pops}
tgt = 0x0824cec0
rec = hb[tgt]; size = rec["size"]; prior = rec["prior"]
table,_p,_e = ha_produce.analyse(tgt, size, IMAGE)
ft.HA_EXT = True; ft.HA_ENTRY = table
seen=[]
real_jc = gi_formed._joint_case
def jc(struct_, assignments, regs0, img, gi=False, m1v=None):
    r = real_jc(struct_, assignments, regs0, img, gi=gi, m1v=m1v)
    seen.append({str(k): v for k,v in assignments.items()})
    return r
gi_formed._joint_case = jc
try:
    res = gi_formed.adjudicate_sized(f"{tgt:#x}", prior, IMAGE, fwr.MD, size)
finally:
    gi_formed._joint_case = real_jc; ft.HA_EXT=False; ft.HA_ENTRY={}
json.dump({"fail": res["fail_detail"], "comparable": res["comparable"], "joint_seen": seen,
           "joint_cases": [{"status": c["status"], "assignments": c.get("assignments")} for c in res["cases"] if c.get("joint")]}, open("hl-dbg5.json","w"), indent=1)
