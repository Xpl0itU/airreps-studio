import sys, json
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/cwork/boot-ho'); sys.path.insert(0, 'decomp/tools'); sys.path.insert(0, 'decomp/cwork/tools')
import ho, bootregion_probe as bp
ENTRY=0x0800C140; LO=0x0800C140; HI=0x0800C398
orig = ho.BASELINE[LO-ho.BASE:HI-ho.BASE]
blocks, complete = bp.cfg_blocks(orig, ENTRY)
S = bp.STUB_SCRATCH
G = 0x04015000; TIM = 0xA21E0000
CALLEES = frozenset({0x08008B38, 0x08005170, 0x0800B818, 0x0800B808, 0x08003F3E})
want = {0x800c1c2, 0x800c25c, 0x800c26a, 0x800c26e, 0x800c272, 0x800c274, 0x800c2a2, 0x800c2ae}
found={}; covered_all=set()
def mkcase(mode=1, f0=0, f4=None, f8=3, fC=None, f10=5, head=0, tail=0,
           sub=None, r5170=0, r3f3e=1):
    if f4 is None: f4 = S + 0x2000
    if fC is None: fC = S + 0x2100
    pokes = [(G + 0x5E8, 1, mode), (G + 0x5EA, 1, head), (G + 0x5EB, 1, tail),
             (TIM + 0x38, 4, 0),
             (S + 0x1000, 1, f0), (S + 0x1004, 4, f4), (S + 0x1008, 4, f8),
             (S + 0x100C, 4, fC), (S + 0x1010, 4, f10)]
    if sub is not None:
        # ring slot for head index: word at G+0x5ee+head*4
        pokes.append((G + 0x5EE + head * 4, 4, S + 0x3000))
        b1, s8, s10 = sub
        pokes += [(S + 0x3001, 1, b1), (S + 0x3008, 4, s8), (S + 0x3010, 4, s10)]
    plan = {"by_key": {(0x08005170, 0): r5170},
            "by_target": {0x08003F3E: r3f3e},
            "writes": {(0x08008B38, 0): [(0, i, 1, 0) for i in range(0x24)]}}
    return [S + 0x1000, 0, 0], plan, tuple(pokes)
def run(tag, **kw):
    global covered_all
    regs, plan, pokes = mkcase(**kw)
    hit=set()
    r, err = bp._run_stubbed(orig, ENTRY, ho.BASELINE, regs, 12345, CALLEES, plan, hit, pokes=pokes, start=ENTRY)
    cov = {b for b,e in blocks.items() if any(b <= h < e for h in hit)}
    new = cov & want - covered_all
    print(f'{tag}: completed={r is not None} err={err} cov={len(cov)}' + (f' +{sorted(hex(x) for x in new)}' if new else ''), flush=True)
    if new:
        found[tag] = (kw, sorted(cov & want)); covered_all |= cov & want
run('kind1', f8=0, f10=5)
run('kind2', f8=3, f10=5)
run('kind0', f8=3, f10=0)
run('kind2-3f3e-0', f8=3, f10=5, r3f3e=0)
run('kind1-3f3e-0', f8=0, f10=5, r3f3e=0)
run('kind2-mode5', mode=5, f8=3, f10=5)
run('deq-other', f8=3, f10=5, head=0, tail=1, sub=(3, 0, 0))
run('deq-kind1', f8=3, f10=5, head=0, tail=1, sub=(1, 0, 0))
run('deq-kind2-ptrs', f8=3, f10=5, head=0, tail=1, sub=(2, S+0x2200, 4))
print('missing now:', sorted(hex(x) for x in want-covered_all))
json.dump({k: [v[0], v[1]] for k,v in found.items()}, open('decomp/cwork/boot-hv/scanc140.json','w'), indent=1, default=str)
