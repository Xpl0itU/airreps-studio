import sys
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/tools')
import bootregion_probe as bp
from pathlib import Path
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS, UC_HOOK_CODE
base = bp.BASELINE.read_bytes()
addr = 0x0800C008
cfg = bp.COMPILERS['gcc13']
src = Path('decomp/cwork/boot-hu/boot_0800c008.c')
obj = bp.compile_obj(cfg, src, '-Os', 'boot_0800c008_dbg')
cand = bp.vma_bytes(cfg, obj, 'boot_0800c008', addr, 'boot_0800c008_dbg_Os')
Path('decomp/cwork/boot-hu/cand_c008.bin').write_bytes(cand)
# monkeypatch: wrap _run_stubbed's Uc to add a PC ring buffer — simpler:
# re-run with unicorn directly replicating _run_stubbed is heavy; instead
# patch bp._run_stubbed to record last PCs via an extra hook is not
# possible from outside. Use emu trace via UC_HOOK_CODE added by
# temporarily editing a copy of the function source.
import inspect, textwrap
srcfn = inspect.getsource(bp._run_stubbed)
srcfn = srcfn.replace("uc.hook_add(UC_HOOK_MEM_INVALID, hook_invalid)",
"""uc.hook_add(UC_HOOK_MEM_INVALID, hook_invalid)
    trace = []
    def _tr(uc_, address, size, _):
        trace.append(address)
        if len(trace) > 200000: trace.pop(0)
    uc.hook_add(UC_HOOK_CODE, _tr)
    bp._last_trace = trace""")
ns = dict(bp.__dict__); ns['bp'] = bp
exec(srcfn, ns)
run2 = ns['_run_stubbed']
callees = frozenset({0x080060dc,0x080061d0,0x08006424,0x080065f4,0x08008af8,0x0800b8c0,0x0800bab4})
cases = bp._stub_cases(addr)
regs, seed = cases[0]
mm = bp.MMIO_POLL_MODELS[addr]
c, cerr = run2(cand, addr, base, regs, seed, callees, None, None, mmio_models=mm)
print('cand:', 'OK' if c else cerr)
tr = bp._last_trace
from collections import Counter
print('total traced:', len(tr))
print('most common PCs:', [(hex(a), n) for a, n in Counter(tr).most_common(8)])
print('last 12 PCs:', [hex(a) for a in tr[-12:]])
i = next(i for i,a in enumerate(tr) if a >= 0x0800C200)
print('first exit at trace idx', i, 'context:', [hex(a) for a in tr[max(0,i-14):i+3]])
