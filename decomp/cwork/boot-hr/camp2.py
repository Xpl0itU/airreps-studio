import sys, json
sys.path.insert(0, 'decomp/cwork/boot-hr')
import hr_lib as H
import bootregion_probe as bp

CASES = bp._stub_cases(H.E)[:8]
base_hits, _, _ = H.run_orig(None, H.ZERO_POKES, CASES)
base_cov = H.covered_of(base_hits)
print(f"baseline(8 cases): {len(base_cov)}/401")

def shape(name, plan=None, pokes=(), cases=None):
    hits, done, skip = H.run_orig(plan, tuple(H.ZERO_POKES) + tuple(pokes),
                                  cases or CASES)
    cov = H.covered_of(hits)
    gain = sorted(cov - base_cov)
    print(f"{name}: total {len(cov)}/401 done {done} skip {skip} gain {len(gain)}")
    return cov, gain

# T: channel tag table at 0x040093CE, stride 0x12
tags1 = [(0x040093CE + 0x12 * i, 1, 2 + i) for i in range(18)]
tags2 = [(0x040093CE + 0x12 * i, 1, t) for i, t in
         enumerate([20, 21, 22, 23, 0xFF] + [0xFF] * 13)]
shape("T1 tags 2..19", pokes=tags1)
shape("T2 tags 20..23,FF", pokes=tags2)

# S: session TLV stream, id=0, record at 0x04016138
def tlv(recs):
    pokes = [(0x040093CC, 2, 0)]
    a = 0x04016138
    for tag, ln, b2, b3 in recs:
        pokes += [(a, 1, tag), (a + 1, 1, ln), (a + 2, 1, b2), (a + 3, 1, b3)]
        a += ln + 2
    return pokes
shape("S1 tlv [1,_,5,0][0]", pokes=tlv([(1, 0, 5, 0), (0, 0, 0, 0)]))
shape("S2 tlv [2,_,7,0][0]", pokes=tlv([(2, 0, 7, 0), (0, 0, 0, 0)]))
shape("S3 tlv [3,_,5,0][0]", pokes=tlv([(3, 0, 5, 0), (0, 0, 0, 0)]))
shape("S4 tlv [1,_,7,0][0]", pokes=tlv([(1, 0, 7, 0), (0, 0, 0, 0)]))
