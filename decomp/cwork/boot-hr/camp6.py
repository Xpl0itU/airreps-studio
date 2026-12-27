import sys
sys.path.insert(0, 'decomp/cwork/boot-hr')
import hr_lib as H
import bootregion_probe as bp

PLAN = {"writes": {
    (0x08004A9C, 0): [(1, 0, 2, 0x100)],
    (0x080048C0, 0): [(0, 0, 1, 0), (1, 0, 4, 0x08014000), (2, 0, 4, 0x100000)],
    (0x08004104, 0): [(1, 0, 1, 0x11), (1, 1, 1, 0), (1, 2, 1, 0x0A), (1, 3, 1, 0)],
    (0x08004104, 1): [(1, 1, 1, 1), (1, 2, 2, 0x1000), (1, 6, 4, 0x10000)]},
    "by_key": {(0x080048C0, 0): 0, (0x08004104, 0): 0, (0x08004104, 1): 0,
               (0x08004104, 2): 0},
    "by_target": {0x08004FE8: 0, 0x08008B48: 0, 0x08005984: 1}}
print("774c is block:", 0x0800774C in H.BLOCKS, "| 777c:", 0x0800777C in H.BLOCKS)
for i, (regs, seed) in enumerate(bp._stub_cases(H.E)[:4]):
    hits = set()
    o, oe = bp._run_stubbed(H.ORIG, H.E, H.ho.BASELINE, regs, seed, H.CALLEES,
                            PLAN, hits, pokes=tuple(H.ZERO_POKES))
    path = sorted(b for b in H.covered_of(hits) if 0x08007690 <= b < 0x08007840)
    print(f"case {i}: err={oe} blocks:", [hex(x) for x in path])
