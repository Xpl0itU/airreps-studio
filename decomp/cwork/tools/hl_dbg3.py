import sys, os, json
sys.path.insert(0,'tools')
os.environ["AE2RUN_CHAIN"]="0"; os.environ["AE2RUN_GROUND_TRUTH"]="1"
import unicorn
from unicorn import UC_HOOK_CODE
import ft_formed as ft
import gi_formed
IMAGE = ft.IMAGE.read_bytes(); FLASH = ft.FLASH
caller, size = 0x0824f324, 318
structd = ft.derive(caller, size, IMAGE)
regs0 = gi_formed.base_regs(structd)
image, pokes = ft.build_case(structd, "count2", ft.PROFILES[2][1], IMAGE)
code = IMAGE[caller-FLASH:caller-FLASH+size]
state={"pcs":[]}
real_uc = unicorn.Uc
def factory(*a, **kw):
    uc = real_uc(*a, **kw)
    orig_add = uc.hook_add
    def hook_add(htype, cb, *ha, **hkw):
        if htype == UC_HOOK_CODE:
            def wrapped(u, address, size_, user, _cb=cb):
                state["pcs"].append(address)
                return _cb(u, address, size_, user)
            return orig_add(htype, wrapped, *ha, **hkw)
        return orig_add(htype, cb, *ha, **hkw)
    uc.hook_add = hook_add
    return uc
out={"regs0":[hex(v) for v in regs0], "runs":[]}
for label, regs in [("base", list(regs0))] + [(f"r1={v}", list(regs0[:1])+[v]+list(regs0[2:])) for v in range(0,18)]:
    state["pcs"]=[]
    unicorn.Uc = factory
    try:
        r = ft.ae2._run_vma(code, caller, regs, image, 1000, pokes=pokes, cap=40000)
    finally:
        unicorn.Uc = real_uc
    out["runs"].append({"label":label, "err":str(r[0]), "steps":len(state["pcs"]), "site":0x0824f45c in state["pcs"], "pcs_tail":[hex(p) for p in state["pcs"][-4:]]})
json.dump(out, open("hl-dbg3.json","w"), indent=1)
