import sys, json, itertools
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/tools'); sys.path.insert(0, 'decomp/cwork/boot-ho'); sys.path.insert(0, 'decomp/cwork/tools')
import ho, bootregion_probe as bp

ENTRY, HI = 0x0800B1AC, 0x0800B358
path, meta = ho.gen(ENTRY, ENTRY, HI)
d_lo, d_hi = (int(x, 16) for x in meta["descent"])
orig = ho.BASELINE[d_lo-ho.BASE:d_hi-ho.BASE]
callees = [int(t, 16) for t in meta["ext_calls"]]
blocks, _complete = bp.cfg_blocks(orig, ENTRY, start=ENTRY)
allb = set(blocks)
S = bp.STUB_SCRATCH
OBJ, CFG = S + 0x100, S + 0x400

def run(arg1, fc4, ba, g684, aff8):
    pokes = [(OBJ, 4, 0x12345678), (OBJ + 0x14, 4, 0xEDCBA987),
             (OBJ + 0xB0, 4, CFG), (OBJ + 0xBA, 2, ba),
             (0x04015000 + 0x684, 1, g684)]
    plan = {"by_key": {(0x08003FC4, 0): fc4, (0x08003FC4, 1): fc4,
                       (0x0800AFF8, 0): aff8[0]}}
    hit = set()
    res, err = bp._run_stubbed(orig, ENTRY, ho.BASELINE,
                               [OBJ, arg1, 0, 0], 12345, callees, plan,
                               hit=hit, pokes=pokes)
    return ("done" if res is not None else f"stop:{err}"), hit & allb

results = []
grid = list(itertools.product(
    [0x10000000, 0x20000000, 0x40000000, 0x00000000, 0x30000000],
    [0, 0x1000, 0x8000, 0x10000, 0x400],
    [0, 0xFFFF], [0, 1], [[0]]))
for arg1, fc4, ba, g684, aff8 in grid:
    st, cov = run(arg1, fc4, ba, g684, aff8)
    results.append({"cfg": [arg1, fc4, ba, g684], "st": st,
                    "cov": sorted(cov)})
    print(f"arg1={arg1:#x} fc4={fc4:#x} ba={ba:#x} g684={g684}: {st} cov {len(cov)}/{len(allb)}")
json.dump({"blocks": sorted(allb), "runs": results},
          open('decomp/cwork/boot-hv/scanb1ac.json', 'w'), indent=1)
union = set()
for r in results: union |= set(r["cov"])
print("union:", len(union), "/", len(allb), "missing:", [hex(x) for x in sorted(allb - union)])
