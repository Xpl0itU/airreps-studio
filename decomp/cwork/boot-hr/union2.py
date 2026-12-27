import sys, json
sys.path.insert(0, 'decomp/cwork/boot-hr')
import hr_lib as H
import bootregion_probe as bp
from shapes import SHAPES, ZERO, F100A, F103A, F103B, f100, segtable, R1, R3, R3U, T3_POKES, CB

ALL = bp._stub_cases(H.E)[:8]
union = set()

def shape(name, plan=None, pokes=(), cases=None):
    hits, done, skip = H.run_orig(plan, tuple(ZERO) + tuple(pokes),
                                  cases or ALL)
    cov = H.covered_of(hits)
    gain = sorted(cov - union)
    print(f"{name}: gain {len(gain)} done {done} skip {skip}", flush=True)
    if gain: print("   ", [hex(x) for x in gain], flush=True)
    union.update(cov)
    return cov

def with_target(plan, addr, val):
    p = {"writes": dict(plan["writes"]), "by_key": dict(plan["by_key"]),
         "by_target": dict(plan["by_target"])}
    p["by_target"] = dict(p["by_target"]); p["by_target"][addr] = val
    return p

def drop_key(plan, key=None, target=None):
    p = {"writes": dict(plan["writes"]), "by_key": dict(plan["by_key"]),
         "by_target": dict(plan["by_target"])}
    if key is not None:
        del p["writes"][key]; del p["by_key"][key]
    if target is not None:
        del p["by_target"][target]
    return p

for name, plan, pokes in SHAPES:
    shape(name, plan, pokes)

# camp9 shapes
shape("B808->0", plan={"by_target": {0x0800B808: 0}})
shape("DUP key", pokes=[(0x08000030, 4, 0)])
shape("DUMM@1", pokes=[(0x08000030, 4, 0x4D4D5544), (0x08000034, 4, 0x444E4559),
                       (0x04006184, 4, 0), (0x04006188, 4, 0)])
shape("F103c", plan={"writes": {(0x08004A9C, 0): [(1, 0, 2, 0x103)],
                               (0x080048C0, 0): [(0, 0, 1, 1)]},
                     "by_target": {0x080048C0: 0}})
shape("F100c 48c0 ident", plan=drop_key(F100A, key=(0x080048C0, 0)))
shape("F100d 8b48 ident", plan=drop_key(F100A, target=0x08008B48))
shape("F100e 5984 ident", plan=drop_key(F100A, target=0x08005984))
p = {"writes": dict(F100A["writes"]), "by_key": dict(F100A["by_key"]),
     "by_target": dict(F100A["by_target"])}
p["writes"] = dict(p["writes"])
p["writes"][(0x08004104, 0)] = [(1, 0, 1, 0x22), (1, 1, 1, 0),
                                (1, 2, 1, 0x0A), (1, 3, 1, 0)]
shape("F100f bad magic", plan=p)
shape("A6 4a3e->0", plan=with_target(F100A, 0x08004A3E, 0), pokes=segtable(1, R1))
shape("A7 small +0", plan=F100A, pokes=segtable(1, [(0x8000, 0x1000, 0x08014000)]))
p0 = with_target(F100A, 0x08005DC6, 0)
shape("A8 5dc6->0 len0/len1000", plan=p0,
      pokes=segtable(2, [(0x08014000, 0, 0x08014000),
                         (0x08016000, 0x1000, 0x08016000)]))
shape("A9 5dc6->0 len1000", plan=p0, pokes=segtable(1, R1))
shape("A10 mode3", plan=F100A, pokes=segtable(1, R1, mode=3))
# camp10 shapes
shape("A11 mode3 5dc6->0", plan=p0, pokes=segtable(1, R1, mode=3))
shape("A12 overlap", plan=F100A,
      pokes=segtable(2, [(0x08014000, 0x8000, 0x08014000),
                         (0x08016000, 0x1000, 0x08016000)]))
shape("A13 sort2 swap", plan=F100A,
      pokes=segtable(3, [(0x08018000, 0x1000, 0x08014000),
                         (0x08014000, 0x1000, 0x08016000),
                         (0x08016000, 0x1000, 0x08018000)]))
shape("DUMM@2", pokes=[(0x08000060, 4, 0x4D4D5544), (0x08000064, 4, 0x444E4559),
                       (0x04006184, 4, 0), (0x04006188, 4, 8)])
shape("BIG4 camp10 (mode0,5dc6->0)", plan=p0,
      pokes=segtable(1, [(0x08014000, 0x801000, 0x08014000)], span=0x900000))
pg = with_target(F100A, 0x080040A4, 0)
shape("F100g 40a4->0", plan=pg, pokes=segtable(1, R1, mode=2))
shape("F100h 4db2->0", plan=with_target(pg, 0x08004DB2, 0),
      pokes=segtable(1, R1, mode=2))

# (c) R0 spin shape: steer b84c -> 0 (HR note: NOT b808)
shape("C: B84C->0", plan={"by_target": {0x0800B84C: 0}})
shape("C: B84C->0 + T3", plan={"by_target": {0x0800B84C: 0}}, pokes=T3_POKES)
# (d) count-overflow: mode 2, rec len 0x801000, span 0x900000, NO 5dc6 steer
shape("D: BIG mode2 tbl", plan=F100A,
      pokes=segtable(1, [(0x08014000, 0x801000, 0x08014000)], mode=2, span=0x900000))
shape("D: BIG hdr2", plan=f100(2),
      pokes=segtable(1, [(0x08014000, 0x801000, 0x08014000)], span=0x900000))
shape("D: BIG hdr2 tbl2", plan=f100(2),
      pokes=segtable(1, [(0x08014000, 0x801000, 0x08014000)], mode=2, span=0x900000))
# (e) validation-loop completion: all record lengths 0, 5dc6 -> 0
shape("E: all-len0 N=1", plan=p0, pokes=segtable(1, [(0x08014000, 0, 0x08014000)]))
shape("E: all-len0 N=3", plan=p0,
      pokes=segtable(3, [(0x08014000, 0, 0x08014000),
                         (0x08016000, 0, 0x08016000),
                         (0x08018000, 0, 0x08018000)]))
shape("E: all-len0 N=3 mode0", plan=p0,
      pokes=segtable(3, [(0x08014000, 0, 0x08014000),
                         (0x08016000, 0, 0x08016000),
                         (0x08018000, 0, 0x08018000)], mode=0))
# (f) deep apply body: sb poke [0x040093b0] = 0x08004a3f
SB = [(0x040093B0, 4, 0x08004A3F)]
shape("F: mode2 sb", plan=f100(2), pokes=segtable(1, R1, mode=2) + SB)
shape("F: F100g sb", plan=pg, pokes=segtable(1, R1, mode=2) + SB)
shape("F: F100h sb", plan=with_target(pg, 0x08004DB2, 0),
      pokes=segtable(1, R1, mode=2) + SB)
shape("F: A4 sb", plan=F100A, pokes=segtable(1, R1, mode=2) + SB)

print("union now:", len(union), "/401")
unc = sorted(set(H.BLOCKS) - union)
print("UNCOVERED:", len(unc), ' '.join(hex(x) for x in unc))
json.dump({"union": len(union), "uncovered": [hex(x) for x in unc]},
          open('decomp/cwork/boot-hr/union2.json', 'w'), indent=1)
