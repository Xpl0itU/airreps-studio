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
plan = {"pokes": [(SP0, 4, P), (SP0 - 0x428, 4, P)]}
blocks, complete = bp.cfg_blocks(orig, d_lo, start=E)
hits = set(); bad = []; compared = 0; skipped = 0
for regs, seed in bp._stub_cases(d_lo):
    o, oe = bp._run_stubbed(orig, d_lo, ho.BASELINE, regs, seed, frozenset(), plan, hits, pokes=plan['pokes'], start=E)
    if o is None:
        skipped += 1; continue
    c, ce = bp._run_stubbed(cand, E, ho.BASELINE, regs, seed, frozenset(), plan, pokes=plan['pokes'], start=E)
    if c is None:
        bad.append(("cand-noreturn", seed)); continue
    compared += 1
    why = bp._stub_compare(o, c, True, False)
    if why: bad.append((why, seed, hex(o[0][0]), hex(c[0][0])))
covered = {b for b, en in blocks.items() if any(b <= h < en for h in hits)}
print(f"68e0 two-poke: compared {compared} skipped {skipped} divergences {bad[:5]}")
print(f"coverage {len(covered)}/{len(blocks)}; uncovered {[hex(x) for x in sorted(set(blocks)-covered)][:10]}")
