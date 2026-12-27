import sys
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/cwork/boot-ho'); sys.path.insert(0, 'decomp/tools'); sys.path.insert(0, 'decomp/cwork/tools')
import ho, bootregion_probe as bp
ENTRY=0x0800C140; LO=0x0800C140; HI=0x0800C398
path, meta = ho.gen(ENTRY, LO, HI)
cand = ho.compile_cand(path, ENTRY, f"ho_{ENTRY:08x}")
d_lo, d_hi = (int(x, 16) for x in meta["descent"])
orig = ho.BASELINE[d_lo-ho.BASE:d_hi-ho.BASE]
callees = frozenset(int(t, 16) for t in meta["ext_calls"])
blocks, _ = bp.cfg_blocks(orig, ENTRY)
G = 0x04015000
hit_o = set()
ndiff_cases = 0
for case in bp.DIRECTED_CASES[ENTRY]:
    plan = case["plan"]; pokes = tuple(case.get("pokes", ()))
    regs = case["regs"] + [0] * (13 - len(case["regs"]))
    o, oe = bp._run_stubbed(orig, ENTRY, ho.BASELINE, regs, 12345, callees, plan, hit_o, pokes=pokes, start=ENTRY)
    c, ce = bp._run_stubbed(cand, ENTRY, ho.BASELINE, regs, 12345, callees, plan, None, pokes=pokes, start=ENTRY)
    if o is None or c is None:
        print(f'{case["label"]}: completed orig={o is not None} cand={c is not None} ({oe}/{ce})')
        continue
    oregs, osp, omem, ostack = o
    cregs, csp, cmem, cstack = c
    diffs = []
    for base in sorted(set(omem) | set(cmem)):
        ob = omem.get(base, bytes(bp.PAGE)); cb = cmem.get(base, bytes(bp.PAGE))
        for off in range(0, bp.PAGE, 4):
            ov = int.from_bytes(ob[off:off+4], 'little'); cv = int.from_bytes(cb[off:off+4], 'little')
            if ov != cv:
                diffs.append((base + off, ov, cv))
    regdiff = [i for i in range(13) if oregs[i] != cregs[i]]
    # relation check for slot writes: orig value must be its own
    # descriptor address (entry_sp - 0x3c); cand value must point
    # into its own stack window and the 0x24 descriptor bytes at
    # value-4+4 == value on each side must agree field by field.
    rel = []
    for a, ov, cv in diffs:
        slot = G + 0x5EE <= a < G + 0x5EE + 0x80 and (a - (G + 0x5EE)) % 4 == 0
        o_desc = ov == (bp.STUB_STACK + 0x8000 - 0x3C)
        c_in_stack = bp.STUB_STACK <= cv < bp.STUB_STACK + 0x10000
        rel.append((hex(a), slot, o_desc, c_in_stack, hex(ov), hex(cv)))
    print(f'{case["label"]}: r0 orig={oregs[0]:#x} cand={cregs[0]:#x} regdiff={regdiff} memdiffs={rel}')
    if diffs: ndiff_cases += 1
cov = {b for b,e in blocks.items() if any(b <= h < e for h in hit_o)}
print(f'orig coverage from directed family: {len(cov)}/{len(blocks)}; uncovered: {sorted(hex(b) for b in blocks if b not in cov)}')
print(f'cases with any mem diff: {ndiff_cases}')

# descriptor content check for the kind-2 case
case = [c for c in bp.DIRECTED_CASES[ENTRY] if 'kind 2 (both' in c['label']][0]
plan = case["plan"]; pokes = tuple(case.get("pokes", ()))
regs = case["regs"] + [0] * 10
o, _ = bp._run_stubbed(orig, ENTRY, ho.BASELINE, regs, 12345, callees, plan, None, pokes=pokes, start=ENTRY)
c, _ = bp._run_stubbed(cand, ENTRY, ho.BASELINE, regs, 12345, callees, plan, None, pokes=pokes, start=ENTRY)
ostack = o[3]; cstack = c[3]  # bytes from STUB_STACK+0x4000
def desc(stack, ptr):
    off = ptr - (bp.STUB_STACK + 0x4000)
    return stack[off:off + 0x24]
od = desc(ostack, 0x20007FC4); cd = desc(cstack, 0x20007BA4)
print('orig descriptor:', od.hex())
print('cand descriptor:', cd.hex())
print('descriptor bytes agree:', od == cd)
