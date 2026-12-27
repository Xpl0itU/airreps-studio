import sys, json, random
sys.path.insert(0, 'decomp/cwork/boot-ho')
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/tools')
import ho, bootregion_probe as bp
E = 0x080068e0
pth, meta = ho.gen(E, 0x080068b0, 0x08006ba8)
d_lo, d_hi = (int(x, 16) for x in meta["descent"])
orig = ho.BASELINE[d_lo - ho.BASE: d_hi - ho.BASE]
blocks, complete = bp.cfg_blocks(orig, d_lo, start=E)
entry_pokes = tuple(bp.ENTRY_POKES[E])
hits = set()
def run_orig(regs, seed):
    return bp._run_stubbed(orig, d_lo, ho.BASELINE, regs, seed, frozenset(), None, hits, pokes=entry_pokes, start=E)
for regs, seed in bp._stub_cases(d_lo):
    run_orig(regs, seed)
for dc in bp.DIRECTED_CASES[E]:
    run_orig(list(dc["regs"]) + [0] * 9, 12345)
run_orig([0xB2C599E8, 0x6539A43D, 0xFFFF2FB7, 0x0000837D] + [0] * 9, 777)
covered = {b for b, en in blocks.items() if any(b <= h < en for h in hits)}
target = set(blocks) - covered - {0x08006988}
print("uncovered before:", [hex(x) for x in sorted(target)], flush=True)
rng = random.Random(0xD15E)
found = {}
tries = 0
while target and tries < 4000:
    tries += 1
    dv = rng.choice([0x00000004000058E1, 0x000000048000C6B5, 0x00000004000058E1])
    dd_hi = rng.choice([0x5F18034C, rng.randrange(0, 2**32)])
    dd_lo = rng.randrange(0, 2**32)
    regs = [dd_lo, dd_hi, dv & 0xFFFFFFFF, (dv >> 32) & 0xFFFFFFFF] + [0] * 9
    run_orig(regs, rng.randrange(1 << 30))
    now = {b for b, en in blocks.items() if any(b <= h < en for h in hits)}
    new = now & target
    if new:
        for b in new: found[hex(b)] = [hex(x) for x in regs[:4]]
        target -= now
        print(f"try {tries}: hit {[hex(x) for x in sorted(new)]} regs {[hex(x) for x in regs[:4]]}; {len(target)} left", flush=True)
print("uncovered after:", [hex(x) for x in sorted(target)])
json.dump(found, open('decomp/cwork/boot-hp/search68e0d-found.json', 'w'), indent=1)
