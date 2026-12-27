import sys, json
sys.path.insert(0, 'decomp/cwork/boot-ho')
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/tools')
import ho, bootregion_probe as bp
from pathlib import Path
E = 0x08006ba8
src = Path('decomp/cwork/boot-cn/sim/boot_08006ba8__08006ba8.c')
cand = ho.compile_cand(src, E, f"hp_{E:08x}")
orig = ho.BASELINE[E - ho.BASE: E - ho.BASE + 6412]
led = json.load(open('decomp/ledger-bootregion.json'))['functions']['0x08006ba8']
callees = led['calls']
print("callees:", len(callees))
verdict, detail, cov = bp.semantic_check_nonleaf(orig, cand, E, ho.BASELINE, callees, True, False)
print(verdict, "|", detail)
if cov: print("coverage:", cov.get('covered'), "/", cov.get('total'))
