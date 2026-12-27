import json, os, sys
sys.path.insert(0,'tools')
os.environ["AE2RUN_CHAIN"]="0"; os.environ["AE2RUN_GROUND_TRUTH"]="1"
import unicorn
from unicorn import UC_HOOK_CODE
import ft_formed as ft
import gi_formed
IMAGE = ft.IMAGE.read_bytes(); FLASH = ft.FLASH
real_run = ft.ae2._run_vma
hits=[]
real_uc = unicorn.Uc
def factory(*a, **kw):
    uc = real_uc(*a, **kw)
    orig_add = uc.hook_add
    def hook_add(htype, cb, *ha, **hkw):
        if htype == UC_HOOK_CODE:
            def wrapped(u, address, size_, user, _cb=cb):
                hits.append(address)
                return _cb(u, address, size_, user)
            return orig_add(htype, wrapped, *ha, **hkw)
        return orig_add(htype, cb, *ha, **hkw)
    uc.hook_add = hook_add
    return uc
tgt, size = 0x0824f230, 112
structd = ft.derive(tgt, size, IMAGE)
regs0 = gi_formed.base_regs(structd)
image, pokes = ft.build_case(structd, "count2", ft.PROFILES[2][1], IMAGE)
code = IMAGE[tgt-FLASH:0x08255704+70-FLASH]
unicorn.Uc = factory
try:
    r = real_run(code, tgt, list(regs0), image, 1000, pokes=pokes, cap=40000)
finally:
    unicorn.Uc = real_uc
from collections import Counter
c = Counter(hits)
json.dump({"err": str(r[1])[:60], "exit_r0": f"{r[0][0][0]:#x}" if r[0] else None,
           "steps": len(hits), "entry_hits": c.get(tgt,0), "p252": c.get(0x0824f252,0),
           "top": [[hex(k),v] for k,v in c.most_common(8)],
           "first10": [hex(h) for h in hits[:10]]}, open("hl-dbg4.json","w"), indent=1)
