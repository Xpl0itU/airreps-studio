import sys, json, struct
sys.path.insert(0, 'decomp/cwork/boot-hr')
import hr_lib as H
import bootregion_probe as bp
from shapes import SHAPES, ZERO, F100A, segtable, R1, R3

ALL = bp._stub_cases(H.E)[:8]
union = set()
for name, plan, pokes in SHAPES:
    hits, _, _ = H.run_orig(plan, tuple(ZERO) + tuple(pokes), ALL)
    union |= H.covered_of(hits)
import subprocess
print(f"start union(8): {len(union)}/401")

def shape(name, plan=None, pokes=(), cases=None):
    hits, done, skip = H.run_orig(plan, tuple(ZERO) + tuple(pokes),
                                  cases or ALL)
    cov = H.covered_of(hits)
    gain = sorted(cov - union)
    print(f"{name}: gain {len(gain)} done {done} skip {skip}")
    print("   ", [hex(x) for x in gain])
    union.update(cov)
    return cov

def with_target(plan, addr, val):
    p = {"writes": dict(plan["writes"]), "by_key": dict(plan["by_key"]),
         "by_target": dict(plan["by_target"])}
    p["by_target"] = dict(p["by_target"]); p["by_target"][addr] = val
    return p

# A11: mode=3 + 5dc6->0 (loop completion -> 7de8?)
shape("A11 mode3 5dc6->0", plan=with_target(F100A, 0x08005DC6, 0),
      pokes=segtable(1, R1, mode=3))
# A12: overlap rec0 end > rec1 addr
shape("A12 overlap", plan=F100A,
      pokes=segtable(2, [(0x08014000, 0x8000, 0x08014000),
                         (0x08016000, 0x1000, 0x08016000)]))
# A13: sort2 swap (+8 ascending, +0 descending)
shape("A13 sort2 swap", plan=F100A,
      pokes=segtable(3, [(0x08018000, 0x1000, 0x08014000),
                         (0x08014000, 0x1000, 0x08016000),
                         (0x08016000, 0x1000, 0x08018000)]))
# DUMM@2: second lookup loop iterates with a miss first
shape("DUMM@2", pokes=[(0x08000060, 4, 0x4D4D5544), (0x08000064, 4, 0x444E4559),
                       (0x04006184, 4, 0), (0x04006188, 4, 8)])
# BIG4: rec.+4 = 0x801000, span 0x900000 (7b66 arm)
shape("BIG4", plan=with_target(F100A, 0x08005DC6, 0),
      pokes=segtable(1, [(0x08014000, 0x801000, 0x08014000)], span=0x900000))
# F100g: mode2 via A4-style table + 40a4->0 (7bf0), 4db2 identity (7c20)
p = with_target(F100A, 0x080040A4, 0)
shape("F100g 40a4->0", plan=p, pokes=segtable(1, R1, mode=2))
# F100h: + 4db2->0 (7c2e parse loop)
p2 = with_target(p, 0x08004DB2, 0)
shape("F100h 4db2->0", plan=p2, pokes=segtable(1, R1, mode=2))
print("union now:", len(union), "/401")
unc = sorted(set(H.BLOCKS) - union)
print("UNCOVERED:", len(unc), ' '.join(hex(x) for x in unc))
