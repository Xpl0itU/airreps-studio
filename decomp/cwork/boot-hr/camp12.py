import sys, json
sys.path.insert(0, 'decomp/cwork/boot-hr')
import hr_lib as H
import bootregion_probe as bp
from shapes import ZERO, F100A, f100, segtable, R1, R3

print("4a3e in callees:", 0x08004A3E in H.CALLEES)
ALL = bp._stub_cases(H.E)[:8]
union = set(H.BLOCKS) - {int(x, 16) for x in
                         json.load(open('decomp/cwork/boot-hr/union3.json'))['uncovered']}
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
SB2 = [(0x040093B0, 4, 0x08004A3F), (0x040093B4, 4, 0x08004A3F)]
shape("F100h sb2", plan=ph, pokes=segtable(1, R1, mode=2) + SB2)
shape("F100h sb2 N=3", plan=ph, pokes=segtable(3, R3, mode=2) + SB2)
shape("F100g sb2", plan=pg, pokes=segtable(1, R1, mode=2) + SB2)
shape("F100h sb2 mode0", plan=ph, pokes=segtable(1, R1, mode=0) + SB2)
shape("F100h sb2 +5dc6->0", plan=with_target(ph, 0x08005DC6, 0),
      pokes=segtable(1, R1, mode=2) + SB2)
print("union now:", len(union), "/401")
unc = sorted(set(H.BLOCKS) - union)
print("UNCOVERED:", len(unc), ' '.join(hex(x) for x in unc))
json.dump({"union": len(union), "uncovered": [hex(x) for x in unc]},
          open('decomp/cwork/boot-hr/union4.json', 'w'), indent=1)
