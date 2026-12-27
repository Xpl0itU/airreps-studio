import sys, json, itertools
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/tools'); sys.path.insert(0, 'decomp/cwork/boot-ho'); sys.path.insert(0, 'decomp/cwork/tools')
import ho, bootregion_probe as bp

ENTRY, HI = 0x0800B358, 0x0800B5E8
path, meta = ho.gen(ENTRY, ENTRY, HI)
d_lo, d_hi = (int(x, 16) for x in meta["descent"])
orig = ho.BASELINE[d_lo-ho.BASE:d_hi-ho.BASE]
callees = [int(t, 16) for t in meta["ext_calls"]]
blocks, _c = bp.cfg_blocks(orig, ENTRY, start=ENTRY)
allb = set(blocks)
S = bp.STUB_SCRATCH
OBJ, CFG, STAT, G = S + 0x100, S + 0x400, S + 0x800, 0x04015000

def run(arg1, arg2, arg3, g1ac, g684, g685, cfg10, stat0, aff8, c5=0):
    pokes = [(OBJ, 4, 0x12345678), (OBJ + 0x14, 4, 0xEDCBA987),
             (OBJ + 0xB0, 4, CFG), (OBJ + 0xAC, 4, STAT),
             (OBJ + 0xC5, 1, c5),
             (G + 0x1AC, 4, g1ac), (G + 0x684, 1, g684),
             (G + 0x685, 1, g685), (CFG + 0x10, 1, cfg10),
             (STAT, 1, stat0)]
    bk = {(0x0800AFF8, i): (0xFFFFFF87 if i == 0 else 0) for i in range(4)} \
        if aff8 else {(0x0800AFF8, i): 0 for i in range(4)}
    hit = set()
    res, err = bp._run_stubbed(orig, ENTRY, ho.BASELINE,
                               [OBJ, arg1, arg2, arg3], 12345, callees,
                               {"by_key": bk}, hit=hit, pokes=pokes)
    cov = {b for b, e in blocks.items() if any(b <= h < e for h in hit)}
    return ("done" if res is not None else "stop"), cov

results = []
for arg1, arg2, arg3, g1ac, gg, cfg10, stat0, aff8, c5 in itertools.product(
        [0, 0x1000], [0, 3, 0x08000000], [0, 1], [0, 0x100],
        [(0, 0), (1, 0), (0, 1)], [0, 3], [0, 0xFF], [0, 1], [0, 4]):
    st, cov = run(arg1, arg2, arg3, g1ac, gg[0], gg[1], cfg10, stat0, aff8, c5)
    results.append({"cfg": [arg1, arg2, arg3, g1ac, gg[0], gg[1], cfg10, stat0, aff8, c5],
                    "st": st, "cov": sorted(cov)})
union = set()
for r in results: union |= set(r["cov"])
done_union = set()
for r in results:
    if r["st"] == "done": done_union |= set(r["cov"])
json.dump({"blocks": sorted(allb), "runs": results},
          open('decomp/cwork/boot-hv/scanb358.json', 'w'), indent=1)
print("union:", len(union), "/", len(allb), "missing:", [hex(x) for x in sorted(allb - union)])
print("done-union:", len(done_union), "missing-from-done:", [hex(x) for x in sorted(allb - done_union)])
