import sys, json, itertools
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/cwork/boot-ho'); sys.path.insert(0, 'decomp/tools'); sys.path.insert(0, 'decomp/cwork/tools')
import ho, bootregion_probe as bp
ENTRY=0x080032fc; LO=0x080032fc; HI=0x08003720
orig = ho.BASELINE[LO-ho.BASE:HI-ho.BASE]
blocks, _ = bp.cfg_blocks(orig, ENTRY)
want = {0x8003628,0x800362c}
found={}
def try_case(**kw):
    case = bp._32_case('scan', **kw)
    regs = list(case['regs']) + [0]*(13-len(case['regs']))
    hit=set()
    r, err = bp._run_stubbed(orig, ENTRY, ho.BASELINE, regs, 12345, frozenset(), None, hit, pokes=tuple(case['pokes']), start=ENTRY)
    if r is None: return False
    cov = {b for b,e in blocks.items() if any(b <= h < e for h in hit)}
    new = cov & want - (set().union(*[set(v) for v in found.values()]) if found else set())
    if new:
        found[json.dumps(kw, sort_keys=True, default=str)] = sorted(cov & want)
        print(f'{kw}: +{sorted(hex(x) for x in new)}', flush=True)
        return True
    return False
SH=(168,192,85)
for rng in (0x800,0x100000,0x1000000,0xffffff,0x12345678,0x80000000):
    for val in (0x7fffffff,0xffffffff,0x100000,0x1000,0):
        for tabw in (0x40004000,0x00010001,0xffffffff,0x08000800):
            for sh in (SH,(0,0,31)):
                try_case(ip=3, rng=rng, val=val, tabw=tabw, sb0=1, orr=0, cnt=3, sub=0, shifts=sh)
                try_case(ip=3, rng=rng, val=val, tabw=tabw, sb0=0x08000010, orr=0, cnt=3, sub=0, shifts=sh)
    if found and want <= set().union(*[set(v) for v in found.values()]): break
print('found:', list(found))
json.dump(found, open('decomp/cwork/boot-hv/scan32d.json','w'), indent=1)
