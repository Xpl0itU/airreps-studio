import json, sys
sys.path.insert(0,'tools')
import ft_formed as ft
import gi_formed
import ha_produce
import fw_readjudicate as fwr
ft.BUILD_EXTRA_FLAGS = ["-fno-isolate-erroneous-paths-dereference","-fno-delete-null-pointer-checks"]
ft.PREFIX_MOD4_2 = True; ft.VMA_LINK = True; ft.FRAME_RELATIVIZE = True
ft.ENTRY_APSR = 0; ft.JOINT_STEERING = True; ft.JOINT_MAX_DEPTH = 12
ft.JOINT_BUDGET = 48; ft.GI_EXT = True; ft.M1 = False
IMAGE = ft.IMAGE.read_bytes()
pops = json.load(open("population-hb.json"))["functions"]
hb = {int(r["address"],16): r for r in pops}
tgt = 0x0824cec0
rec = hb[tgt]
table,_p,_e = ha_produce.analyse(tgt, rec["size"], IMAGE)
ft.HA_EXT = True; ft.HA_ENTRY = table
seen=[]
real_jc = gi_formed._joint_case
def jc(struct_, assignments, regs0, img, gi=False, m1v=None):
    seen.append({repr(k): v for k,v in assignments.items()})
    return real_jc(struct_, assignments, regs0, img, gi=gi, m1v=m1v)
gi_formed._joint_case = jc
try:
    res = gi_formed.adjudicate_sized(f"{tgt:#x}", rec["prior"], IMAGE, fwr.MD, rec["size"])
finally:
    gi_formed._joint_case = real_jc; ft.HA_EXT=False; ft.HA_ENTRY={}
json.dump({"fail": res["fail_detail"], "seen": seen}, open("hl-dbg7.json","w"), indent=1)
