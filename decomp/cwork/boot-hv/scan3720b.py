import sys, json, itertools
sys.path.insert(0,'decomp/cwork/boot-ho'); sys.path.insert(0,'/home/hatch/.local/lib/python3.12/site-packages'); sys.path.insert(0,'decomp/tools'); sys.path.insert(0,'decomp/cwork/tools')
import ho, bootregion_probe as bp
_, m = ho.gen(0x08003720, 0x08003720, 0x08003f3e)
d_lo, d_hi = (int(x,16) for x in m['descent'])
orig = ho.BASELINE[d_lo-ho.BASE: d_hi-ho.BASE]
callees = frozenset(int(t,16) for t in m['ext_calls'])
blocks, _ = bp.cfg_blocks(orig, d_lo, start=0x08003720)
case = [c for c in bp.DIRECTED_CASES[0x08003720] if 'formed' in c['label']][0]
base_pokes = [p for p in case['pokes'] if not (0x30000400 <= p[0] < 0x30000440)]
targets = {0x8003af6, 0x8003e28}
found = {}
for mode, f2c, cnt in itertools.product((2, 5), (0, 1), (2, 4, 8, 16)):
    pokes = [(a, s, (0 if a == 0x30000100 + 0x2C and f2c == 0 else v))
             for a, s, v in base_pokes]
    pokes = [(a, s, (mode if a == 0x30000100 + 0x40 else v))
             for a, s, v in pokes]
    for seed in range(920000, 920250):
        hit = set()
        regs = [0x30000100, cnt, 0, 0] + [0]*9
        o, err = bp._run_stubbed(orig, d_lo, ho.BASELINE, regs, seed,
                                 callees, None, hit, pokes=tuple(pokes),
                                 start=0x08003720)
        if o is None:
            continue
        cov = {b for b in blocks if any(b <= h < blocks[b] for h in hit)}
        for b in (cov & targets) - set(found):
            found[b] = (mode, f2c, cnt, seed)
    print('combo', mode, f2c, cnt,
          {hex(k): v for k, v in found.items()}, flush=True)
    if len(found) == 2:
        break
json.dump({hex(k): v for k, v in found.items()},
          open('decomp/cwork/boot-hv/scan-3720b.json', 'w'), default=str)
print('FINAL', {hex(k): v for k, v in found.items()})
