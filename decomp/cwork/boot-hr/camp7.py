import sys, json
sys.path.insert(0, 'decomp/cwork/boot-hr')
import hr_lib as H
import bootregion_probe as bp

CASES = bp._stub_cases(H.E)[:8]
base_hits, _, _ = H.run_orig(None, H.ZERO_POKES, CASES)
base_cov = H.covered_of(base_hits)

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
shape("C1t fnptr thumb", pokes=CB + [(0x30002128, 4, 0x08010001)])
shape("C2t fnptr thumb r0=0", plan={"by_key": {(0x08010000, 0): 0}},
      pokes=CB + [(0x30002128, 4, 0x08010001)])

def f100(mode):
    return {"writes": {
        (0x08004A9C, 0): [(1, 0, 2, 0x100)],
        (0x080048C0, 0): [(0, 0, 1, 0), (1, 0, 4, 0x08014000), (2, 0, 4, 0x100000)],
        (0x08004104, 0): [(1, 0, 1, 0x11), (1, 1, 1, 0), (1, 2, 1, 0x0A), (1, 3, 1, 0)],
        (0x08004104, 1): [(1, 1, 1, mode), (1, 2, 4, 0x1000), (1, 6, 4, 0x10000)]},
        "by_key": {(0x080048C0, 0): 0, (0x08004104, 0): 0, (0x08004104, 1): 0,
                   (0x08004104, 2): 0},
        "by_target": {0x08004FE8: 0, 0x08008B48: 0, 0x08005984: 1}}
shape("F100a mode1", plan=f100(1))
F100B = f100(0)
F100B["by_target"] = {0x08004104: 0}
shape("F100b mode0", plan=F100B)
