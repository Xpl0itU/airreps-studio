import sys, json
sys.path.insert(0, 'decomp/cwork/boot-hs')
sys.path.insert(0, 'decomp/cwork/boot-hr')
import hs_lib as H
import bootregion_probe as bp
import hr_lib
from gen_encoding import S
from shapes import ZERO

base = json.load(open('decomp/cwork/boot-hs/gate-baseline.json'))
hits = {int(x) for x in base['coverage']['hit_addrs']}
gate_cov = H.covered_of(hits)
print('gate covered:', len(gate_cov), flush=True)

cases = bp._stub_cases(H.E)[:8]
out = {}
for si, (name, plan, pokes) in enumerate(S):
    pk = tuple(ZERO) + tuple(pokes)
    for ci, (regs, seed) in enumerate(cases):
        hits1 = set()
        o, oe = bp._run_stubbed(H.ORIG, H.E, hr_lib.ho.BASELINE, regs, seed,
                                H.CALLEES, plan, hits1, pokes=pk)
        cov = H.covered_of(hits1)
        gain = sorted(cov - gate_cov)
        if gain:
            out[f"{si}:{ci}"] = {"shape": name, "case": ci, "seed": seed,
                                 "regs": regs, "gain": [hex(g) for g in gain],
                                 "completed": o is not None}
            print(f"{name} case{ci} seed {seed}: gain {len(gain)} "
                  f"done={o is not None}", flush=True)
    json.dump(out, open('decomp/cwork/boot-hs/seed_sweep.json', 'w'), indent=1)
allgain = set()
for v in out.values():
    allgain.update(int(g, 16) for g in v['gain'])
print('pairs with gain:', len(out), 'blocks coverable:', len(allgain))
