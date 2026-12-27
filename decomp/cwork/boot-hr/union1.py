import sys, json
sys.path.insert(0, 'decomp/cwork/boot-hr')
import hr_lib as H
import bootregion_probe as bp
from shapes import SHAPES, ZERO

ALL = bp._stub_cases(H.E)
union = set()
for name, plan, pokes in SHAPES:
    hits, done, skip = H.run_orig(plan, tuple(ZERO) + tuple(pokes), ALL)
    cov = H.covered_of(hits)
    new = cov - union
    union |= cov
    print(f"{name}: shape {len(cov)}/401, union {len(union)}/401 (+{len(new)})")
unc = sorted(set(H.BLOCKS) - union)
print("UNCOVERED:", len(unc))
print(' '.join(hex(x) for x in unc))
json.dump({"union": len(union), "uncovered": [hex(x) for x in unc]},
          open('decomp/cwork/boot-hr/union1.json', 'w'), indent=1)
