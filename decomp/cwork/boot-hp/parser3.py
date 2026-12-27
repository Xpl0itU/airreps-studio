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
POKES = [(0x0401664C, 1, 0), (0x04015000, 0x1000, 0), (0x04016000, 0x1000, 0)]
cases = bp._stub_cases(E)[:8]
hits = set(); bad = []
def run(plan, regs, seed):
    o, oe = bp._run_stubbed(orig, E, ho.BASELINE, regs, seed, callees, plan, hits, pokes=POKES)
    if o is None: return
    c, ce = bp._run_stubbed(cand, E, ho.BASELINE, regs, seed, callees, plan, pokes=POKES)
    if c is None:
        bad.append(("cand-noreturn", seed, plan.get("label") if plan else None)); return
    why = bp._stub_compare(o, c, True, False)
    if why: bad.append((why, seed, plan.get("label") if plan else None))
for regs, seed in cases: run(None, regs, seed)
cov0 = {b for b, en in blocks.items() if any(b <= h < en for h in hits)}
print("base covered:", len(cov0))
# sweep the a40c output byte (written through r2 at the call) over command ids
for v in list(range(0, 40)) + [0x80, 0xFE, 0xFF]:
    plan = {"writes": {(0x0800A40C, 0): [(2, 0, 1, v)]}, "label": f"a40c out={v:#x}"}
    for regs, seed in cases[:4]: run(plan, regs, seed)
    cov = {b for b, en in blocks.items() if any(b <= h < en for h in hits)}
    if len(cov) > len(cov0):
        print(f"a40c out {v:#x}: covered {len(cov)} (+{len(cov)-len(cov0)})")
        cov0 = cov
print("final covered:", len(cov0), "/", len(blocks), "divergences:", bad[:4])
unc = sorted(set(blocks) - cov0)
clusters = []
for b in unc:
    if clusters and b - clusters[-1][-1] <= 0x40: clusters[-1].append(b)
    else: clusters.append([b])
print("clusters:", [(hex(c[0]), len(c)) for c in clusters])
json.dump({"covered": len(cov0), "uncovered": [hex(x) for x in unc], "bad": [str(x) for x in bad[:4]]},
          open('decomp/cwork/boot-hp/parser3.json', 'w'), indent=1)
