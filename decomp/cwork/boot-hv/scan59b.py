import sys, json
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/cwork/boot-ho'); sys.path.insert(0, 'decomp/tools'); sys.path.insert(0, 'decomp/cwork/tools')
import ho, bootregion_probe as bp
ENTRY=0x08005984; LO=0x08005984; HI=0x08005c5c
orig = ho.BASELINE[LO-ho.BASE:HI-ho.BASE]
blocks, complete = bp.cfg_blocks(orig, ENTRY)
S = bp.STUB_SCRATCH
G = 0x04015000; FP = 0x040160f8
CALLEES = frozenset({0x080048c0, 0x080045e0, 0x080040a4, 0x08004a3e, 0x08005954})
def mkcase(ln, flag=0, tlvs=((0x11, 0),), r4a3e=0, f8=0x100, f2c=0, state=0,
           g72c=0, occ_ret=None, occ_ret_default=None):
    writes = {(0x080048C0, 0): [(2, 0, 4, 0x1000 + ln), (0, 0, 1, flag),
                                (2, 4, 4, f2c), (2, 8, 4, f8)]}
    by_key = {(0x080048C0, 0): 0, (0x08004A3E, 0): r4a3e}
    occ = 0
    for cmd, paylen in tlvs:
        writes[(0x080040A4, occ)] = [(1, 0, 2, cmd)]
        by_key[(0x080040A4, occ)] = 0
        occ += 1
        writes[(0x080040A4, occ)] = [(1, 0, 2, paylen)]
        by_key[(0x080040A4, occ)] = 0
        occ += 1
    if occ_ret:
        for o, v in occ_ret.items():
            by_key[(0x080040A4, o)] = v
    plan = {"by_key": by_key, "writes": writes}
    if occ_ret_default is not None:
        plan["by_target"] = {0x080040A4: occ_ret_default}
    pokes = [(G + 0x71C, 4, S + 0x2000), (G + 0x72C, 4, g72c),
             (FP + 0x52C, 1, state)]
    return [0]*13, plan, tuple(pokes)
want = {0x8005a10,0x8005a12,0x8005a32,0x8005a3e,0x8005a42,0x8005a76,0x8005a86,0x8005a96,0x8005aa8,0x8005ac2,0x8005ad0,0x8005ae4,0x8005af4,0x8005b56,0x8005b98,0x8005bb0,0x8005bc6,0x8005bcc,0x8005c4c,0x8005c58}
found={}; covered_all=set()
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
run('pa', ln=0x10, tlvs=((0x11, 0xA),))
run('pb', ln=0x10, tlvs=((0x11, 0xA),), occ_ret={2: 1})
run('pc', ln=0x10, tlvs=((0x11, 0xA),), r4a3e=1)
run('pd', ln=0x100, tlvs=((0x12, 0xC4),), f8=0x10)
run('pe', ln=0x100, tlvs=((0x12, 0xC4),), f8=0x10, occ_ret={3: 1})
run('pf', ln=4, tlvs=((0x12, 0),), f8=0x140)
run('pg', ln=4, tlvs=((0x14, 0),), state=1)
run('ph', ln=4, tlvs=((0x14, 0),), occ_ret={2: 1})
run('pi', ln=4, tlvs=((0x13, 0),), occ_ret={2: 1})
run('pj', ln=4, tlvs=((0xF0, 0),), occ_ret={2: 1})
run('pk', ln=4, tlvs=((0xF0, 0),), f2c=1)
run('pl', ln=0x20, tlvs=((0x12, 0xC4), (0x11, 0xA)), f8=0x10, r4a3e=1)
run('pm', ln=0x20, tlvs=((0x12, 0xC4), (0x12, 0)), f8=0x10)
run('pn', ln=0x20, tlvs=((0x11, 0xA), (0x11, 0)), r4a3e=1)
run('po', ln=4, tlvs=((0x10, 0),))
print('missing now:', sorted(hex(x) for x in want-covered_all))
json.dump({k: [v[0], v[1]] for k,v in found.items()}, open('decomp/cwork/boot-hv/scan59b.json','w'), indent=1, default=str)

print('--- round 3 ---')
run('qa', ln=0x10, tlvs=((0x11, 0xA),), occ_ret={2: 0})
run('qb', ln=0x100, tlvs=((0x12, 0xC4),), f8=0x10, occ_ret={2: 0, 3: 0})
run('qc', ln=0x100, tlvs=((0x12, 0xC4),), f8=0x10, occ_ret={2: 0, 3: 1})
run('qd', ln=4, tlvs=((0x12, 0),), f8=0x140, occ_ret={2: 0})
run('qe', ln=4, tlvs=((0xF0, 0),), f2c=1, occ_ret={2: 0})
run('qf', ln=0x100, tlvs=((0x12, 0xC4), (0x12, 0)), f8=0x10, occ_ret={2: 0, 3: 0})
run('qg', ln=0x100, tlvs=((0x12, 0xC4), (0x11, 0xA)), f8=0x10, occ_ret={2: 0, 3: 0}, r4a3e=1)
run('qh', ln=0x20, tlvs=((0x11, 0xA), (0x11, 0)), r4a3e=1)
print('missing now:', sorted(hex(x) for x in want-covered_all-{0x8005c58}))
