import sys, json, itertools
sys.path.insert(0,'decomp/cwork/boot-ho'); sys.path.insert(0,'/home/hatch/.local/lib/python3.12/site-packages'); sys.path.insert(0,'decomp/tools'); sys.path.insert(0,'decomp/cwork/tools')
import ho, bootregion_probe as bp

S = bp.STUB_SCRATCH
OBJ = S + 0x100

def explore(entry, lo, hi, extra_seeds=range(30), steer=True):
    pth, m = ho.gen(entry, lo, hi)
    d_lo, d_hi = (int(x,16) for x in m['descent'])
    orig = ho.BASELINE[d_lo-ho.BASE: d_hi-ho.BASE]
    callees = frozenset(int(t,16) for t in m['ext_calls'])
    blocks, complete = bp.cfg_blocks(orig, d_lo, start=entry)
    union = set(); first = {}
    def run(regs, seed, plan=None, pokes=()):
        hit = set()
        o, err = bp._run_stubbed(orig, d_lo, ho.BASELINE, regs, seed,
                                 callees, plan, hit, pokes=pokes,
                                 start=entry)
        cov = {b for b in blocks if any(b <= h < blocks[b] for h in hit)}
        for b in cov - union:
            first.setdefault(b, (regs, seed, plan, pokes, o is not None))
        union.update(cov)
        return o is not None
    cases = bp._stub_cases(entry)
    # 1. standard seeded cases, identity
    for regs, seed in cases:
        run(regs, seed)
    # 2. seed variants of first 24 cases (page-content variance)
    for regs, seed in cases[:24]:
        for s in extra_seeds:
            run(regs, 777000 + s)
    # 3. arg shapes: r0..r3 point at a poked object / small ints
    objpokes = []
    for k in range(0, 0x80, 4):
        objpokes.append((OBJ + k, 4, (k // 4) % 5))
    objpokes += [(OBJ + 0x14, 4, (~0x11223344) & 0xFFFFFFFF),
                 (OBJ, 4, 0x11223344),
                 (OBJ + 0xB0, 4, S + 0x1000), (OBJ + 0xAC, 4, S + 0x1100)]
    shapes = [
        [OBJ, OBJ, OBJ, OBJ], [OBJ, 0, 0, 0], [0, OBJ, 0, 0],
        [OBJ, 1, 0x100, 0], [OBJ, OBJ + 0x40, 0x20, 1],
        [1, OBJ, 0x40, 0], [0x80, 0x100, OBJ, 0], [OBJ, 2, 0x200, 0],
        [OBJ, 0x7F, 0xFF, 0x100], [4, 8, 16, 32],
    ]
    for regs in shapes:
        run(regs + [0]*9, 12345, pokes=tuple(objpokes))
        run(regs + [0]*9, 424242, pokes=tuple(objpokes))
    # zeroed object variant
    zpokes = [(OBJ + k, 4, 0) for k in range(0, 0x80, 4)]
    for regs in shapes:
        run(regs + [0]*9, 12345, pokes=tuple(zpokes))
    # 4. steering: by_target over first 8 seeded cases
    if steer:
        vals = [0, 1, 2, 3, 0xFFFFFFFF, 0xFFFFFF9C, 0x80, 0xFF, 0x100,
                0x1000, S + 0x100, 0x7F]
        for t in sorted(callees):
            for v in vals:
                plan = {"by_target": {t: v}}
                for regs, seed in cases[:8]:
                    run(regs, seed, plan=plan)
    unc = sorted(set(blocks) - union)
    out_first = {}
    for b, cfg in first.items():
        out_first[f"{b:#x}"] = {"regs": list(cfg[0][:4]),
                                "seed": cfg[1],
                                "plan": cfg[2], "pokes": len(cfg[3]),
                                "completed": cfg[4]}
    return {"entry": f"{entry:#x}", "blocks": len(blocks),
            "complete": complete, "union": len(union),
            "uncovered": [f"{b:#x}" for b in unc],
            "first": out_first}

if __name__ == '__main__':
    e, lo, hi = (int(x,16) for x in sys.argv[1:4])
    r = explore(e, lo, hi)
    print(json.dumps(r, indent=1, default=str))
    json.dump(r, open(f'decomp/cwork/boot-hv/explore-{e:08x}.json','w'), indent=1, default=str)
