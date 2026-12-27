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
print("blocks:", len(blocks), "cfg complete:", complete)
hits = set(); bad = []; compared = 0; skipped = 0
for regs, seed in bp._stub_cases(E):
    o, oe = bp._run_stubbed(orig, E, ho.BASELINE, regs, seed, callees, None, hits)
    if o is None:
        skipped += 1; continue
    c, ce = bp._run_stubbed(cand, E, ho.BASELINE, regs, seed, callees, None)
    if c is None:
        bad.append(("cand-noreturn", seed)); continue
    compared += 1
    why = bp._stub_compare(o, c, True, False)
    if why: bad.append((why, seed))
covered = {b for b, en in blocks.items() if any(b <= h < en for h in hits)}
print(f"seeded: compared {compared} skipped {skipped} divergences {bad}")
print(f"covered {len(covered)}/{len(blocks)}")
unc = sorted(set(blocks) - covered)
# cluster uncovered by gaps > 0x40
clusters = []
for b in unc:
    if clusters and b - clusters[-1][-1] <= 0x40: clusters[-1].append(b)
    else: clusters.append([b])
print("uncovered clusters:", [(hex(c[0]), len(c)) for c in clusters])
json.dump({"covered": len(covered), "total": len(blocks),
           "uncovered": [hex(x) for x in unc]},
          open('decomp/cwork/boot-hp/parser-seeded.json', 'w'), indent=1)
