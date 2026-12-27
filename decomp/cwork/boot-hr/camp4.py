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
    gain = sorted(cov - base_cov); lost = sorted(base_cov - cov)
    print(f"{name}: total {len(cov)} done {done} skip {skip} gain {len(gain)} lost {len(lost)}")
    print("   gained:", [hex(x) for x in gain])
    print("   lost:  ", [hex(x) for x in lost])
    return cov

# T fixed: processing tags first, then 0xFF terminator
proc = [2, 5, 6, 9, 10, 11, 12, 17, 23]
tags = [(0x040093CE + 0x12 * i, 1, t) for i, t in enumerate(proc)]
tags.append((0x040093CE + 0x12 * len(proc), 1, 0xFF))
shape("T3 proc-tags+FF", pokes=tags)

# S1 as before, diagnose loss
def tlv_old(recs):
    pokes = [(0x040093CC, 2, 0)]
    a = 0x04016138
    for tag, ln, b2, b3 in recs:
        pokes += [(a, 1, tag), (a + 1, 1, ln), (a + 2, 1, b2), (a + 3, 1, b3)]
        a += ln + 2
    return pokes
shape("S1 diag", pokes=tlv_old([(1, 0, 5, 0), (0, 0, 0, 0)]))
# id poke alone
shape("S-id0 only", pokes=[(0x040093CC, 2, 0)])
