import sys, json, itertools
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/cwork/boot-ho'); sys.path.insert(0, 'decomp/tools'); sys.path.insert(0, 'decomp/cwork/tools')
import ho, bootregion_probe as bp

ENTRY=0x080032fc; LO=0x080032fc; HI=0x08003720
orig = ho.BASELINE[LO-ho.BASE:HI-ho.BASE]
blocks, complete = bp.cfg_blocks(orig, ENTRY)
S = bp.STUB_SCRATCH
OBJ, IN, END, TAB, BTAB = S+0x1000, S+0x2000, S+0x3000, S+0x4000, S+0x5000

def mkcase(ip, rng, val, tabw, sb0, orr, cnt=3, sub=0, inbyte=0xA5):
    pokes = [(OBJ+0x0C,4,TAB),(OBJ+0x10,4,BTAB),(OBJ+0x14,4,BTAB),
             (OBJ+0x18,4,cnt),(OBJ+0x20,4,rng),(OBJ+0x24,4,val),
             (OBJ+0x28,4,sb0),(OBJ+0x2C,4,orr),(OBJ+0x30,4,sub),
             (OBJ+0x40,4,ip),(END,4,IN+0x40)]
    pokes += [(TAB+4*k,4,tabw) for k in range(64)]
    pokes += [(IN+4*k,4,inbyte*0x01010101) for k in range(16)]
    pokes += [(BTAB+4*k,4,0x80402010) for k in range(16)]
    return [OBJ, IN, END] + [0]*10, tuple(pokes)

want = {0x80033e2,0x80033e8,0x800347e,0x8003484,0x80034ae,0x80034b4,0x80034e6,0x80034ec,0x8003544,0x800354a,0x80035b4,0x80035ba,0x80035fe,0x8003604,0x8003628,0x800362c,0x800365e,0x8003662,0x8003686,0x800368a,0x80036b2,0x80036b6,0x80036d6}
found = {}
grid = itertools.product((3,7),(0x800,0x100000,0x1000000,0x12345678,0xFFFFFF,0x80000000),
                         (0,0x1000,0x7FFFFFFF,0xFFFFFFFF),
                         (0x00010001,0x40004000,0xFFFFFFFF,0x08000800),
                         ((0,0),(1,0)))
for ip, rng, val, tabw, (sb0, orr) in grid:
    regs, pokes = mkcase(ip, rng, val, tabw, sb0, orr)
    hit = set()
    r, err = bp._run_stubbed(orig, ENTRY, ho.BASELINE, regs, 12345, frozenset(), None, hit, pokes=pokes, start=ENTRY)
    if r is None: continue
    cov = {b for b,e in blocks.items() if any(b <= h < e for h in hit)}
    new = cov & want - set().union(*[set(v) for v in found.values()]) if found else cov & want
    if new:
        found[(ip,rng,val,tabw,sb0,orr)] = sorted(cov & want)
        print(f'ip={ip} rng={rng:#x} val={val:#x} tabw={tabw:#x} sb0={sb0} orr={orr}: +{sorted(hex(x) for x in new)}', flush=True)
    if want <= set().union(*[set(v) for v in found.values()]): break
allcov = set().union(*[set(v) for v in found.values()]) if found else set()
print('covered of want:', sorted(hex(x) for x in allcov))
print('still missing:', sorted(hex(x) for x in want - allcov))
json.dump({str(k): v for k,v in found.items()}, open('decomp/cwork/boot-hv/scan32.json','w'), indent=1)
