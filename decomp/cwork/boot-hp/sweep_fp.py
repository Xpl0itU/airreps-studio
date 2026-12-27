import sys, json
sys.path.insert(0, 'decomp/cwork/boot-ho')
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/tools')
import ho, bootregion_probe as bp

def load(entry):
    pth, meta = ho.gen(entry, 0x08005e64, 0x080065f4)
    cand = ho.compile_cand(pth, entry, f"hp_{entry:08x}")
    d_lo, d_hi = (int(x, 16) for x in meta["descent"])
    orig = ho.BASELINE[d_lo - ho.BASE: d_hi - ho.BASE]
    callees = frozenset(int(t, 16) for t in meta["ext_calls"])
    return cand, orig, d_lo, callees, meta

out = {}
# --- tails: full divergence census + hit sets
tail_hits = {}
for e in (0x080063ac, 0x08006592):
    cand, orig, d_lo, callees, meta = load(e)
    cases = bp._stub_cases(d_lo)
    hits = set(); divs = []
    compared = 0
    for idx, (regs, seed) in enumerate(cases):
        o, oe = bp._run_stubbed(orig, d_lo, ho.BASELINE, regs, seed, callees, None, hits, start=e)
        if o is None: continue
        c, ce = bp._run_stubbed(cand, e, ho.BASELINE, regs, seed, callees, None, start=e)
        if c is None:
            divs.append((idx, "cand-noreturn")); continue
        compared += 1
        d = [i for i in range(13) if o[0][i] != c[0][i]]
        extra = []
        if o[1] != c[1]: extra.append("sp")
        if o[2] != c[2]: extra.append("mem")
        if d or extra:
            divs.append((idx, [f"r{i}" for i in d] + extra))
    tail_hits[e] = hits
    out[f"tail_{e:#x}"] = {"compared": compared, "divergences": divs}
    print(f"tail {e:#x}: compared {compared}, divergences {divs}")
# --- 61d0 union coverage
e = 0x080061d0
cand, orig, d_lo, callees, meta = load(e)
blocks, complete = bp.cfg_blocks(orig, d_lo, start=e)
hits = set()
for regs, seed in bp._stub_cases(d_lo):
    bp._run_stubbed(orig, d_lo, ho.BASELINE, regs, seed, callees, None, hits, start=e)
covered = {b for b, en in blocks.items() if any(b <= h < en for h in hits)}
un = sorted(set(blocks) - covered)
union_cov = {b for b, en in blocks.items() if any(b <= h < en for h in (hits | tail_hits[0x080063ac]))}
print(f"61d0: blocks {len(blocks)} own-covered {len(covered)} uncovered { [hex(x) for x in un] }")
print(f"61d0: union with 63ac hits covers {len(union_cov)}/{len(blocks)}; still uncovered {[hex(x) for x in sorted(set(blocks)-union_cov)]}")
out["61d0"] = {"blocks": len(blocks), "own_covered": len(covered),
               "uncovered": [hex(x) for x in un],
               "union_covered": len(union_cov)}
json.dump(out, open('decomp/cwork/boot-hp/sweep-fp.json', 'w'), indent=1)
