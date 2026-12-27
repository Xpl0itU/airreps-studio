import sys, json
sys.path.insert(0, 'decomp/cwork/boot-hs'); sys.path.insert(0, 'decomp/cwork/boot-hr')
import hs_lib as H, hr_lib, bootregion_probe as bp
from gen_encoding import S
from shapes import ZERO

gate = json.load(open('decomp/cwork/boot-hs/gate-hs1.json'))
gate_cov = H.covered_of({int(x) for x in gate['coverage']['hit_addrs']})
cases = bp._stub_cases(H.E)
want = ['F100h sb', 'F100g 40a4->0', 'F100h 4db2->0', 'A2', 'A3',
        'A13 sort2 swap', 'BIG mode2 tbl', 'E all-len0 N=1', 'B84C->0',
        'C1t', 'C2t', 'A6 4a3e->0', 'A9 5dc6->0 len1000']
out = {}
for nm, plan, pokes in S:
    if nm not in want: continue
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
    json.dump(out, open('decomp/cwork/boot-hs/apply_search2.json', 'w'), indent=1)
tot = set()
for v in out.values(): tot.update(int(g, 16) for g in v['gain'])
print('pairs:', len(out), 'blocks:', len(tot))
