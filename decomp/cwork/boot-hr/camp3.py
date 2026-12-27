import sys, json
sys.path.insert(0, 'decomp/cwork/boot-hr')
import hr_lib as H
import bootregion_probe as bp

ALL = bp._stub_cases(H.E)
base_hits, _, _ = H.run_orig(None, H.ZERO_POKES, ALL)
base_cov = H.covered_of(base_hits)
print(f"baseline(104): {len(base_cov)}/401")

def shape(name, plan=None, pokes=(), cases=None):
    hits, done, skip = H.run_orig(plan, tuple(H.ZERO_POKES) + tuple(pokes),
                                  cases or ALL)
    cov = H.covered_of(hits)
    gain = sorted(cov - base_cov)
    print(f"{name}: total {len(cov)}/401 done {done} skip {skip} gain {len(gain)}")
    print("   gained:", [hex(x) for x in gain])
    return cov, gain

tags1 = [(0x040093CE + 0x12 * i, 1, 2 + i) for i in range(18)]
shape("T1 tags 2..19", pokes=tags1)
tags2 = [(0x040093CE + 0x12 * i, 1, t) for i, t in
         enumerate([20, 21, 22, 23, 0xFF] + [0xFF] * 13)]
shape("T2 tags 20..23,FF", pokes=tags2)
