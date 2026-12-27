import sys
sys.path.insert(0, 'decomp/cwork/boot-hr')
import hr_lib as H
import bootregion_probe as bp
from shapes import ZERO, F100A, segtable, R1

def with_target(plan, addr, val):
    p = {"writes": dict(plan["writes"]), "by_key": dict(plan["by_key"]),
         "by_target": dict(plan["by_target"])}
    p["by_target"] = dict(p["by_target"]); p["by_target"][addr] = val
    return p

pg = with_target(F100A, 0x080040A4, 0)
ph = with_target(pg, 0x08004DB2, 0)
SB = [(0x040093B0, 4, 0x08004A3F)]
pokes = tuple(ZERO) + tuple(segtable(1, R1, mode=2)) + tuple(SB)
regs, seed = bp._stub_cases(H.E)[0]
hits = set()
o, oe = bp._run_stubbed(H.ORIG, H.E, H.ho.BASELINE, regs, seed, H.CALLEES,
                        ph, hits, pokes=pokes)
print("F100h sb case0: orig err:", oe)
cov = H.covered_of(hits)
print("covered this run:", len(cov), "max block:", hex(max(cov)) if cov else None)
deep = sorted(b for b in cov if b >= 0x08007CBC)
print("deep blocks:", [hex(x) for x in deep])

# spin shape: registry entry 0 matches DUMM/YEND immediately
spin = [(0x08000000, 4, 0x4D4D5544), (0x08000004, 4, 0x444E4559)]
hits, done, skip = H.run_orig(None, tuple(ZERO) + tuple(spin),
                              bp._stub_cases(H.E)[:8])
cov = H.covered_of(hits)
print("spin: 0x800737e covered:", 0x0800737E in cov, "done", done, "skip", skip)

# 0x8006e12: byte [r4+0x446] != 0. Try candidate bases.
for base in (0x04015000, 0x04016000, 0x04015C00, 0x04016200, 0x04014000):
    addr = base + 0x446
    hits, done, skip = H.run_orig({"by_target": {0x0800B84C: 0}},
                                  tuple(ZERO) + ((addr, 1, 1),),
                                  bp._stub_cases(H.E)[:8])
    cov = H.covered_of(hits)
    print(f"e12 try r4={base:#x} poke {addr:#x}: 6e12={0x08006E12 in cov} "
          f"6eba={0x08006EBA in cov} done {done}")
