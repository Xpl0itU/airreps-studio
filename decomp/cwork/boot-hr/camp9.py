import sys, json
sys.path.insert(0, 'decomp/cwork/boot-hr')
import hr_lib as H
import bootregion_probe as bp
from shapes import SHAPES, ZERO, F100A, F103A, segtable, R1, R3

ALL = bp._stub_cases(H.E)[:8]
union = set()
for name, plan, pokes in SHAPES:
    hits, _, _ = H.run_orig(plan, tuple(ZERO) + tuple(pokes), ALL)
    union |= H.covered_of(hits)
print(f"start union(8 cases): {len(union)}/401")

def shape(name, plan=None, pokes=(), cases=None):
    hits, done, skip = H.run_orig(plan, tuple(ZERO) + tuple(pokes),
                                  cases or ALL)
    cov = H.covered_of(hits)
    gain = sorted(cov - union)
    print(f"{name}: gain {len(gain)} done {done} skip {skip}")
    print("   ", [hex(x) for x in gain])
    union.update(cov)
    return cov

# 6eba: steer b808 -> 0
shape("B808->0", plan={"by_target": {0x0800B808: 0}})
# DUP: duplicate partition key (record1.+0 = 0)
shape("DUP key", pokes=[(0x08000030, 4, 0)])
# DUMM1: DUMM/YEND at index 1 + wanted keys 0 at 0x04006184/88
shape("DUMM@1", pokes=[(0x08000030, 4, 0x4D4D5544), (0x08000034, 4, 0x444E4559),
                       (0x04006184, 4, 0), (0x04006188, 4, 0)])
# F103c: byte [sp+0x90] == 1 via 48c0 writes
shape("F103c", plan={"writes": {(0x08004A9C, 0): [(1, 0, 2, 0x103)],
                               (0x080048C0, 0): [(0, 0, 1, 1)]},
                     "by_target": {0x080048C0: 0}})
# F100c: 48c0 identity (76b8 arm)
p = {"writes": dict(F100A["writes"]), "by_key": dict(F100A["by_key"]),
     "by_target": dict(F100A["by_target"])}
del p["writes"][(0x080048C0, 0)]; del p["by_key"][(0x080048C0, 0)]
shape("F100c 48c0 ident", plan=p)
# F100d: 8b48 identity (777a arm)
p = {"writes": dict(F100A["writes"]), "by_key": dict(F100A["by_key"]),
     "by_target": dict(F100A["by_target"])}
del p["by_target"][0x08008B48]
shape("F100d 8b48 ident", plan=p)
# F100e: 5984 identity (77c0 arm)
p = {"writes": dict(F100A["writes"]), "by_key": dict(F100A["by_key"]),
     "by_target": dict(F100A["by_target"])}
del p["by_target"][0x08005984]
shape("F100e 5984 ident", plan=p)
# F100f: bad magic (7702 arm)
p = {"writes": dict(F100A["writes"]), "by_key": dict(F100A["by_key"]),
     "by_target": dict(F100A["by_target"])}
p["writes"] = dict(p["writes"])
p["writes"][(0x08004104, 0)] = [(1, 0, 1, 0x22), (1, 1, 1, 0),
                                (1, 2, 1, 0x0A), (1, 3, 1, 0)]
shape("F100f bad magic", plan=p)
# A6: 4a3e -> 0 (78fc/7900 error arm)
p = {"writes": dict(F100A["writes"]), "by_key": dict(F100A["by_key"]),
     "by_target": dict(F100A["by_target"])}
p["by_target"] = dict(p["by_target"]); p["by_target"][0x08004A3E] = 0
shape("A6 4a3e->0", plan=p, pokes=segtable(1, R1))
# A7: rec0.+0 small (7a2c arm)
shape("A7 small +0", plan=F100A,
      pokes=segtable(1, [(0x8000, 0x1000, 0x08014000)]))
# A8: 5dc6 -> 0, rec.+4 = 0 (7ac0 arm)
p = {"writes": dict(F100A["writes"]), "by_key": dict(F100A["by_key"]),
     "by_target": dict(F100A["by_target"])}
p["by_target"] = dict(p["by_target"]); p["by_target"][0x08005DC6] = 0
shape("A8 5dc6->0 len0", plan=p,
      pokes=segtable(2, [(0x08014000, 0, 0x08014000),
                         (0x08016000, 0x1000, 0x08016000)]))
# A9: 5dc6 -> 0, rec.+4 = 0x1000 (7aa6 -> 844c arm)
shape("A9 5dc6->0 len1000", plan=p, pokes=segtable(1, R1))
# A10: mode=3, N=1 (loop completion -> 7de8)
shape("A10 mode3", plan=F100A, pokes=segtable(1, R1, mode=3))
print("union now:", len(union), "/401")
unc = sorted(set(H.BLOCKS) - union)
print("UNCOVERED:", len(unc), ' '.join(hex(x) for x in unc))
