import sys, json
sys.path.insert(0, 'decomp/cwork/boot-hs'); sys.path.insert(0, 'decomp/cwork/boot-hr')
import hs_lib as H, hr_lib, bootregion_probe as bp
from gen_encoding import S
from shapes import ZERO, SHAPES, segtable, F100A, R3

gate = json.load(open('decomp/cwork/boot-hs/gate-hs1.json'))
gate_cov = H.covered_of({int(x) for x in gate['coverage']['hit_addrs']})
allcases = bp._stub_cases(H.E)
regs_variants = [allcases[0][0], allcases[3][0]]
seeds = [s for _, s in allcases]

shapes = {}
for nm, plan, pokes in S:
    shapes[nm] = (plan, pokes)
# extra multi-segment variants
shapes['A3x5'] = (F100A, segtable(5, [(0x08014000, 0x1000, 0x08014000),
                                      (0x08016000, 0x2000, 0x08016000),
                                      (0x08018000, 0, 0x08018000),
                                      (0x0801A000, 0x800, 0x0801A000),
                                      (0x0801C000, 0x4000, 0x0801C000)]))
shapes['A3mode1'] = (F100A, segtable(3, R3, mode=1))
shapes['A3mode2'] = (F100A, segtable(3, R3, mode=2))
want = ['F100h sb', 'F100g 40a4->0', 'A2', 'A3', 'A13 sort2 swap',
        'A3x5', 'A3mode1', 'A3mode2', 'A5 mode1' if 'A5 mode1' in shapes else 'A5']
out = {}
for nm in want:
    if nm not in shapes: continue
    plan, pokes = shapes[nm]
    pk = tuple(ZERO) + tuple(pokes)
    for vi, regs in enumerate(regs_variants):
        for seed in seeds:
            hits = set()
            bp._run_stubbed(H.ORIG, H.E, hr_lib.ho.BASELINE, regs, seed,
                            H.CALLEES, plan, hits, pokes=pk)
            gain = sorted(H.covered_of(hits) - gate_cov)
            if gain:
                key = f"{nm}|v{vi}|{seed}"
                out[key] = [hex(g) for g in gain]
    print(nm, 'done', flush=True)
    json.dump(out, open('decomp/cwork/boot-hs/apply_search.json', 'w'), indent=1)
tot = set()
for v in out.values(): tot.update(int(g, 16) for g in v)
print('pairs with gain:', len(out), 'blocks:', len(tot))
