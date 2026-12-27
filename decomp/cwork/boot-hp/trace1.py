import sys, json
sys.path.insert(0, 'decomp/cwork/boot-ho')
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
import ho, bootregion_probe as bp
from pathlib import Path

ENTRY = int(sys.argv[1], 16)
# regenerate candidate exactly as HO (floor 5e64) and compile
pth, meta = ho.gen(ENTRY, 0x08005e64, 0x080065f4)
cand = ho.compile_cand(pth, ENTRY, f"hp_{ENTRY:08x}")
d_lo, d_hi = (int(x, 16) for x in meta["descent"])
orig = ho.BASELINE[d_lo - ho.BASE: d_hi - ho.BASE]
callees = [int(t, 16) for t in meta["ext_calls"]]
rv = meta["returns_value"]
print("descent", hex(d_lo), hex(d_hi), "callees", [hex(c) for c in callees], "rv", rv, flush=True)
cases = bp._stub_cases(d_lo)
for idx, (regs, seed) in enumerate(cases):
    o, oerr = bp._run_stubbed(orig, d_lo, ho.BASELINE, regs, seed, frozenset(callees), None, None, start=ENTRY)
    if o is None: continue
    c, cerr = bp._run_stubbed(cand, ENTRY, ho.BASELINE, regs, seed, frozenset(callees), None, None, start=ENTRY)
    if c is None:
        print("case", idx, "cand err", cerr); break
    why = bp._stub_compare(o, c, rv, False)
    if why:
        print("case", idx, "seed", seed, "regs", [hex(r) for r in regs[:6]])
        print("WHY:", why)
        print("orig regs", [hex(x) for x in o[0]], "sp", hex(o[1]))
        print("cand regs", [hex(x) for x in c[0]], "sp", hex(c[1]))
        json.dump({"idx": idx, "regs": regs, "seed": seed, "d_lo": d_lo, "d_hi": d_hi,
                   "callees": callees, "rv": rv},
                  open(f'decomp/cwork/boot-hp/divcase-{ENTRY:08x}.json','w'))
        break
else:
    print("no divergence in seeded cases")
