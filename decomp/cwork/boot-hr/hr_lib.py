import sys, json
sys.path.insert(0, 'decomp/cwork/boot-ho')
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
            E, f"hr_{E:08x}")
    return _cand

def covered_of(hits):
    return {b for b, en in BLOCKS.items() if any(b <= h < en for h in hits)}

def run_pair(plan=None, pokes=(), cases=None, collect=True):
    """Differential run of one shape. Returns (hits, compared, skipped, bad)."""
    if cases is None:
        cases = bp._stub_cases(E)
    hits = set(); bad = []; compared = skipped = 0
    for regs, seed in cases:
        o, oe = bp._run_stubbed(ORIG, E, ho.BASELINE, regs, seed, CALLEES,
                                plan, hits if collect else None, pokes=pokes)
        if o is None:
            skipped += 1; continue
        c, ce = bp._run_stubbed(cand(), E, ho.BASELINE, regs, seed, CALLEES,
                                plan, pokes=pokes)
        if c is None:
            bad.append(("cand-noreturn", seed, ce)); continue
        compared += 1
        why = bp._stub_compare(o, c, True, False)
        if why: bad.append((why, seed))
    return hits, compared, skipped, bad

def run_orig(plan=None, pokes=(), cases=None):
    """Original-only exploration run. Returns (hits, completed, skipped)."""
    if cases is None:
        cases = bp._stub_cases(E)
    hits = set(); done = skipped = 0
    for regs, seed in cases:
        o, oe = bp._run_stubbed(ORIG, E, ho.BASELINE, regs, seed, CALLEES,
                                plan, hits, pokes=pokes)
        if o is None: skipped += 1
        else: done += 1
    return hits, done, skipped

ZERO_POKES = [(0x0401664C, 1, 0), (0x04015000, 0x1000, 0),
              (0x04016000, 0x1000, 0)]
