import sys, json
sys.path.insert(0, 'decomp/cwork/boot-ho')
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
import ho, bootregion_probe as bp

ENTRY = 0x08006424
pth, meta = ho.gen(ENTRY, 0x08005e64, 0x080065f4)
cand = ho.compile_cand(pth, ENTRY, f"hp_{ENTRY:08x}")
case = json.load(open('decomp/cwork/boot-hp/divcase-08006424.json'))
regs, seed = case['regs'], case['seed']
for caddr in (ENTRY, 0x0800d000):
    hit = set()
    c, err = bp._run_stubbed(cand, caddr, ho.BASELINE, regs, seed,
                             frozenset([0x08006592]), None, hit, start=caddr)
    print(f"cand_addr {caddr:#x} err {err} r0 {hex(c[0][0]) if c else None} "
          f"hit range {hex(min(hit)) if hit else '-'}..{hex(max(hit)) if hit else '-'} nhits {len(hit)}")
