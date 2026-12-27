import json, os, sys
sys.path.insert(0,'tools')
import ft_formed as ft
import gi_formed
import ha_produce
import fw_readjudicate as fwr
print("env CHAIN:", os.environ.get("AE2RUN_CHAIN"), "GT:", os.environ.get("AE2RUN_GROUND_TRUTH"))
print("ae2 module:", ft.ae2.__name__ if hasattr(ft.ae2,'__name__') else ft.ae2)
IMAGE = ft.IMAGE.read_bytes()
pops = json.load(open("population-hb.json"))["functions"]
hb = {int(r["address"],16): r for r in pops}
tgt = 0x0824cec0
rec = hb[tgt]
table,_p,_e = ha_produce.analyse(tgt, rec["size"], IMAGE)
ft.HA_EXT = True; ft.HA_ENTRY = table
res = gi_formed.adjudicate_sized(f"{tgt:#x}", rec["prior"], IMAGE, fwr.MD, rec["size"])
ft.HA_EXT = False; ft.HA_ENTRY = {}
print("comparable", res["comparable"], "fail", res["fail_detail"])
