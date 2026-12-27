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
covered = {b for b, en in blocks.items() if any(b <= h < en for h in hits)}
target = set(blocks) - covered - {0x08006988}
print("uncovered before search:", [hex(x) for x in sorted(target)])
rng = random.Random(0xBEEF)
found = {}
tries = 0
while target and tries < 9000:
    tries += 1
    mode = rng.randrange(5)
    if mode == 0:  # near-multiple construction: dd = q*dv - delta
        dv = (rng.randrange(1, 0x10000) << 32) | (0xFFFF << 16) | rng.randrange(0, 0x10000)
        q = rng.randrange(1, 2**31)
        dd = (q * dv - rng.randrange(1, 0x10000)) % (2**64)
    elif mode == 1:  # dd = q*dv + small
        dv = rng.randrange(1, 2**32) | (0xFFFF << 16)
        q = rng.randrange(1, 2**32)
        dd = (q * dv + rng.randrange(0, 0x1000)) % (2**64)
    elif mode == 2:  # divisor low half 0xFFFF, tiny high
        dv = (rng.randrange(0, 4) << 48) | (0xFFFF << 32) | rng.randrange(0, 2**32)
        dd = rng.randrange(0, 2**64)
    elif mode == 3:  # divisor with hi16=0xFFFF in low word
        dv = (rng.randrange(1, 0x1000) << 32) | 0xFFFF0000 | rng.randrange(0, 0x10000)
        dd = rng.randrange(dv, 2**64)
    else:
        dv = rng.randrange(1, 2**64); dd = rng.randrange(0, 2**64)
    regs = [dd & 0xFFFFFFFF, (dd >> 32) & 0xFFFFFFFF, dv & 0xFFFFFFFF, (dv >> 32) & 0xFFFFFFFF] + [0] * 9
    run_orig(regs, rng.randrange(1 << 30))
    now = {b for b, en in blocks.items() if any(b <= h < en for h in hits)}
    new = now & target
    if new:
        for b in new: found[hex(b)] = [hex(x) for x in regs[:4]]
        target -= now
        print(f"try {tries}: hit {[hex(x) for x in sorted(new)]} regs {[hex(x) for x in regs[:4]]}; {len(target)} left")
print("uncovered after:", [hex(x) for x in sorted(target)])
json.dump(found, open('decomp/cwork/boot-hp/search68e0b-found.json', 'w'), indent=1)
