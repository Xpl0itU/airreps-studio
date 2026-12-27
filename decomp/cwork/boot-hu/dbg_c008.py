import sys
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/tools')
import bootregion_probe as bp
from pathlib import Path
base = bp.BASELINE.read_bytes()
addr, size = 0x0800C008, 216
orig = base[addr-0x08000000: addr-0x08000000+size]
cfg = bp.COMPILERS['gcc13']
src = Path('decomp/cwork/boot-hu/boot_0800c008.c')
obj = bp.compile_obj(cfg, src, '-Os', 'boot_0800c008_dbg')
cand = bp.vma_bytes(cfg, obj, 'boot_0800c008', addr, 'boot_0800c008_dbg_Os')
callees = frozenset({0x080060dc,0x080061d0,0x08006424,0x080065f4,0x08008af8,0x0800b8c0,0x0800bab4})
cases = bp._stub_cases(addr)
regs, seed = cases[0]
print('case0 regs:', [hex(x) for x in regs], 'seed', seed)
mm = bp.MMIO_POLL_MODELS[addr]
o, oerr = bp._run_stubbed(orig, addr, base, regs, seed, callees, None, None, mmio_models=mm)
print('orig:', 'OK' if o else oerr)
c, cerr = bp._run_stubbed(cand, addr, base, regs, seed, callees, None, None, mmio_models=mm)
print('cand:', 'OK' if c else cerr)
if o and c:
    print('compare:', bp._stub_compare(o, c, True))
