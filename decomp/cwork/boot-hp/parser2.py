import sys, json
sys.path.insert(0, 'decomp/cwork/boot-ho')
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/tools')
import ho, bootregion_probe as bp
from pathlib import Path
E = 0x08006ba8
cand = ho.compile_cand(Path('decomp/cwork/boot-cn/sim/boot_08006ba8__08006ba8.c'), E, f"hp_{E:08x}")
orig = ho.BASELINE[E - ho.BASE: E - ho.BASE + 6412]
led = json.load(open('decomp/ledger-bootregion.json'))['functions']['0x08006ba8']
callees = frozenset(led['calls'])
blocks, complete = bp.cfg_blocks(orig, E)

def campaign(name, plan_list):
    """plan_list: list of (plan, pokes, case_list). Returns stats."""
    hits = set(); bad = []; compared = 0; skipped = 0
    for plan, pokes, case_list in plan_list:
        for regs, seed in case_list:
            o, oe = bp._run_stubbed(orig, E, ho.BASELINE, regs, seed, callees, plan, hits, pokes=pokes)
            if o is None:
                skipped += 1; continue
            c, ce = bp._run_stubbed(cand, E, ho.BASELINE, regs, seed, callees, plan, pokes=pokes)
            if c is None:
                bad.append(("cand-noreturn", seed)); continue
            compared += 1
            why = bp._stub_compare(o, c, True, False)
            if why: bad.append((why, seed))
    covered = {b for b, en in blocks.items() if any(b <= h < en for h in hits)}
    unc = sorted(set(blocks) - covered)
    clusters = []
    for b in unc:
        if clusters and b - clusters[-1][-1] <= 0x40: clusters[-1].append(b)
        else: clusters.append([b])
    print(f"{name}: compared {compared} skipped {skipped} div {bad[:3]}")
    print(f"  covered {len(covered)}/{len(blocks)}; clusters {[(hex(c[0]), len(c)) for c in clusters]}")
    return covered, bad

cases = bp._stub_cases(E)
# campaign A: flag byte zero (one-time init arm at 6e92) + zeroed sysram state pages
pokesA = [(0x0401664C, 1, 0), (0x04015000, 0x1000, 0), (0x04016000, 0x1000, 0)]
covA, _ = campaign("A flag0+zerostate", [(None, pokesA, cases)])
# campaign B: b84c steered to 0 (config block at 6eba) on top of A
planB = {"by_target": {0x0800B84C: 0}, "label": "b84c->0"}
covB, _ = campaign("B +b84c=0", [(None, pokesA, cases), (planB, pokesA, cases[:24])])
json.dump({"covA": len(covA), "covB": len(covB)}, open('decomp/cwork/boot-hp/parser2.json', 'w'))
