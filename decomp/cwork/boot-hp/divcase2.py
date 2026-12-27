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
cases = bp._stub_cases(d_lo)
for idx, (regs, seed) in enumerate(cases):
    o, oe = bp._run_stubbed(orig, d_lo, ho.BASELINE, regs, seed, callees, None, set(), start=ENTRY)
    if o is None: continue
    c, ce = bp._run_stubbed(cand, ENTRY, ho.BASELINE, regs, seed, callees, None, start=ENTRY)
    if c is None:
        print(idx, "cand err", ce); continue
    why = bp._stub_compare(o, c, True, False)
    if why:
        print("case", idx, why, "orig r0..r3", [hex(x) for x in o[0][:4]], "cand", [hex(x) for x in c[0][:4]])
        print("regs", [hex(x) for x in regs], "seed", seed)
        json.dump({"idx": idx, "regs": regs, "seed": seed}, open('decomp/cwork/boot-hp/divcase2-08006424.json','w'))
        break
else:
    print("no divergence in identity cases")
