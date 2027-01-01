import json, hashlib, os
from pathlib import Path
WTS = {"oz": Path.home()/"workspace/airreps/oz-wt", "oc-p1a": Path.home()/"workspace/airreps/oc-p1a-wt",
       "oc-p1b": Path.home()/"workspace/airreps/oc-p1b-wt", "oc-p1c": Path.home()/"workspace/airreps/oc-p1c-wt",
       "oc-p1d": Path.home()/"workspace/airreps/oc-p1d-wt"}
ADDRS = "0x0822f010 0x082f3108 0x081dbf6c 0x082131d4 0x081f4838 0x081e4da8 0x08254a7c 0x082b99c8 0x0825e8fc 0x08267e78 0x0829d42c 0x081f41bc 0x08361df4 0x082b54c4 0x082c0948 0x082cacec 0x0828b0ec 0x082ec204 0x082eb60e 0x08357fac 0x08308ad0 0x081e61a8 0x082b08f8 0x082bb9d0 0x0833fa28 0x08222f38 0x082bd16c 0x0820fc80".split()
led = json.load(open(WTS["oz"]/"decomp/ledger.json"))
def md5(p):
    return hashlib.md5(p.read_bytes()).hexdigest() if p.exists() else None
out = {}
for a in ADDRS:
    ai = int(a,16); rs_rel = led[a]["c_conversion"]["source"]
    bank = f"{ai>>16:04x}"
    c_rel = f"src/app/{bank}/app_fn_{ai:08x}.c"
    lz_rel = f"cwork/lz/csrc/app_fn_{ai:08x}.c"
    rec = {"rs_rel": rs_rel, "c_rel": c_rel, "lz_rel": lz_rel}
    for kind, rel in (("rs", rs_rel), ("c", c_rel), ("lz", lz_rel)):
        rec[kind] = {b: md5(w/"decomp"/rel) for b,w in WTS.items()}
    out[a] = rec
    def diffs(kind):
        base = rec[kind]["oz"]
        return [b for b in ("oc-p1a","oc-p1b","oc-p1c","oc-p1d") if rec[kind][b] != base]
    print(a, "rs_diff:", diffs("rs"), "| c_diff:", diffs("c"), "| lz_diff:", diffs("lz"),
          "| oz c:", rec["c"]["oz"] is not None, "oz lz:", rec["lz"]["oz"] is not None)
json.dump(out, open(Path.home()/"workspace/airreps/oz-wt/decomp/cwork/oz/p3incb/source-diff.json","w"), indent=1)
