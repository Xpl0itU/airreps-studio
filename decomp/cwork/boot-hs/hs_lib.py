import sys, json
sys.path.insert(0, 'decomp/cwork/boot-ho')
sys.path.insert(0, 'decomp/cwork/boot-hr')
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/tools')
import ho, bootregion_probe as bp
from pathlib import Path
E = 0x08006ba8
SZ = 6412
ORIG = ho.BASELINE[E - ho.BASE: E - ho.BASE + SZ]
LED = json.load(open('decomp/ledger-bootregion.json'))['functions']['0x08006ba8']
CALLEES = frozenset(LED['calls'])
BLOCKS, COMPLETE = bp.cfg_blocks(ORIG, E)
_cand = None
def cand():
    global _cand
    if _cand is None:
        _cand = ho.compile_cand(
            Path('decomp/cwork/boot-cn/sim/boot_08006ba8__08006ba8.c'),
            E, f"hs_{E:08x}")
    return _cand

def covered_of(hits):
    return {b for b, en in BLOCKS.items() if any(b <= h < en for h in hits)}

def gate(cand_bytes=None):
    return bp.semantic_check_nonleaf(
        ORIG, cand() if cand_bytes is None else cand_bytes, E,
        ho.BASELINE, callees=CALLEES)
