import json, os, sys
sys.path.insert(0,'tools')
os.environ["AE2RUN_CHAIN"]="0"; os.environ["AE2RUN_GROUND_TRUTH"]="1"
exec(open("tools/hl_exp2d.py").read().split("callees = ft._callees_for")[0])
import unicorn
from unicorn import UC_HOOK_CODE
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3, UC_ARM_REG_SP
callees = ft._callees_for(orig, tgt)
kw = {"cap": 300000, "pokes": pokes, "call_model": cm, "entry_apsr": 0, "callees": callees}
state={"steps":[]}
real_uc = unicorn.Uc
def factory(*a, **kw2):
    uc = real_uc(*a, **kw2)
    orig_add = uc.hook_add
    def hook_add(htype, cb, *ha, **hkw):
        if htype == UC_HOOK_CODE:
            def wrapped(u, address, size_, user, _cb=cb):
                state["steps"].append([address, u.reg_read(UC_ARM_REG_R0), u.reg_read(UC_ARM_REG_R1), u.reg_read(UC_ARM_REG_R2), u.reg_read(UC_ARM_REG_R3), u.reg_read(UC_ARM_REG_SP)])
                return _cb(u, address, size_, user)
            return orig_add(htype, wrapped, *ha, **hkw)
        return orig_add(htype, cb, *ha, **hkw)
    uc.hook_add = hook_add
    return uc
for label, code in (("orig", orig), ("cand", cand)):
    state["steps"]=[]
    unicorn.Uc = factory
    try:
        r = ft.ae2._run_vma(code, tgt, regs, image, 20000, **kw)
    finally:
        unicorn.Uc = real_uc
    print(label, "err", r[1], "steps", len(state["steps"]))
    for s in state["steps"]:
        print("  ", hex(s[0]), "r0", hex(s[1]), "r1", hex(s[2]), "r2", hex(s[3]), "r3", hex(s[4]), "sp", hex(s[5]))
