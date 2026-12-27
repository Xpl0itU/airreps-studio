import sys, json
sys.path.insert(0, 'decomp/cwork/boot-ho')
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/tools')
import ho, bootregion_probe as bp
ENTRY = 0x08006424
pth, meta = ho.gen(ENTRY, 0x08005e64, 0x080065f4)
cand = ho.compile_cand(pth, ENTRY, f"hp_{ENTRY:08x}")
d_lo, d_hi = (int(x, 16) for x in meta["descent"])
orig = ho.BASELINE[d_lo - ho.BASE: d_hi - ho.BASE]
callees = frozenset([0x08006592])
cases = bp._stub_cases(d_lo)[:8]
values = [0, 1, 2, 3, 0xFFFFFFFF, 0x80000000, 0x100, 0x10000]
bad = []; n = 0
plans = []
for v in values:
    plans.append({"by_target": {0x08006592: v}, "label": f"steer 6592 -> {v:#x}"})
    plans.append({"default": v, "label": f"steer default -> {v:#x}"})
for occ in range(4):
    for v in (0, 1, 0xFFFFFFFF):
        plans.append({"by_key": {(0x08006592, occ): v}, "label": f"steer 6592@{occ} -> {v:#x}"})
for plan in plans:
    for regs, seed in cases:
        rz = list(regs); rz[5] = 0
        o, oe = bp._run_stubbed(orig, d_lo, ho.BASELINE, rz, seed, callees, plan, start=ENTRY)
        if o is None: continue
        c, ce = bp._run_stubbed(cand, ENTRY, ho.BASELINE, rz, seed, callees, plan, start=ENTRY)
        n += 1
        if c is None or bp._stub_compare(o, c, True, False) is not None:
            bad.append((plan["label"], seed))
print(f"steered (r5-zeroed): {n} runs, divergences: {bad[:6]} count={len(bad)}")
json.dump({"runs": n, "bad": len(bad)}, open('decomp/cwork/boot-hp/sweep-6424c.json', 'w'))
