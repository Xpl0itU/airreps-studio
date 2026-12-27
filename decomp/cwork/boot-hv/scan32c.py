import sys, json, itertools
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/cwork/boot-ho'); sys.path.insert(0, 'decomp/tools'); sys.path.insert(0, 'decomp/cwork/tools')
import ho, bootregion_probe as bp
ENTRY=0x080032fc; LO=0x080032fc; HI=0x08003720
orig = ho.BASELINE[LO-ho.BASE:HI-ho.BASE]
blocks, complete = bp.cfg_blocks(orig, ENTRY)
want = {0x8003544,0x800354a,0x80035b4,0x80035ba,0x8003628,0x800362c}
found={}
def try_case(**kw):
    case = bp._32_case('scan', **kw)
    regs = list(case['regs']) + [0]*(13-len(case['regs']))
    hit=set()
    r, err = bp._run_stubbed(orig, ENTRY, ho.BASELINE, regs, 12345, frozenset(), None, hit, pokes=tuple(case['pokes']), start=ENTRY)
    if r is None: return
    cov = {b for b,e in blocks.items() if any(b <= h < e for h in hit)}
    new = cov & want - (set().union(*[set(v) for v in found.values()]) if found else set())
    if new:
        found[json.dumps(kw, sort_keys=True)] = sorted(cov & want)
        print(f'{kw}: +{sorted(hex(x) for x in new)}', flush=True)
# scan32's orig-scan winners, gate-faithful now
try_case(ip=7, rng=0xffffff, val=0x7fffffff, tabw=0xffffffff, sb0=1, orr=0, cnt=3, sub=0)
try_case(ip=3, rng=0x1000000, val=0x7fffffff, tabw=0x40004000, sb0=1, orr=0, cnt=3, sub=0)
# grid around the phase-chain region for 3628
for rng in (0x800, 0x100000, 0x1000000, 0xffffff, 0x12345678):
    for val in (0x7fffffff, 0xffffffff, 0x100000, 0x1000):
        for tabw in (0x40004000, 0x00010001, 0xffffffff, 0x08000800):
            for sb0 in (0, 1, 0x08000010):
                try_case(ip=3, rng=rng, val=val, tabw=tabw, sb0=sb0, orr=0, cnt=3, sub=0,
                         shifts=(0,0,31) if sb0==0x08000010 else (0,0,0))
    if want <= (set().union(*[set(v) for v in found.values()]) if found else set()): break
allcov = set().union(*[set(v) for v in found.values()]) if found else set()
print('missing now:', sorted(hex(x) for x in want-allcov))
json.dump(found, open('decomp/cwork/boot-hv/scan32c.json','w'), indent=1)
