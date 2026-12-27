import sys, json
sys.path.insert(0, 'decomp/cwork/boot-ho')
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/tools')
import ho, bootregion_probe as bp
E = 0x080068e0
pth, meta = ho.gen(E, 0x080068b0, 0x08006ba8)
cand = ho.compile_cand(pth, E, f"hp_{E:08x}")
d_lo, d_hi = (int(x, 16) for x in meta["descent"])
orig = ho.BASELINE[d_lo - ho.BASE: d_hi - ho.BASE]
SP0 = bp.STUB_STACK + 0x8000
P = bp.STUB_SCRATCH + 0x400
plan = {"pokes": [(SP0, 4, P)] + [(SP0 - 0x428 + 4*k, 4, P) for k in range(-8, 9)]}
regs, seed = bp._stub_cases(d_lo)[0]
o, oe = bp._run_stubbed(orig, d_lo, ho.BASELINE, regs, seed, frozenset(), plan, pokes=plan['pokes'], start=E)
c, ce = bp._run_stubbed(cand, E, ho.BASELINE, regs, seed, frozenset(), plan, pokes=plan['pokes'], start=E)
print("regs", [hex(x) for x in regs[:5]], "seed", seed)
print("orig r0..r5", [hex(x) for x in o[0][:6]])
print("cand r0..r5", [hex(x) for x in c[0][:6]])
for k in sorted(set(o[2]) | set(c[2])):
    if (k in o[2]) != (k in c[2]):
        print(f"page {k:#x}: only in {'orig' if k in o[2] else 'cand'}")
        continue
    if o[2].get(k) != c[2].get(k):
        a, b = o[2].get(k, b""), c[2].get(k, b"")
        diffs = [i for i in range(min(len(a), len(b))) if a[i] != b[i]]
        print(f"page {k:#x}: {len(diffs)} bytes differ at {[hex(i) for i in diffs[:8]]}")
        for i in diffs[:4]:
            print(f"  @{k+i:#x}: orig {a[i:i+4].hex()} cand {b[i:i+4].hex()}")
