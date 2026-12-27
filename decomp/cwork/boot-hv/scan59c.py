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
def base(ln, f8=0x100, f2c=0, state=0):
    plan = {"by_key": {(0x080048C0, 0): 0},
            "writes": {(0x080048C0, 0): [(2, 0, 4, 0x1000 + ln), (0, 0, 1, 0),
                                          (2, 4, 4, f2c), (2, 8, 4, f8)]}}
    pokes = [(G + 0x71C, 4, S + 0x2000), (G + 0x72C, 4, 0), (FP + 0x52C, 1, state)]
    return plan, tuple(pokes)
def w40(plan, occ, cmd=None, paylen=None, ret=0, raw=None):
    if raw is not None:
        plan["writes"][(0x080040A4, occ)] = raw
    elif cmd is not None:
        plan["writes"][(0x080040A4, occ)] = [(1, 0, 2, cmd)]
    elif paylen is not None:
        plan["writes"][(0x080040A4, occ)] = [(1, 0, 2, paylen)]
    plan["by_key"][(0x080040A4, occ)] = ret
def trial(tag, plan, pokes, want):
    hit=set()
    r, err = bp._run_stubbed(orig, ENTRY, ho.BASELINE, [0]*13, 12345, CALLEES, plan, hit, pokes=pokes, start=ENTRY)
    cov = {b for b,e in blocks.items() if any(b <= h < e for h in hit)}
    print(f'{tag}: completed={r is not None} want={[hex(w) for w in want if w in cov]} cov={len(cov)}', flush=True)
    return cov
# 5BB0: 0xF0 handler, plant [sp+0x2c]=1 through the 5B92 read call
plan, pokes = base(4)
w40(plan, 0, cmd=0xF0); w40(plan, 1, paylen=0)
w40(plan, 2, raw=[(1, 0, 4, 1)], ret=0)
trial('bb0', plan, pokes, {0x8005bb0, 0x8005bb4})
# 5C4C: TLV1 (0x11,0xA) r4a3e=1 -> r8=1; TLV2 (0x11,0) -> 5C3E with r8=1
plan, pokes = base(0x20)
w40(plan, 0, cmd=0x11); w40(plan, 1, paylen=0xA); w40(plan, 2, ret=0)
plan["by_key"][(0x08004A3E, 0)] = 1
w40(plan, 3, cmd=0x11); w40(plan, 4, paylen=0)
trial('c4c', plan, pokes, {0x8005c4c})
# 5A86: TLV1 (0x12,0xC4) success -> r4=1; TLV2 (0x12,0) dispatch with r4=1
plan, pokes = base(0x100, f8=0x10)
w40(plan, 0, cmd=0x12); w40(plan, 1, paylen=0xC4); w40(plan, 2, ret=0); w40(plan, 3, ret=0)
w40(plan, 4, cmd=0x12); w40(plan, 5, paylen=0)
trial('a86', plan, pokes, {0x8005a86})
# 5A12: TLV1 (0x12,0xC4) success -> r4=1; TLV2 (0x11,0xA) r4a3e=1 -> r8=1; finalise
plan, pokes = base(0x100, f8=0x10)
w40(plan, 0, cmd=0x12); w40(plan, 1, paylen=0xC4); w40(plan, 2, ret=0); w40(plan, 3, ret=0)
w40(plan, 4, cmd=0x11); w40(plan, 5, paylen=0xA); w40(plan, 6, ret=0)
plan["by_key"][(0x08004A3E, 0)] = 1
trial('a12', plan, pokes, {0x8005a12, 0x8005a10})
