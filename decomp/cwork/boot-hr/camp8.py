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

F100A = {"writes": {
    (0x08004A9C, 0): [(1, 0, 2, 0x100)],
    (0x080048C0, 0): [(0, 0, 1, 0), (1, 0, 4, 0x08014000), (2, 0, 4, 0x100000)],
    (0x08004104, 0): [(1, 0, 1, 0x11), (1, 1, 1, 0), (1, 2, 1, 0x0A), (1, 3, 1, 0)],
    (0x08004104, 1): [(1, 1, 1, 1), (1, 2, 4, 0x1000), (1, 6, 4, 0x10000)]},
    "by_key": {(0x080048C0, 0): 0, (0x08004104, 0): 0, (0x08004104, 1): 0,
               (0x08004104, 2): 0},
    "by_target": {0x08004FE8: 0, 0x08008B48: 0, 0x08005984: 1}}

def segtable(n, recs, mode=0, base=0x08014000, span=0x10000):
    pokes = [(0x0401571C, 4, base), (0x04015724, 4, base + span),
             (0x04015728, 4, base), (0x0401572C, 4, n),
             (0x04015720, 1, mode)]
    for i, (a, ln, a2) in enumerate(recs):
        b = 0x04015730 + 0xC * i
        pokes += [(b, 4, a), (b + 4, 4, ln), (b + 8, 4, a2)]
    return pokes

R1 = [(0x08014000, 0x1000, 0x08014000)]
shape("A1 N=1", plan=F100A, pokes=segtable(1, R1))
R3 = [(0x08014000, 0x1000, 0x08014000), (0x08016000, 0x1000, 0x08016000),
      (0x08018000, 0x1000, 0x08018000)]
shape("A2 N=3 sorted", plan=F100A, pokes=segtable(3, R3))
R3U = [(0x08018000, 0x1000, 0x08018000), (0x08014000, 0x1000, 0x08014000),
       (0x08016000, 0x1000, 0x08016000)]
shape("A3 N=3 unsorted", plan=F100A, pokes=segtable(3, R3U))
shape("A4 N=1 mode=2", plan=F100A, pokes=segtable(1, R1, mode=2))
shape("A5 N=1 mode=1", plan=F100A, pokes=segtable(1, R1, mode=1))
