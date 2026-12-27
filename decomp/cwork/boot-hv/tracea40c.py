import sys
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/cwork/boot-ho'); sys.path.insert(0, 'decomp/tools'); sys.path.insert(0, 'decomp/cwork/tools')
import ho, bootregion_probe as bp
ENTRY=0x0800A40C; LO=0x0800A40C; HI=0x0800A47C
path, meta = ho.gen(ENTRY, LO, HI)
cand = ho.compile_cand(path, ENTRY, f"ho_{ENTRY:08x}")
d_lo, d_hi = (int(x, 16) for x in meta["descent"])
orig = ho.BASELINE[d_lo-ho.BASE:d_hi-ho.BASE]
callees = frozenset(int(t, 16) for t in meta["ext_calls"])
print('descent', hex(d_lo), hex(d_hi), 'callees', [hex(c) for c in callees])
cases = bp._stub_cases(ENTRY)
bad = 0
for i, (regs, seed) in enumerate(cases):
    o, oe = bp._run_stubbed(orig, ENTRY, ho.BASELINE, regs, seed, callees, None, None, start=ENTRY)
    c, ce = bp._run_stubbed(cand, ENTRY, ho.BASELINE, regs, seed, callees, None, None, start=ENTRY)
    if (o is None) != (c is None):
        bad += 1
        print(f'case {i} seed={seed}: orig={"done" if o else oe} cand={"done" if c else ce} regs={[hex(r) for r in regs[:4]]}')
        if bad >= 3: break
print('done, mismatches:', bad, 'of', len(cases))
