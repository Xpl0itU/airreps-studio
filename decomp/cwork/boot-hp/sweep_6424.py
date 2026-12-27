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
blocks, complete = bp.cfg_blocks(orig, d_lo, start=ENTRY)
cases = bp._stub_cases(d_lo)
hits = set(); hits_z = set()
divs = []; attributed = 0; compared = 0; skipped = 0
for idx, (regs, seed) in enumerate(cases):
    o, oe = bp._run_stubbed(orig, d_lo, ho.BASELINE, regs, seed, callees, None, hits, start=ENTRY)
    if o is None:
        skipped += 1; continue
    c, ce = bp._run_stubbed(cand, ENTRY, ho.BASELINE, regs, seed, callees, None, start=ENTRY)
    if c is None:
        divs.append((idx, "cand-noreturn")); continue
    compared += 1
    why = bp._stub_compare(o, c, True, False)
    if why:
        divs.append((idx, why, regs[5]))
        # attribution: re-run both sides with entry r5 = 0
        rz = list(regs); rz[5] = 0
        oz, _ = bp._run_stubbed(orig, d_lo, ho.BASELINE, rz, seed, callees, None, hits_z, start=ENTRY)
        cz, _ = bp._run_stubbed(cand, ENTRY, ho.BASELINE, rz, seed, callees, None, start=ENTRY)
        if oz is not None and cz is not None and bp._stub_compare(oz, cz, True, False) is None:
            attributed += 1
        else:
            print("  NOT attributed:", idx, why, "r5=", hex(regs[5]))
print(f"6424 identity: compared {compared} skipped {skipped} diverging {len(divs)} attributed-to-r5 {attributed}")
print("diverging cases:", [(i, w, hex(r5)) for i, w, r5 in divs])
# r5-zeroed full family
bad = 0; comp_z = 0
for idx, (regs, seed) in enumerate(cases):
    rz = list(regs); rz[5] = 0
    oz, _ = bp._run_stubbed(orig, d_lo, ho.BASELINE, rz, seed, callees, None, hits_z, start=ENTRY)
    if oz is None: continue
    cz, _ = bp._run_stubbed(cand, ENTRY, ho.BASELINE, rz, seed, callees, None, start=ENTRY)
    if cz is None or bp._stub_compare(oz, cz, True, False) is not None:
        bad += 1; print("  r5-zeroed divergence at", idx)
    else: comp_z += 1
print(f"r5-zeroed family: compared {comp_z} diverging {bad}")
allhits = hits | hits_z
covered = {b for b, en in blocks.items() if any(b <= h < en for h in allhits)}
print(f"coverage: {len(covered)}/{len(blocks)}; uncovered {[hex(x) for x in sorted(set(blocks)-covered)]}")
json.dump({"compared": compared, "skipped": skipped, "diverging": len(divs),
           "attributed": attributed, "zeroed_compared": comp_z, "zeroed_bad": bad,
           "coverage": [len(covered), len(blocks)],
           "uncovered": [hex(x) for x in sorted(set(blocks)-covered)]},
          open('decomp/cwork/boot-hp/sweep-6424.json', 'w'), indent=1)
