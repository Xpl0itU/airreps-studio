import sys, json
sys.path.insert(0, 'decomp/cwork/boot-hs'); sys.path.insert(0, 'decomp/cwork/boot-hr')
import hs_lib as H, hr_lib, bootregion_probe as bp
from gen_encoding import S
from shapes import ZERO, segtable, F100A, R1, R3, CB

gate = json.load(open('decomp/cwork/boot-hs/gate-hs1.json'))
gate_cov = H.covered_of({int(x) for x in gate['coverage']['hit_addrs']})
cases = bp._stub_cases(H.E)
shapes = {}
for nm, plan, pokes in S: shapes[nm] = (plan, pokes)
plan_h, pokes_h = shapes['F100h sb']
variants = {
 'A4': (F100A, segtable(1, R1, mode=2)),
 'A3m2': (F100A, segtable(3, R3, mode=2)),
 'A5rec': (F100A, segtable(5, [(0x08014000, 0x1000, 0x08014000),
                               (0x08016000, 0x2000, 0x08016000),
                               (0x08018000, 0, 0x08018000),
                               (0x0801A000, 0x800, 0x0801A000),
                               (0x0801C000, 0x4000, 0x0801C000)])),
 'sb 4a3e->0': (dict(plan_h, by_target={**plan_h.get('by_target', {}), 0x08004A3E: 0}), pokes_h),
 'sess cb a40c-w': ({"writes": {(0x0800A40C, 0): [(2, 0, 1, 1)]}},
                    [(0x04005F89, 1, 3)] + [(0x04005F8A + i, 1, b) for i, b in enumerate(b"012")] + CB + [(0x30002128, 4, 0)]),
}
out = {}
for nm, (plan, pokes) in variants.items():
    pk = tuple(ZERO) + tuple(pokes)
    for ci, (regs, seed) in enumerate(cases):
        hits = set()
        bp._run_stubbed(H.ORIG, H.E, hr_lib.ho.BASELINE, regs, seed,
                        H.CALLEES, plan, hits, pokes=pk)
        gain = sorted(H.covered_of(hits) - gate_cov)
        if gain:
            out[f"{nm}|{ci}"] = {"regs": regs, "seed": seed,
                                 "gain": [hex(g) for g in gain]}
    print(nm, 'done', flush=True)
    json.dump(out, open('decomp/cwork/boot-hs/apply_search3.json', 'w'), indent=1)
tot = set()
for v in out.values(): tot.update(int(g, 16) for g in v['gain'])
print('pairs:', len(out), 'blocks:', len(tot), sorted(hex(t) for t in tot))
