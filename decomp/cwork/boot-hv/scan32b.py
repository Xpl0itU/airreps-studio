import sys, json, itertools
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/cwork/boot-ho'); sys.path.insert(0, 'decomp/tools'); sys.path.insert(0, 'decomp/cwork/tools')
import ho, bootregion_probe as bp
ENTRY=0x080032fc; LO=0x080032fc; HI=0x08003720
orig = ho.BASELINE[LO-ho.BASE:HI-ho.BASE]
blocks, complete = bp.cfg_blocks(orig, ENTRY)
S = bp.STUB_SCRATCH
OBJ, IN, END, TAB, BTAB = S+0x1000, S+0x2000, S+0x3000, S+0x4000, S+0x5000
def mkcase(ip, rng, val, tabw, sb0, orr, cnt, sub, inbyte):
    pokes = [(OBJ+0x0C,4,TAB),(OBJ+0x10,4,BTAB),(OBJ+0x14,4,BTAB),
             (OBJ+0x18,4,cnt),(OBJ+0x20,4,rng),(OBJ+0x24,4,val),
             (OBJ+0x28,4,sb0),(OBJ+0x2C,4,orr),(OBJ+0x30,4,sub),
             (OBJ+0x40,4,ip),(END,4,IN+0x40)]
    pokes += [(TAB+4*k,4,tabw) for k in range(64)]
    pokes += [(IN+4*k,4,inbyte*0x01010101) for k in range(16)]
    pokes += [(BTAB+4*k,4,0x80402010) for k in range(16)]
    return [OBJ, IN, END] + [0]*10, tuple(pokes)
want = {0x800347e,0x8003484,0x8003628,0x800362c}
found={}
grid = itertools.product((3,7),(0x800,0x100000,0x800000,0xFFFFF,0x1000000,0x7FFFFF,0xFFFFFF,0x12345678,0x80000000,0x40000000),
                         (0x7FFFFFFF,0xFFFFFFFF,0x1000),
                         (0x08000800,0x04000400,0x10001000,0x02000200,0x40004000,0x00010001),
                         (0,1),(0,3),(0,1),(0x00,0xA5,0xFF))
for ip, rng, val, tabw, sb0, cnt, sub, inbyte in grid:
    regs, pokes = mkcase(ip, rng, val, tabw, sb0, 0, cnt, sub, inbyte)
    hit=set()
    r, err = bp._run_stubbed(orig, ENTRY, ho.BASELINE, regs, 12345, frozenset(), None, hit, pokes=pokes, start=ENTRY)
    if r is None: continue
    cov = {b for b,e in blocks.items() if any(b <= h < e for h in hit)}
    new = cov & want - (set().union(*[set(v) for v in found.values()]) if found else set())
    if new:
        key=(ip,rng,val,tabw,sb0,cnt,sub,inbyte)
        found[key]=sorted(cov & want)
        print(f'{key}: +{sorted(hex(x) for x in new)}', flush=True)
    if want <= (set().union(*[set(v) for v in found.values()]) if found else set()): break
allcov = set().union(*[set(v) for v in found.values()]) if found else set()
print('missing now:', sorted(hex(x) for x in want-allcov))
json.dump({str(k):v for k,v in found.items()}, open('decomp/cwork/boot-hv/scan32b.json','w'), indent=1)
