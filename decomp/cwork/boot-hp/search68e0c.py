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
# extra found pair from search b
run_orig([0xB2C599E8, 0x6539A43D, 0xFFFF2FB7, 0x0000837D] + [0] * 9, 777)
covered = {b for b, en in blocks.items() if any(b <= h < en for h in hits)}
target = set(blocks) - covered - {0x08006988}
print("uncovered before search:", [hex(x) for x in sorted(target)], flush=True)
rng = random.Random(0xCAFE)
seeds_dv = [0x0000000480058E1, 0x8000C6B5, 0x8000D50B, 0x00000004000058E1,
            0x0000837DFFFF2FB7, 0x20BB8055002088B0]
found = {}
tries = 0
while target and tries < 12000:
    tries += 1
    dv = rng.choice(seeds_dv)
    mode = rng.randrange(4)
    if mode == 0:
        q = rng.randrange(1, 2**40)
        dd = (q * dv + rng.randrange(-0x20000, 0x20000)) % (2**64)
    elif mode == 1:
        dd = (rng.randrange(1, 2**32) * dv + rng.randrange(0, dv)) % (2**64)
    elif mode == 2:  # mutate a found dividend: keep divisor, vary low 32
        dd = (rng.randrange(0, 2**32) << 32) | rng.randrange(0, 2**32)
    else:  # divisor variant: low16 of hi word = 0xFFFF
        dv = (rng.randrange(1, 2**16) << 48) | (0xFFFF << 32) | rng.randrange(0, 2**32)
        dd = rng.randrange(0, 2**64)
    regs = [dd & 0xFFFFFFFF, (dd >> 32) & 0xFFFFFFFF, dv & 0xFFFFFFFF, (dv >> 32) & 0xFFFFFFFF] + [0] * 9
    run_orig(regs, rng.randrange(1 << 30))
    now = {b for b, en in blocks.items() if any(b <= h < en for h in hits)}
    new = now & target
    if new:
        for b in new: found[hex(b)] = [hex(x) for x in regs[:4]]
        target -= now
        print(f"try {tries}: hit {[hex(x) for x in sorted(new)]} regs {[hex(x) for x in regs[:4]]}; {len(target)} left", flush=True)
print("uncovered after:", [hex(x) for x in sorted(target)])
json.dump(found, open('decomp/cwork/boot-hp/search68e0c-found.json', 'w'), indent=1)
