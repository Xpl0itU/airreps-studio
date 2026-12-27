import sys, json
sys.path.insert(0, 'decomp/cwork/boot-hr')
import hr_lib as H
import bootregion_probe as bp

CASES = bp._stub_cases(H.E)[:8]
base_hits, _, _ = H.run_orig(None, H.ZERO_POKES, CASES)
base_cov = H.covered_of(base_hits)
print(f"baseline(8): {len(base_cov)}/401")

def shape(name, plan=None, pokes=(), cases=None):
    hits, done, skip = H.run_orig(plan, tuple(H.ZERO_POKES) + tuple(pokes),
                                  cases or CASES)
    cov = H.covered_of(hits)
    gain = sorted(cov - base_cov)
    print(f"{name}: total {len(cov)} done {done} skip {skip} gain {len(gain)}")
    print("   gained:", [hex(x) for x in gain])
    return cov

CB = [(0x04015164, 1, 1), (0x040150EC, 4, 0x30002000),
      (0x300020BC, 2, 0x200), (0x300020BE, 2, 0),
      (0x040150E8, 4, 0x30002100)]
shape("C0 fnptr=0", pokes=CB + [(0x30002128, 4, 0)])
shape("C1 fnptr=out", pokes=CB + [(0x30002128, 4, 0x08010000)])
shape("C2 fnptr=out,r0=0", plan={"by_key": {(0x08010000, 0): 0}},
      pokes=CB + [(0x30002128, 4, 0x08010000)])

F103 = {"writes": {(0x08004A9C, 0): [(1, 0, 2, 0x103)]}}
shape("F103a", plan=F103)
shape("F103b 48c0->0", plan={"writes": {(0x08004A9C, 0): [(1, 0, 2, 0x103)]},
                             "by_target": {0x080048C0: 0}})

F100_HDR = {"writes": {
    (0x08004A9C, 0): [(1, 0, 2, 0x100)],
    (0x080048C0, 0): [(0, 0, 1, 0), (1, 0, 4, 0x08014000), (2, 0, 4, 0x100000)],
    (0x08004104, 0): [(1, 0, 1, 0x11), (1, 1, 1, 0), (1, 2, 1, 0x0A), (1, 3, 1, 0)],
    (0x08004104, 1): [(1, 1, 1, 1), (1, 2, 2, 0x1000), (1, 6, 4, 0x10000)]},
    "by_key": {(0x080048C0, 0): 0, (0x08004104, 0): 0, (0x08004104, 1): 0,
               (0x08004104, 2): 0},
    "by_target": {0x08004FE8: 0, 0x08008B48: 0, 0x08005984: 1}}
shape("F100a mode1 -> apply", plan=F100_HDR)
F100B = {"writes": {
    (0x08004A9C, 0): [(1, 0, 2, 0x100)],
    (0x080048C0, 0): [(0, 0, 1, 0), (1, 0, 4, 0x08014000), (2, 0, 4, 0x100000)],
    (0x08004104, 0): [(1, 0, 1, 0x11), (1, 1, 1, 0), (1, 2, 1, 0x0A), (1, 3, 1, 0)],
    (0x08004104, 1): [(1, 1, 1, 0), (1, 2, 2, 0x1000), (1, 6, 4, 0x10000)]},
    "by_key": {(0x080048C0, 0): 0},
    "by_target": {0x08004104: 0}}
shape("F100b mode0 chunk loop", plan=F100B)
