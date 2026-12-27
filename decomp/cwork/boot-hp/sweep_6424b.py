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
hits = set(); bad = []
def run(regs, seed, plan=None):
    o, oe = bp._run_stubbed(orig, d_lo, ho.BASELINE, regs, seed, callees, plan, hits, start=ENTRY)
    if o is None: return None
    c, ce = bp._run_stubbed(cand, ENTRY, ho.BASELINE, regs, seed, callees, plan, start=ENTRY)
    if c is None: return "cand-noreturn"
    return bp._stub_compare(o, c, True, False)
# directed family (r4-r12 zero by construction)
nd = 0
for dc in bp.DIRECTED_CASES.get(ENTRY, []):
    regs = list(dc["regs"]) + [0] * (13 - len(dc["regs"]))
    plan = dict(dc.get("plan") or {}); plan["pokes"] = dc.get("pokes", ())
    r = run(regs, 12345, plan if (dc.get("plan") or dc.get("pokes")) else None)
    nd += 1
    if r: bad.append((dc["label"], r))
print(f"directed: {nd} cases, divergences: {bad}")
covered = {b for b, en in blocks.items() if any(b <= h < en for h in hits)}
print(f"coverage after directed: {len(covered)}/{len(blocks)}; uncovered {[hex(x) for x in sorted(set(blocks)-covered)]}")
json.dump({"directed": nd, "bad": bad, "covered": len(covered), "total": len(blocks),
           "uncovered": [hex(x) for x in sorted(set(blocks)-covered)]},
          open('decomp/cwork/boot-hp/sweep-6424b.json', 'w'), indent=1)
