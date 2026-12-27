import sys, json, random
sys.path.insert(0, 'decomp/cwork/boot-ho')
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/tools')
import ho, bootregion_probe as bp
E = 0x080068e0
pth, meta = ho.gen(E, 0x080068b0, 0x08006ba8)
cand = ho.compile_cand(pth, E, f"hp_{E:08x}")
d_lo, d_hi = (int(x, 16) for x in meta["descent"])
orig = ho.BASELINE[d_lo - ho.BASE: d_hi - ho.BASE]
blocks, complete = bp.cfg_blocks(orig, d_lo, start=E)
entry_pokes = tuple(bp.ENTRY_POKES[E])
hits = set()
def run_orig(regs, seed):
    return bp._run_stubbed(orig, d_lo, ho.BASELINE, regs, seed, frozenset(), None, hits, pokes=entry_pokes, start=E)
# seed with the known families first
for regs, seed in bp._stub_cases(d_lo):
    run_orig(regs, seed)
for dc in bp.DIRECTED_CASES[E]:
    run_orig(list(dc["regs"]) + [0] * 9, 12345)
covered = {b for b, en in blocks.items() if any(b <= h < en for h in hits)}
target = set(blocks) - covered
print("uncovered before search:", [hex(x) for x in sorted(target)])
rng = random.Random(0x1234)
found = {}
tries = 0
while target and tries < 6000:
    tries += 1
    mode = rng.randrange(4)
    if mode == 0:  # divisor low half 0xFFFF, small high half
        dv = (rng.randrange(1, 0x100) << 48) | (0xFFFF << 32) | rng.randrange(0, 2**32)
    elif mode == 1:  # divisor just above power of two
        dv = (1 << rng.randrange(16, 64)) + rng.randrange(0, 0x10000)
    elif mode == 2:  # divisor high half = 0xFFFF
        dv = (0xFFFF << 48) | rng.randrange(0, 2**48)
    else:
        dv = rng.randrange(1, 2**64)
    dd = rng.randrange(dv, 2**64) if dv < 2**63 else rng.randrange(0, 2**64)
    regs = [dd & 0xFFFFFFFF, dd >> 32, dv & 0xFFFFFFFF, dv >> 32] + [0] * 9
    before = {b for b in target if any(b <= h < blocks[b][1] if False else False for h in hits)}
    run_orig(regs, rng.randrange(1 << 30))
    now = {b for b, en in blocks.items() if any(b <= h < en for h in hits)}
    new = (now & target)
    if new:
        for b in new:
            found[hex(b)] = [hex(x) for x in regs[:4]]
        target -= now
        print(f"try {tries}: hit {[hex(x) for x in sorted(new)]} with regs {[hex(x) for x in regs[:4]]}; {len(target)} left")
print("uncovered after search:", [hex(x) for x in sorted(target)])
json.dump(found, open('decomp/cwork/boot-hp/search68e0-found.json', 'w'), indent=1)
