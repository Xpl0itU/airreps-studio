import sys, json
sys.path.insert(0, 'decomp/cwork/boot-hr')
import hr_lib as H
import bootregion_probe as bp
from shapes import ZERO, F100A, f100, segtable, R1, R3

ALL = bp._stub_cases(H.E)[:8]
union = set(json.load(open('decomp/cwork/boot-hr/union2.json'))['uncovered'])
union = set(H.BLOCKS) - {int(x, 16) for x in union}
print(f"start union: {len(union)}/401", flush=True)

def with_target(plan, addr, val):
    p = {"writes": dict(plan["writes"]), "by_key": dict(plan["by_key"]),
         "by_target": dict(plan["by_target"])}
    p["by_target"] = dict(p["by_target"]); p["by_target"][addr] = val
    return p

def shape(name, plan=None, pokes=(), cases=None):
    hits, done, skip = H.run_orig(plan, tuple(ZERO) + tuple(pokes),
                                  cases or ALL)
    cov = H.covered_of(hits)
    gain = sorted(cov - union)
    print(f"{name}: gain {len(gain)} done {done} skip {skip}", flush=True)
    if gain: print("   ", [hex(x) for x in gain], flush=True)
    union.update(cov)
    return cov

pg = with_target(F100A, 0x080040A4, 0)
ph = with_target(pg, 0x08004DB2, 0)
SB = [(0x040093B0, 4, 0x08004A3F)]

shape("spin DUMM@0", pokes=[(0x08000000, 4, 0x4D4D5544),
                            (0x08000004, 4, 0x444E4559)])
shape("e12 byte446", plan={"by_target": {0x0800B84C: 0}},
      pokes=[(0x04015446, 1, 1)])
shape("F100h sb N=3", plan=ph, pokes=segtable(3, R3, mode=2) + SB)
shape("F100h sb len2000", plan=ph,
      pokes=segtable(1, [(0x08014000, 0x2000, 0x08014000)], mode=2) + SB)
shape("F100h sb mode0", plan=ph,
      pokes=segtable(1, R1, mode=0) + SB)
shape("F100h sb mode1", plan=ph,
      pokes=segtable(1, R1, mode=1) + SB)
shape("F100g sb N=3", plan=pg, pokes=segtable(3, R3, mode=2) + SB)
shape("F100(2) sb", plan=f100(2), pokes=segtable(1, R1, mode=2) + SB)
shape("F100h sb + 5dc6->0", plan=with_target(ph, 0x08005DC6, 0),
      pokes=segtable(1, R1, mode=2) + SB)
shape("F100h sb rec@16000", plan=ph,
      pokes=segtable(1, [(0x08016000, 0x1000, 0x08016000)], mode=2) + SB)
shape("F100h sb a2=0", plan=ph,
      pokes=segtable(1, [(0x08014000, 0x1000, 0)], mode=2) + SB)
print("union now:", len(union), "/401")
unc = sorted(set(H.BLOCKS) - union)
print("UNCOVERED:", len(unc), ' '.join(hex(x) for x in unc))
json.dump({"union": len(union), "uncovered": [hex(x) for x in unc]},
          open('decomp/cwork/boot-hr/union3.json', 'w'), indent=1)
