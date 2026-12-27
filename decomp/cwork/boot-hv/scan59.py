import sys, json, itertools
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/cwork/boot-ho'); sys.path.insert(0, 'decomp/tools'); sys.path.insert(0, 'decomp/cwork/tools')
import ho, bootregion_probe as bp
ENTRY=0x08005984; LO=0x08005984; HI=0x08005c5c
orig = ho.BASELINE[LO-ho.BASE:HI-ho.BASE]
blocks, complete = bp.cfg_blocks(orig, ENTRY)
S = bp.STUB_SCRATCH
G = 0x04015000; FP = 0x040160f8
CALLEES = frozenset({0x080048c0, 0x080045e0, 0x080040a4, 0x08004a3e, 0x08005954})
covered0 = {0x8005984}
def mkcase(ln, flag, cmd, paylen, f8=0x100, state=0, g72c=0, late40=0, r4a3e=0, f2c=0):
    writes = {(0x080048C0, 0): [(2, 0, 4, 0x1000 + ln), (0, 0, 1, flag),
                                (2, 4, 4, f2c), (2, 8, 4, f8)],
              (0x080040A4, 0): [(1, 0, 2, cmd)],
              (0x080040A4, 1): [(1, 0, 2, paylen)]}
    by_key = {(0x080048C0, 0): 0, (0x08004A3E, 0): r4a3e, (0x080040A4, 0): 0, (0x080040A4, 1): 0}
    for occ in range(2, 10):
        by_key[(0x080040A4, occ)] = late40
    plan = {"by_key": by_key, "writes": writes}
    pokes = [(G + 0x71C, 4, S + 0x2000), (G + 0x72C, 4, g72c),
             (FP + 0x52C, 1, state)]
    return [0]*13, plan, tuple(pokes)
want = {0x80059aa,0x80059ac,0x8005c58,0x80059e4,0x8005a10,0x8005a12,0x8005a1a,0x8005a20,0x8005a24,0x8005a2c,0x8005a32,0x8005a3e,0x8005a42,0x8005a76,0x8005a7e,0x8005a86,0x8005a8a,0x8005a96,0x8005a9c,0x8005aa8,0x8005ab2,0x8005abc,0x8005ac2,0x8005ad0,0x8005ad8,0x8005ae4,0x8005ae8,0x8005af4,0x8005af8,0x8005b02,0x8005b06,0x8005b2c,0x8005b3a,0x8005b3e,0x8005b4a,0x8005b56,0x8005b5a,0x8005b5e,0x8005b7e,0x8005b98,0x8005ba2,0x8005bb0,0x8005bb4,0x8005bc6,0x8005bcc,0x8005c0a,0x8005c1e,0x8005c3e,0x8005c4c,0x8005c4e}
found={}
covered_all=set()
covered_all=set()
def run(tag, **kw):
    global covered_all
    regs, plan, pokes = mkcase(**kw)
    hit=set()
    r, err = bp._run_stubbed(orig, ENTRY, ho.BASELINE, regs, 12345, CALLEES, plan, hit, pokes=pokes, start=ENTRY)
    if r is None: return
    cov = {b for b,e in blocks.items() if any(b <= h < e for h in hit)}
    new = cov & want - covered_all
    if new:
        found[tag] = (kw, sorted(cov & want))
        covered_all |= cov & want
        print(f'{tag} {kw}: +{sorted(hex(x) for x in new)}', flush=True)
run('flag1', ln=0, flag=1, cmd=0x11, paylen=0)
for ln in (4, 0x1c, 0x40, 0x100):
    for cmd in (0x11, 0x12, 0x13, 0x14, 0xF0, 0x10, 0xFFFF, 0x0000):
        for paylen in (0, 2, 0x10, 0x40):
            run(f'ln{ln:#x}-cmd{cmd:#x}-pl{paylen:#x}', ln=ln, flag=0, cmd=cmd, paylen=paylen)
allcov = covered_all
print('missing now:', sorted(hex(x) for x in want-allcov))
json.dump({k: [v[0], v[1]] for k,v in found.items()}, open('decomp/cwork/boot-hv/scan59.json','w'), indent=1, default=str)
