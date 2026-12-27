import sys, json
sys.path.insert(0,'decomp/cwork/boot-ho'); sys.path.insert(0,'/home/hatch/.local/lib/python3.12/site-packages'); sys.path.insert(0,'decomp/tools'); sys.path.insert(0,'decomp/cwork/tools')
import ho, bootregion_probe as bp

E, LO, HI = 0x08003720, 0x08003720, 0x08003f3e
TARGETS = {0x800373c, 0x80037f4, 0x800381a, 0x800382a, 0x8003854,
           0x8003860, 0x800388a, 0x8003af6, 0x8003c4e, 0x8003cbc,
           0x8003e28, 0x8003e7a, 0x8003e8a, 0x8003ea8, 0x8003f1e,
           0x8003f22, 0x8003f3a}
pth, m = ho.gen(E, LO, HI)
d_lo, d_hi = (int(x,16) for x in m['descent'])
orig = ho.BASELINE[d_lo-ho.BASE: d_hi-ho.BASE]
callees = frozenset(int(t,16) for t in m['ext_calls'])
blocks, complete = bp.cfg_blocks(orig, d_lo, start=E)
found = {}

def run(regs, seed, pokes=(), tag=''):
    hit = set()
    o, err = bp._run_stubbed(orig, d_lo, ho.BASELINE, list(regs), seed,
                             callees, None, hit, pokes=pokes, start=E)
    if o is None:
        return
    cov = {b for b in blocks if any(b <= h < blocks[b] for h in hit)}
    for b in (cov & TARGETS) - set(found):
        found[b] = {'regs': list(regs)[:4], 'seed': seed,
                    'pokes': len(pokes), 'tag': tag}
    return

cases = bp._stub_cases(E)
# A: all seeded regs x seed variants
for regs, _ in cases:
    for s in range(777000, 777020):
        run(regs, s, tag='A')
print('after A:', {hex(k): v for k, v in found.items()}, flush=True)
# B: the case-6 regs (Huffman cluster) x wide seed scan
regs6 = cases[6][0]
for s in range(777000, 777300):
    run(regs6, s, tag='B')
print('after B:', {hex(k): v for k, v in found.items()}, flush=True)
# C: OBJ shape configs x seeds
S = bp.STUB_SCRATCH; OBJ = S + 0x100
objpokes = []
for k in range(0, 0x80, 4):
    objpokes.append((OBJ + k, 4, (k // 4) % 5))
objpokes += [(OBJ + 0x14, 4, (~0x11223344) & 0xFFFFFFFF),
             (OBJ, 4, 0x11223344),
             (OBJ + 0xB0, 4, S + 0x1000), (OBJ + 0xAC, 4, S + 0x1100)]
shapes = [[OBJ]*4, [OBJ, 0, 0, 0], [0, OBJ, 0, 0], [OBJ, 1, 0x100, 0],
          [OBJ, OBJ + 0x40, 0x20, 1], [1, OBJ, 0x40, 0],
          [0x80, 0x100, OBJ, 0], [OBJ, 2, 0x200, 0],
          [OBJ, 0x7F, 0xFF, 0x100], [4, 8, 16, 32]]
for regs in shapes:
    for s in (12345, 424242, 777001, 777006, 777014):
        run(regs + [0]*9, s, pokes=tuple(objpokes), tag='C')
print('after C:', {hex(k): v for k, v in found.items()}, flush=True)
json.dump({hex(k): v for k, v in found.items()},
          open('decomp/cwork/boot-hv/scan-3720.json', 'w'), indent=1,
          default=str)
print('missing:', [hex(t) for t in sorted(TARGETS - set(found))])
