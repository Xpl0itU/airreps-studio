import sys
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/tools')
import bootregion_probe as bp
from pathlib import Path
base = bp.BASELINE.read_bytes()
for sym, addr, size in (('boot_0800bb28', 0x0800bb28, 1248), ('boot_0800c008', 0x0800c008, 216)):
    src = Path(f'decomp/cwork/boot-cn/sim/{sym}__{sym[5:]}.c')
    cfg = bp.COMPILERS['gcc13']
    obj = bp.compile_obj(cfg, src, '-Os', sym+'_chk')
    cand = bp.vma_bytes(cfg, obj, sym, addr, sym+'_chk_Os')
    Path(f'decomp/cwork/boot-hu/{sym}.bin').write_bytes(cand)
    print(sym, 'cand len', len(cand))
